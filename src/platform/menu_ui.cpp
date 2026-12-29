// The settings menu's sliders with steps and the text beside a row's buttons (menu_ui.h).
#include "platform/menu_ui.h"

#include <imgui_internal.h>

#include <cmath>
#include <cstdio>
#include <cstdlib>

namespace menu_ui {
namespace {

// The value typed with Ctrl+click counts as it is.
bool typing(const char* id) { return ImGui::TempInputIsActive(ImGui::GetID(id)); }

// Where a slider that ImGui moved from `from` to `to` ends: the mouse at the nearest multiple of `mouse`, the
// keyboard and a controller at the next multiple of `step`. ImGui itself moves them by a hundredth of the range
// (ten with the fast key), which is 4 % from 25 to 400 % and misses the round values.
int stepped(int from, int to, int step, int mouse) {
    if (ImGui::GetCurrentContext()->ActiveIdSource == ImGuiInputSource_Mouse) return (to + mouse / 2) / mouse * mouse;
    const int steps = std::max(1, static_cast<int>(std::lround(std::abs(to - from) / static_cast<float>(step))));
    return to > from ? (from / step + steps) * step : ((from + step - 1) / step - steps) * step;
}

}  // namespace

bool step_slider(const char* id, int& value, int min, int max, int step) {
    // (a text without a number of its own: while the mouse holds the grab between two steps, ImGui would show the
    // value there and not the one that counts)
    char text[32];
    std::snprintf(text, sizeof(text), "%d %%%%", value);
    const bool typed = typing(id);
    int next = value;
    if (!ImGui::SliderInt(id, &next, min, max, text, ImGuiSliderFlags_AlwaysClamp) || next == value) return false;
    if (!typed && !typing(id)) next = std::clamp(stepped(value, next, step, step), min, max);
    if (next == value) return false;
    value = next;
    return true;
}

bool step_slider_hundredths(const char* id, int& value, int min, int max, int step) {
    const bool typed = typing(id);
    float shown = static_cast<float>(value) / 100.0f;
    if (!ImGui::SliderFloat(id, &shown, static_cast<float>(min) / 100.0f, static_cast<float>(max) / 100.0f, "%.2f",
                            ImGuiSliderFlags_AlwaysClamp))
        return false;
    int next = static_cast<int>(std::lround(shown * 100.0f));
    if (!typed && !typing(id) && next != value) next = std::clamp(stepped(value, next, step, 1), min, max);
    if (next == value) return false;
    value = next;
    return true;
}

void text_beside(const char* text, const char* longest) {
    ImGui::SameLine();
    const float room = ImGui::GetContentRegionAvail().x;
    if (room < 16.0f * ImGui::GetFontSize() && room < ImGui::CalcTextSize(longest ? longest : text).x) ImGui::NewLine();
    ImGui::TextWrapped("%s", text);
}

}  // namespace menu_ui
