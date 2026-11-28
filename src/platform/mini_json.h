// A small JSON reader and writer for the port's own data files (save/achievements.json,
// save/bossrush.json): objects, arrays, strings, numbers, true/false/null. Numbers are kept as
// double (the counters stay far below 2^53). Not a general-purpose library: no \u escapes beyond
// the Basic Multilingual Plane, no comments.
#pragma once

#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <map>
#include <string>
#include <system_error>
#include <vector>

namespace mini_json {

struct Value {
    enum Kind { kNull, kBool, kNumber, kString, kArray, kObject } kind = kNull;
    bool b = false;
    double n = 0.0;
    std::string s;
    std::vector<Value> a;
    std::map<std::string, Value> o;

    const Value* get(const std::string& key) const {
        if (kind != kObject) return nullptr;
        const auto it = o.find(key);
        return it == o.end() ? nullptr : &it->second;
    }
    double num(const std::string& key, double fallback = 0.0) const {
        const Value* v = get(key);
        return v && v->kind == kNumber ? v->n : fallback;
    }
    std::string str(const std::string& key) const {
        const Value* v = get(key);
        return v && v->kind == kString ? v->s : std::string();
    }
    bool boolean(const std::string& key, bool fallback = false) const {
        const Value* v = get(key);
        return v && v->kind == kBool ? v->b : fallback;
    }
};

class Parser {
public:
    explicit Parser(const std::string& text) : t_(text) {}
    bool parse(Value& out) {
        if (!value(out)) return false;
        ws();
        return p_ == t_.size();
    }

private:
    const std::string& t_;
    size_t p_ = 0;
    int depth_ = 0;

    void ws() {
        while (p_ < t_.size() && (t_[p_] == ' ' || t_[p_] == '\t' || t_[p_] == '\r' || t_[p_] == '\n')) ++p_;
    }
    bool lit(const char* s) {
        size_t n = 0;
        while (s[n]) ++n;
        if (t_.compare(p_, n, s) != 0) return false;
        p_ += n;
        return true;
    }
    static void utf8(std::string& s, unsigned cp) {
        if (cp < 0x80) {
            s += static_cast<char>(cp);
        } else if (cp < 0x800) {
            s += static_cast<char>(0xC0 | (cp >> 6));
            s += static_cast<char>(0x80 | (cp & 0x3F));
        } else {
            s += static_cast<char>(0xE0 | (cp >> 12));
            s += static_cast<char>(0x80 | ((cp >> 6) & 0x3F));
            s += static_cast<char>(0x80 | (cp & 0x3F));
        }
    }
    bool string(std::string& out) {
        if (p_ >= t_.size() || t_[p_] != '"') return false;
        ++p_;
        while (p_ < t_.size()) {
            const char c = t_[p_++];
            if (c == '"') return true;
            if (c != '\\') {
                out += c;
                continue;
            }
            if (p_ >= t_.size()) return false;
            const char e = t_[p_++];
            switch (e) {
            case '"': out += '"'; break;
            case '\\': out += '\\'; break;
            case '/': out += '/'; break;
            case 'b': out += '\b'; break;
            case 'f': out += '\f'; break;
            case 'n': out += '\n'; break;
            case 'r': out += '\r'; break;
            case 't': out += '\t'; break;
            case 'u': {
                if (p_ + 4 > t_.size()) return false;
                const unsigned cp = static_cast<unsigned>(std::strtoul(t_.substr(p_, 4).c_str(), nullptr, 16));
                p_ += 4;
                utf8(out, cp);
                break;
            }
            default: return false;
            }
        }
        return false;
    }
    bool value(Value& v) {
        if (++depth_ > 32) return false;
        ws();
        if (p_ >= t_.size()) return false;
        bool ok = true;
        const char c = t_[p_];
        if (c == '{') {
            v.kind = Value::kObject;
            ++p_;
            ws();
            if (p_ < t_.size() && t_[p_] == '}') {
                ++p_;
            } else {
                for (;;) {
                    ws();
                    std::string key;
                    if (!string(key)) {
                        ok = false;
                        break;
                    }
                    ws();
                    if (p_ >= t_.size() || t_[p_] != ':') {
                        ok = false;
                        break;
                    }
                    ++p_;
                    Value item;
                    if (!value(item)) {
                        ok = false;
                        break;
                    }
                    v.o[key] = std::move(item);
                    ws();
                    if (p_ < t_.size() && t_[p_] == ',') {
                        ++p_;
                        continue;
                    }
                    if (p_ < t_.size() && t_[p_] == '}') {
                        ++p_;
                        break;
                    }
                    ok = false;
                    break;
                }
            }
        } else if (c == '[') {
            v.kind = Value::kArray;
            ++p_;
            ws();
            if (p_ < t_.size() && t_[p_] == ']') {
                ++p_;
            } else {
                for (;;) {
                    Value item;
                    if (!value(item)) {
                        ok = false;
                        break;
                    }
                    v.a.push_back(std::move(item));
                    ws();
                    if (p_ < t_.size() && t_[p_] == ',') {
                        ++p_;
                        continue;
                    }
                    if (p_ < t_.size() && t_[p_] == ']') {
                        ++p_;
                        break;
                    }
                    ok = false;
                    break;
                }
            }
        } else if (c == '"') {
            v.kind = Value::kString;
            ok = string(v.s);
        } else if (lit("true")) {
            v.kind = Value::kBool;
            v.b = true;
        } else if (lit("false")) {
            v.kind = Value::kBool;
        } else if (lit("null")) {
            v.kind = Value::kNull;
        } else {
            const char* start = t_.c_str() + p_;
            char* end = nullptr;
            v.n = std::strtod(start, &end);
            if (end == start) {
                ok = false;
            } else {
                v.kind = Value::kNumber;
                p_ += static_cast<size_t>(end - start);
            }
        }
        --depth_;
        return ok;
    }
};

// Writes JSON text with two-space indentation.
class Writer {
public:
    std::string text;

