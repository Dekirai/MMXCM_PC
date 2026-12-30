// Scrolling the settings menu with a controller (menu_scroll.h).
//
// ImGui itself scrolls the focused window with the left stick, a hundred lines of text a second and nothing at
// all while the tab bar, the footer or a text box has the focus; the D-pad moves the focus and brings the item
// it reaches into view, however much text lies between. Here instead:
// - Both sticks scroll, in proportion to their tilt past kRestTilt and to the time passed, fully tilted
//   kLinesPerSecond.
//   The focused area scrolls first (a popup, the list or the text box under the focus), at its end the page
//   goes on; until the stick is let go the area it changed to keeps it. The game's own stick options
//   (exchanged sticks) do not count in the menu, as for its other buttons.
// - A D-pad press whose item is further outside the page than kReach, or that would leave the page while there
//   is more of it, scrolls by kReach instead. Held down, the page moves no faster than with a stick.
// - A focused item that scrolled out of view is let go (A would press something nobody sees); the next press
//   of the D-pad takes the nearest one in view (ImGui starts there then).
#include "platform/menu_scroll.h"

#include "common/log.h"
#include "platform/host.h"
#include "platform/input.h"
#include "platform/overlay.h"

#include <SDL3/SDL.h>
#include <imgui.h>
#include <imgui_internal.h>

#include <algorithm>
#include <cfloat>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <vector>