    void begin_object(const char* key = nullptr) { open(key, '{'); }
    void end_object() { close('}'); }
    void begin_array(const char* key = nullptr) { open(key, '['); }
    void end_array() { close(']'); }
    void number(const char* key, double v) {
        char buf[64];
        if (v == static_cast<double>(static_cast<long long>(v)) && v < 9.0e15 && v > -9.0e15)
            std::snprintf(buf, sizeof(buf), "%lld", static_cast<long long>(v));
        else
            std::snprintf(buf, sizeof(buf), "%.6g", v);
        item(key);
        text += buf;
    }
    void boolean(const char* key, bool v) {
        item(key);
        text += v ? "true" : "false";
    }
    void string(const char* key, const std::string& v) {
        item(key);
        quote(v);
    }

private:
    std::vector<bool> first_;  // per open container: no item written yet

    void indent() { text.append(first_.size() * 2, ' '); }
    void quote(const std::string& s) {
        text += '"';
        for (const char c : s) {
            switch (c) {
            case '"': text += "\\\""; break;
            case '\\': text += "\\\\"; break;
            case '\n': text += "\\n"; break;
            case '\r': text += "\\r"; break;
            case '\t': text += "\\t"; break;
            default:
                if (static_cast<unsigned char>(c) < 0x20) {
                    char buf[8];
                    std::snprintf(buf, sizeof(buf), "\\u%04x", static_cast<unsigned>(static_cast<unsigned char>(c)));
                    text += buf;
                } else {
                    text += c;
                }
            }
        }
        text += '"';
    }
    void item(const char* key) {
        if (!first_.empty()) {
            if (!first_.back()) text += ',';
            first_.back() = false;
            text += '\n';
            indent();
        }
        if (key) {
            quote(key);
            text += ": ";
        }
    }
    void open(const char* key, char c) {
        item(key);
        text += c;
        first_.push_back(true);
    }
    void close(char c) {
        const bool empty = first_.back();
        first_.pop_back();
        if (!empty) {
            text += '\n';
            indent();
        }
        text += c;
        if (first_.empty()) text += '\n';
    }
};

// A path as UTF-8 text for the log.
inline std::string utf8(const std::filesystem::path& p) {
    const std::u8string s = p.u8string();
    return std::string(s.begin(), s.end());
}

inline bool read_file(const std::filesystem::path& path, Value& out, std::string& error) {
    std::error_code ec;
    if (!std::filesystem::exists(path, ec)) return false;
    std::ifstream in(path, std::ios::binary);
    const std::string text((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
    Parser p(text);
    if (!p.parse(out) || out.kind != Value::kObject) {
        error = "not valid JSON";
        out = Value{};
        return false;
    }
    return true;
}

// Writes the file next to its place and renames it over the old one, so it is never half written.
inline bool write_file(const std::filesystem::path& path, const std::string& text, std::string& error) {
    std::error_code ec;
    std::filesystem::create_directories(path.parent_path(), ec);
    std::filesystem::path tmp = path;
    tmp += ".tmp";
    {
        std::ofstream out(tmp, std::ios::binary | std::ios::trunc);
        out.write(text.data(), static_cast<std::streamsize>(text.size()));
        out.flush();
        if (!out) {
            error = "cannot write the temporary file";
            out.close();
            std::filesystem::remove(tmp, ec);
            return false;
        }
    }
    std::filesystem::rename(tmp, path, ec);
    if (ec) {
        error = "cannot replace the file: " + ec.message();
        std::filesystem::remove(tmp, ec);
        return false;
    }
    return true;
}

}  // namespace mini_json