namespace menu_scroll {
namespace {

constexpr float kLinesPerSecond = 40.0f;  // a page of the menu in about two thirds of a second
constexpr float kReach = 1.0f / 3.0f;     // of the visible height
constexpr float kMostSeconds = 0.1f;      // a slow frame scrolls no further than this much time
constexpr float kRestTilt = 0.4f;         // a stick tilted less scrolls nothing (past_deadzone)

ImGuiID g_page = 0;  // the page's window
std::string g_pageName;

float g_tilt = 0.0f;        // the sticks in this frame, -1 (up) to 1 (down)
float g_rest = 0.0f;        // the part of a pixel left over (windows scroll by whole ones)
ImGuiID g_stickArea = 0;    // the window the tilted stick scrolls
ImGuiID g_glideWindow = 0;  // a D-pad press scrolls this window by g_glide pixels (negative: up)
float g_glide = 0.0f;
float g_glideRest = 0.0f;
double g_paceUntil = 0.0;   // (ImGui's time) a held D-pad moves on after this
bool g_scrolled = false;    // the controller scrolled since the last look at the focus
bool g_stickNoted = false;  // log_sticks: a stick scrolled since the menu opened
bool g_waitForCentre[2] = {};  // left and right stick independently

struct TextBox {
    ImGuiID id = 0;           // the text box these lines are about
    bool reading = false;     // the D-pad scrolls it, B leaves it (reading())
    int frame = -1;           // ImGui's count of the last frame that drew it
    const char* text = nullptr;
    size_t size = 0;
    float width = 0.0f, font = 0.0f;
    std::vector<float> sections;  // where they begin
} g_box;

// The text box is on the page just drawn and has the controller (another tab, a closed menu or another game may
// have taken it away meanwhile).
bool reading() { return g_box.reading && g_box.frame == ImGui::GetFrameCount(); }

float speed() { return kLinesPerSecond * ImGui::GetStyle().FontSizeBase * ImGui::GetStyle().FontScaleDpi; }

bool scrollable(const ImGuiWindow* w) { return w->WasActive && w->ScrollMax.y > 0.0f; }

float room(const ImGuiWindow* w, bool down) { return down ? w->ScrollMax.y - w->Scroll.y : w->Scroll.y; }

ImGuiWindow* page_window() {
    ImGuiWindow* w = g_page ? ImGui::FindWindowByID(g_page) : nullptr;
    return w && w->WasActive ? w : nullptr;
}

// The window of the focused item when that item scrolls by itself (its frame has the focus) and enough of it
// is in view; null: it does not.
ImGuiWindow* focused_area(const ImGuiWindow* nav) {
    const ImGuiContext& g = *ImGui::GetCurrentContext();
    if (!g.NavId) return nullptr;
    for (ImGuiWindow* c : nav->DC.ChildWindows) {
        if (c->ChildId != g.NavId || !scrollable(c)) continue;
        ImRect seen = c->Rect();
        seen.ClipWithFull(nav->InnerRect);
        return seen.GetHeight() * 2.0f >= c->Rect().GetHeight() ? c : nullptr;
    }
    return nullptr;
}

// What a stick scrolls: the focused area, the window around it and so on up to the popup or the menu, then the
// page when the focus is in the tab bar or the footer (or nowhere, after another tab was chosen).
std::vector<ImGuiWindow*> areas() {
    std::vector<ImGuiWindow*> list;
    ImGuiWindow* page = page_window();
    ImGuiWindow* nav = ImGui::GetCurrentContext()->NavWindow;
    if (!nav || !nav->WasActive) nav = page;
    if (!nav) return list;
    if (ImGuiWindow* area = focused_area(nav)) list.push_back(area);
    ImGuiWindow* top = nav;
    for (;; top = top->ParentWindow) {
        list.push_back(top);
        if (!(top->Flags & ImGuiWindowFlags_ChildWindow) || !top->ParentWindow) break;
    }
    if (page && page->RootWindow == top && std::find(list.begin(), list.end(), page) == list.end()) list.push_back(page);
    return list;
}

// Up to `px` whole pixels (negative: up); what the window had no room for.
int scroll(ImGuiWindow* w, int px) {
    const int part = std::min(std::abs(px), static_cast<int>(room(w, px > 0)));
    if (part <= 0) return px;
    ImGui::SetScrollY(w, w->Scroll.y + static_cast<float>(px > 0 ? part : -part));
    g_scrolled = true;
    return px > 0 ? px - part : px + part;
}

// The whole pixels of `amount` and what is left of the last frame; the rest waits for the next one.
int whole_pixels(float amount, float& rest) {
    const float sum = amount + rest;
    const int px = static_cast<int>(sum);
    rest = sum - static_cast<float>(px);
    return px;
}

// How the sticks of every controller stand, in percent of the full way (right and down: positive). For a page that
// scrolls by itself: the log then tells which controller does it.
void log_sticks(const char* when) {
    int count = 0;
    SDL_JoystickID* ids = SDL_GetGamepads(&count);
    for (int i = 0; i < count; ++i) {
        SDL_Gamepad* pad = SDL_GetGamepadFromID(ids[i]);
        if (!pad) continue;
        const auto percent = [&](SDL_GamepadAxis a) { return static_cast<int>(std::lround(SDL_GetGamepadAxis(pad, a) / 327.67)); };
        const char* name = SDL_GetGamepadName(pad);
        log_info("settings menu: %s: %s: left stick %d %% %d %%, right stick %d %% %d %%", when, name ? name : "controller",
                 percent(SDL_GAMEPAD_AXIS_LEFTX), percent(SDL_GAMEPAD_AXIS_LEFTY), percent(SDL_GAMEPAD_AXIS_RIGHTX),
                 percent(SDL_GAMEPAD_AXIS_RIGHTY));
    }
    SDL_free(ids);
}

void scroll_by_stick(float seconds) {
    if (g_tilt == 0.0f) {
        g_rest = 0.0f;
        g_stickArea = 0;
        return;
    }
    if (!g_stickNoted) log_sticks("a stick scrolls");
    g_stickNoted = true;
    int px = whole_pixels(g_tilt * speed() * seconds, g_rest);
    if (!px) return;
    g_glide = 0.0f;
    const std::vector<ImGuiWindow*> list = areas();
    auto at = std::find_if(list.begin(), list.end(), [](const ImGuiWindow* w) { return w->ID == g_stickArea; });
    if (at == list.end()) at = list.begin();
    for (; at != list.end() && px; ++at) {
        const int left = scroll(*at, px);
        if (left != px) g_stickArea = (*at)->ID;
        px = left;
    }
}

// The D-pad scrolls `w`: a press by a third of what it shows, a held button on and on.
void glide(ImGuiWindow* w, bool down, bool held) {
    const float way = down ? 1.0f : -1.0f;
    if (g_glideWindow != w->ID || g_glide * way < 0.0f) {
        g_glideWindow = w->ID;
        g_glide = g_glideRest = 0.0f;
    }
    if (held) g_glide = way * std::max(g_glide * way, speed() * kMostSeconds);
    else g_glide += way * w->InnerRect.GetHeight() * kReach;
}

void scroll_by_glide(float seconds) {
    if (g_glide == 0.0f) return;
    ImGuiWindow* w = ImGui::FindWindowByID(g_glideWindow);
    if (!w || !w->WasActive || room(w, g_glide > 0.0f) < 1.0f) {
        g_glide = 0.0f;
        return;
    }
    const float step = std::min(std::abs(g_glide), speed() * seconds) * (g_glide > 0.0f ? 1.0f : -1.0f);
    g_glide -= step;
    if (const int px = whole_pixels(step, g_glideRest)) scroll(w, px);
}

// The backend's value of a stick direction (0 at its own dead zone, 1 fully tilted) with kRestTilt, or the
// player's stick deadzone where that one is larger, as the dead zone instead; the rest of the way is stretched as in
// the game (input.cpp). With the backend's 24 % a stick that rests about 30 % off its middle or more crept the page up
// by itself, took the focus away and turned the mouse wheel back.
float past_deadzone(float value) {
    constexpr float kBackend = 8000.0f / 32767.0f;  // (thumb_dead_zone, imgui_impl_sdl3.cpp)
    const float own = std::max(kRestTilt, static_cast<float>(host_config().controls.deadzone) / 100.0f);
    return std::max(0.0f, (kBackend + value * (1.0f - kBackend) - own) / (1.0f - own));
}

// The sticks' vertical axes in the events the backend queued for this frame. The events themselves go: ImGui
// never sees a tilted stick, so the backend queues it again every frame.
float take_sticks() {
    ImGuiContext& g = *ImGui::GetCurrentContext();
    float tilt[2] = {};
    int kept = 0;
    for (const ImGuiInputEvent& e : g.InputEventsQueue) {
        if (e.Type == ImGuiInputEventType_Key && e.Key.Key >= ImGuiKey_GamepadLStickLeft &&
            e.Key.Key <= ImGuiKey_GamepadRStickDown) {
            const int stick = e.Key.Key >= ImGuiKey_GamepadRStickLeft ? 1 : 0;
            if (e.Key.Key == ImGuiKey_GamepadLStickUp || e.Key.Key == ImGuiKey_GamepadRStickUp)
                tilt[stick] -= past_deadzone(e.Key.AnalogValue);
            if (e.Key.Key == ImGuiKey_GamepadLStickDown || e.Key.Key == ImGuiKey_GamepadRStickDown)
                tilt[stick] += past_deadzone(e.Key.AnalogValue);
            continue;
        }
        // A held stick must not undo the wheel or move a row during a click or a D-pad press.
        if (e.Type == ImGuiInputEventType_MouseWheel || (e.Type == ImGuiInputEventType_MouseButton && e.MouseButton.Down) ||
            (e.Type == ImGuiInputEventType_Key && e.Key.Down))
            g_waitForCentre[0] = g_waitForCentre[1] = true;
        g.InputEventsQueue[kept++] = e;
    }
    g.InputEventsQueue.resize(kept);
    for (int i = 0; i < 2; ++i) {
        if (tilt[i] == 0.0f) g_waitForCentre[i] = false;
        if (g_waitForCentre[i]) tilt[i] = 0.0f;
    }
    return std::max({0.0f, tilt[0], tilt[1]}) + std::min({0.0f, tilt[0], tilt[1]});
}

// The item ImGui would focus for the last frame's D-pad press (as NavMoveRequestApplyResult picks it).
const ImGuiNavItemData* move_target() {
    const ImGuiContext& g = *ImGui::GetCurrentContext();
    const ImGuiNavItemData &local = g.NavMoveResultLocal, &other = g.NavMoveResultOther;
    if (!local.ID) return other.ID ? &other : nullptr;
    const bool nearer = other.ID && other.Window->ParentWindow == g.NavWindow &&
                        (other.DistBox < local.DistBox || (other.DistBox == local.DistBox && other.DistCenter < local.DistCenter));
    return nearer ? &other : &local;
}

// The D-pad was pressed up or down in the last frame, and ImGui carries the move out in the next NewFrame.
void check_move() {
    ImGuiContext& g = *ImGui::GetCurrentContext();
    if (!g.NavMoveSubmitted || !g.NavWindow || g.NavLayer != ImGuiNavLayer_Main ||
        g.NavInputSource != ImGuiInputSource_Gamepad || (g.NavMoveDir != ImGuiDir_Up && g.NavMoveDir != ImGuiDir_Down) ||
        (g.NavMoveFlags & (ImGuiNavMoveFlags_IsTabbing | ImGuiNavMoveFlags_IsPageMove | ImGuiNavMoveFlags_FocusApi)))
        return;
    const bool down = g.NavMoveDir == ImGuiDir_Down;
    const bool held = ImGui::GetKeyData(down ? ImGuiKey_GamepadDpadDown : ImGuiKey_GamepadDpadUp)->DownDuration > 0.0f;
    const auto cancel = [&] {
        ImGui::NavMoveRequestCancel();
        g.NavInitResult.ID = 0;  // (nor the window's first item, ImGui's choice for a press that finds none)
    };
    const ImGuiNavItemData* target = move_target();
    ImGuiWindow* area = g.NavWindow;
    if (!scrollable(area)) {
        // from the tab bar down or from the footer up: into the page
        ImGuiWindow* page = page_window();
        if (!page || !scrollable(page) || page->RootWindow != area->RootWindow) return;
        const ImRect from = ImGui::WindowRectRelToAbs(area, area->NavRectRel[0]);
        if (down ? from.Min.y >= page->InnerRect.Min.y : from.Max.y <= page->InnerRect.Max.y) return;
        area = page;
    }
    const ImRect& view = area->InnerRect;
    if (!target || target->Window != area) {
        // out of the page, or nowhere: only once its end is in view
        const float left = room(area, down);
        if (left > ImGui::GetFontSize()) {
            cancel();
            glide(area, down, held);
        } else if (left > 0.0f) {
            g_glide = 0.0f;
            ImGui::SetScrollY(area, down ? area->ScrollMax.y : 0.0f);
        }
        return;
    }
    const ImRect item = ImGui::WindowRectRelToAbs(area, target->RectRel);
    const float tall = std::min(item.GetHeight(), view.GetHeight());
    const float outside = down ? item.Min.y + tall - view.Max.y : view.Min.y - (item.Max.y - tall);
    if (outside <= 0.0f) return;
    // (a held D-pad scrolls the few lines to an item too, unless they are the next row's)
    const bool gliding = g_glideWindow == area->ID && g_glide * (down ? 1.0f : -1.0f) > 0.0f;
    if (outside > view.GetHeight() * kReach || (held && (gliding || outside > 3.0f * ImGui::GetFontSize()))) {
        cancel();
        glide(area, down, held);
    } else if (held && g.Time < g_paceUntil) {
        cancel();
    } else {
        g_paceUntil = g.Time + outside / speed();
        g_glide = 0.0f;
    }
}

// The focused item is no longer in view because of the controller's scrolling: nothing has the focus.
void let_go_of_hidden_focus() {
    if (!g_scrolled) return;
    ImGuiContext& g = *ImGui::GetCurrentContext();
    const ImGuiWindow* w = g.NavWindow;
    // (a press just reached an item outside the view, and ImGui scrolls to it in this frame: the next one tells)
    if (w && w->ScrollTarget.y != FLT_MAX) return;
    g_scrolled = false;
    if (!w || !w->WasActive || !scrollable(w) || !g.NavId || g.ActiveId || g.NavLayer != ImGuiNavLayer_Main) return;
    if (!w->InnerRect.Overlaps(ImGui::WindowRectRelToAbs(const_cast<ImGuiWindow*>(w), w->NavRectRel[0]))) g.NavId = 0;
}

bool controller() {
    const ImGuiIO& io = ImGui::GetIO();
    return (io.BackendFlags & ImGuiBackendFlags_HasGamepad) && (io.ConfigFlags & ImGuiConfigFlags_NavEnableGamepad);
}

// The name printed on a button of player 1's controller.
std::string button(int b) {
    return input::glyph_label(input::glyph_state_for(input::pad_family(0)).set,
                              {input::PadSource::kButton, static_cast<u8>(b)});
}
// (B closes and leaves: the east button, on a GameCube controller the west one, overlay::cancel_pressed)
std::string cancel_name() {
    return button(input::pad_family(0) == input::Family::kGameCube ? SDL_GAMEPAD_BUTTON_WEST : SDL_GAMEPAD_BUTTON_EAST);
}

// Where the text box's sections begin: the rows of the wrapped text, counted as InputTextMultiline does.
void find_sections(const std::string& text, SectionOf section, float width) {
    const float font = ImGui::GetFontSize();
    if (g_box.text == text.data() && g_box.size == text.size() && g_box.width == width && g_box.font == font) return;
    g_box.text = text.data();
    g_box.size = text.size();
    g_box.width = width;
    g_box.font = font;
    g_box.sections.clear();
    const char *const end = text.data() + text.size(), *s = text.data();
    std::string_view current;
    bool lineStart = true, titleBefore = false;
    for (int row = 0; s < end; ++row) {
        if (lineStart) {
            const std::string_view here = section({s, static_cast<size_t>(std::find(s, end, '\n') - s)});
            const bool begins = !here.empty() && here != current;
            // (a chapter right below its title is one place with it)
            if (begins && !titleBefore) g_box.sections.push_back(static_cast<float>(row) * font);
            if (begins) current = here;
            titleBefore = begins;
        }
        s = ImFontCalcWordWrapPositionEx(ImGui::GetFont(), font, s, end, width, ImDrawTextFlags_WrapKeepBlanks);
        lineStart = s < end && *s == '\n';
        if (lineStart) ++s;
    }
}

// The section at the top of the text box, -1 before the first.
int section_at(float y) {
    int n = -1;
    for (const float at : g_box.sections)
        if (at <= y + 1.0f) ++n;
    return n;
}

}  // namespace

void opened() {
    g_box.reading = false;
    g_glide = 0.0f;
    g_waitForCentre[0] = g_waitForCentre[1] = true;
    g_stickNoted = false;
    log_sticks("opened");
}

void before_new_frame() {
    if (!reading()) g_box.reading = false;
    g_tilt = take_sticks();
    check_move();
}

void after_new_frame() {
    let_go_of_hidden_focus();
    const float seconds = std::min(ImGui::GetIO().DeltaTime, kMostSeconds);
    scroll_by_stick(seconds);
    scroll_by_glide(seconds);
}

bool takes_cancel() {
    const ImGuiContext& g = *ImGui::GetCurrentContext();
    if (reading()) return true;
    // (a child window ImGui entered, the lexicon's list: B goes back to the page)
    const ImGuiWindow* w = g.NavWindow;
    return w && w->WasActive && w->RootWindowForNav != w->RootWindow;
}

void page(const char* name) {
    g_page = ImGui::GetCurrentWindow()->ID;
    g_pageName = name;
}

void text_box(const char* label, std::string& text, SectionOf section, float height) {
    ImGuiContext& g = *ImGui::GetCurrentContext();
    const ImGuiWindow* parent = ImGui::GetCurrentWindow();
    if (controller()) {
        const std::string a = button(SDL_GAMEPAD_BUTTON_SOUTH), b = cancel_name();
        if (g.NavId != ImGui::GetID(label)) ImGui::TextDisabled("Choose it with the D-pad to scroll it.");
        else if (!g_box.reading) ImGui::TextDisabled("%s: scroll it with the D-pad (a stick scrolls it too).", a.c_str());
        else ImGui::TextDisabled("Up / down: scroll.  Left / right: chapters and sections.  %s: leave.", b.c_str());
    }
    ImGui::InputTextMultiline(label, text.data(), text.size() + 1, ImVec2(-1.0f, height),
                              ImGuiInputTextFlags_ReadOnly | ImGuiInputTextFlags_WordWrap);
    const ImGuiID id = ImGui::GetItemID();
    ImGuiWindow* w = nullptr;
    for (ImGuiWindow* c : parent->DC.ChildWindows)
        if (c->ChildId == id) w = c;
    if (g_box.id != id) {
        g_box = TextBox{};
        g_box.id = id;
    }
    g_box.frame = ImGui::GetFrameCount();
    const bool focused = w && controller() && g.NavId == id && g.ActiveId != id && g.NavInputSource == ImGuiInputSource_Gamepad;
    if (!focused) g_box.reading = false;
    else if (g.NavJustMovedToId == id || ImGui::IsKeyPressed(ImGuiKey_GamepadFaceDown, 0, id)) {
        g_box.reading = true;
        g_box.text = nullptr;  // (the sections are looked up again)
    }
    if (focused) ImGui::SetKeyOwner(ImGuiKey_GamepadFaceDown, id);  // (A reads on; it does not start editing)
    if (g_box.reading) {
        find_sections(text, section, w->WorkRect.Max.x - w->DC.CursorStartPos.x - ImGui::GetStyle().FramePadding.x);
        const ImGuiInputFlags repeat = ImGuiInputFlags_Repeat | static_cast<ImGuiInputFlags>(ImGuiInputFlags_RepeatRateNavMove);
        for (const ImGuiKey key : {ImGuiKey_GamepadDpadUp, ImGuiKey_GamepadDpadDown}) {
            const bool down = key == ImGuiKey_GamepadDpadDown;
            const bool more = room(w, down) >= 1.0f;
            if (more && ImGui::IsKeyPressed(key, repeat, id)) glide(w, down, ImGui::GetKeyData(key)->DownDuration > 0.0f);
            // (at the end the next press belongs to the page again, not the one that got there)
            if (more || ImGui::IsKeyDown(key, id)) ImGui::SetKeyOwner(key, id);
        }
        const int at = section_at(w->Scroll.y), count = static_cast<int>(g_box.sections.size());
        const auto show = [&](float y) {
            g_glide = 0.0f;
            ImGui::SetScrollY(w, std::min(y, w->ScrollMax.y));
        };
        if (ImGui::IsKeyPressed(ImGuiKey_GamepadDpadRight, repeat, id))
            show(at + 1 < count ? g_box.sections[static_cast<size_t>(at + 1)] : w->ScrollMax.y);
        if (ImGui::IsKeyPressed(ImGuiKey_GamepadDpadLeft, repeat, id)) {
            // (back to this section's title first)
            const bool inside = at >= 0 && w->Scroll.y > g_box.sections[static_cast<size_t>(at)] + 1.0f;
            const int to = inside ? at : at - 1;
            show(to >= 0 ? g_box.sections[static_cast<size_t>(to)] : 0.0f);
        }
        for (const ImGuiKey key : {ImGuiKey_GamepadDpadLeft, ImGuiKey_GamepadDpadRight, ImGuiKey_GamepadFaceRight})
            ImGui::SetKeyOwner(key, id);
        if (overlay::cancel_pressed()) g_box.reading = false;
    }
}

std::string help(float width) {
    if (!controller()) return "";
    const ImGuiWindow* nav = ImGui::GetCurrentContext()->NavWindow;
    const std::string sticks = "Sticks: scroll",
                      tabs = button(SDL_GAMEPAD_BUTTON_LEFT_SHOULDER) + " / " + button(SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER) + ": tabs",
                      back = cancel_name() + (takes_cancel() ? ": leave" : ": close");
    const std::string wide = "   ";
    std::vector<std::string> lines = {tabs + wide + sticks + wide + back, tabs + wide + sticks, sticks};
    if (reading()) {
        lines = {"D-pad: scroll, chapters" + wide + back, "D-pad: scroll" + wide + back, back};
    } else if (takes_cancel()) {
        lines = {sticks + wide + back, back};
    } else if (nav && nav->WasActive && focused_area(nav) && ImGui::GetCurrentContext()->NavId != g_box.id) {
        // the lexicon's list has the focus: A goes in (the spoiler log says so itself)
        lines = {button(SDL_GAMEPAD_BUTTON_SOUTH) + ": the list" + wide + sticks, sticks};
    }
    for (const std::string& line : lines)
        if (ImGui::CalcTextSize(line.c_str()).x <= width) return line;
    return "";
}

void buttons_line() {
    if (!controller()) return;
    ImGui::PushStyleColor(ImGuiCol_Text, ImGui::GetStyle().Colors[ImGuiCol_TextDisabled]);
    ImGui::TextWrapped("This menu with a controller: %s / %s change the tab, the D-pad moves the focus and scrolls, both sticks "
                       "scroll, %s chooses, %s goes back and closes.",
                       button(SDL_GAMEPAD_BUTTON_LEFT_SHOULDER).c_str(), button(SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER).c_str(),
                       button(SDL_GAMEPAD_BUTTON_SOUTH).c_str(), cancel_name().c_str());
    ImGui::PopStyleColor();
}

void test_row() {
    static FILE* out = nullptr;
    static int row = 0;
    if (!out) {
        out = std::fopen("menu_pad.csv", "w");
        if (!out) return;
        std::fprintf(out, "row,time,page,scroll,max,height,content,inner,innermax,window,focus,top,bottom,visible,popup,active,reading\n");
    }
    const ImGuiContext& g = *ImGui::GetCurrentContext();
    const ImGuiWindow *w = page_window(), *in = nullptr;
    if (!w) return;
    for (const ImGuiWindow* c : w->DC.ChildWindows)
        if (!in && scrollable(c)) in = c;
    ImGuiWindow* nav = g.NavWindow;
    ImRect r;  // the focused item, from the page's upper edge
    if (nav && g.NavId) r = ImGui::WindowRectRelToAbs(nav, nav->NavRectRel[0]);
    const char* name = nav ? nav->Name : "-";
    if (const char* slash = std::strrchr(name, '/')) name = slash + 1;
    std::fprintf(out, "%d,%.4f,%s,%.0f,%.0f,%.0f,%.0f,%.0f,%.0f,%s,%08X,%.0f,%.0f,%d,%d,%d,%d\n", row++, g.Time, g_pageName.c_str(),
                 w->Scroll.y, w->ScrollMax.y, w->InnerRect.GetHeight(), w->ContentSize.y, in ? in->Scroll.y : -1.0f,
                 in ? in->ScrollMax.y : -1.0f, name, g.NavId, r.Min.y - w->InnerRect.Min.y, r.Max.y - w->InnerRect.Min.y,
                 g.NavCursorVisible ? 1 : 0, g.OpenPopupStack.Size, g.ActiveId ? 1 : 0, reading() ? 1 : 0);
    std::fflush(out);
}

}  // namespace menu_scroll
