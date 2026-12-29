// Layout helpers shared by the settings menu's tabs (settings_menu.cpp, controls_menu.cpp).
#pragma once

#include "platform/settings.h"

#include <imgui.h>

#include <algorithm>

namespace menu_ui {

inline const ImVec4 kWarnColor(1.0f, 0.78f, 0.3f, 1.0f);
inline float dpi = 1.0f;  // the display scale of the menu frame being built

// A two-column table of label and control.
inline bool begin_options(const char* id) {
    if (!ImGui::BeginTable(id, 2, ImGuiTableFlags_SizingStretchProp)) return false;
    ImGui::TableSetupColumn("label", ImGuiTableColumnFlags_WidthFixed, 235.0f * dpi);
    ImGui::TableSetupColumn("control", ImGuiTableColumnFlags_WidthStretch);
    return true;
}

// The last item's tooltip, in lines of about 70 characters (ImGui's own tooltips never wrap: a long one
// would leave the window), shorter ones in a small window or with a large menu size.
inline void tip(const char* tooltip) {
    if (!tooltip || !ImGui::IsItemHovered(ImGuiHoveredFlags_ForTooltip)) return;
    const ImGuiStyle& style = ImGui::GetStyle();
    const ImVec2 pad = style.WindowPadding, edge = style.DisplaySafeAreaPadding, view = ImGui::GetMainViewport()->Size;
    const float wrap = std::min(ImGui::GetFontSize() * 36.0f, view.x - 2.0f * edge.x - pad.x);
    // Where a tooltip fits on no side of its item, ImGui keeps the pointer free and lets the text run out of the
    // window. Then it goes over the item, within the window.
    const ImVec2 text = ImGui::CalcTextSize(tooltip, nullptr, false, wrap - pad.x);
    const ImVec2 size(text.x + 2.0f * pad.x, text.y + 2.0f * pad.y);
    const ImVec2 min = ImGui::GetItemRectMin(), max = ImGui::GetItemRectMax();
    const float gap = 24.0f * style.MouseCursorScale;  // (at most what ImGui keeps free around the pointer)
    const float beside = std::max(min.x, view.x - max.x) - gap - edge.x;
    const float above = std::max(min.y, view.y - max.y) - gap - edge.y;  // (or below)
    if (size.x > beside && size.y > above)
        ImGui::SetNextWindowPos(ImVec2(std::max(edge.x, std::min(min.x, view.x - edge.x - size.x)),
                                       std::max(edge.y, std::min(max.y, view.y - edge.y - size.y))));
    if (!ImGui::BeginTooltip()) return;
    ImGui::PushTextWrapPos(wrap);
    ImGui::TextUnformatted(tooltip);
    ImGui::PopTextWrapPos();
    ImGui::EndTooltip();
}

inline void row(const char* label, const char* tooltip) {
    ImGui::TableNextRow();
    ImGui::TableSetColumnIndex(0);
    ImGui::AlignTextToFramePadding();
    ImGui::TextUnformatted(label);
    tip(tooltip);
    ImGui::TableSetColumnIndex(1);
    ImGui::SetNextItemWidth(std::min(ImGui::GetContentRegionAvail().x - 90.0f * dpi, 330.0f * dpi));
}

inline void tag(settings::Apply a, bool show = true) {
    if (!show) return;
    ImGui::SameLine();
    ImGui::TextDisabled(a == settings::Apply::OnApply ? "(Apply)" : "(restart)");
}

// `shown`: what the closed combo says instead of the item's name.
inline bool combo(const char* id, int& value, const char* const* items, int count, const char* tooltip,
                  const char* shown = nullptr) {
    bool changed = false;
    if (ImGui::BeginCombo(id, shown ? shown : items[std::clamp(value, 0, count - 1)])) {
        for (int i = 0; i < count; ++i) {
            if (ImGui::Selectable(items[i], i == value)) {
                changed = i != value;
                value = i;
            }
            if (i == value) ImGui::SetItemDefaultFocus();
        }
        ImGui::EndCombo();
    }
    tip(tooltip);
    return changed;
}

// A slider of percents that moves in multiples of `step`, with the mouse, the keyboard and a controller. A value
// between two steps (typed with Ctrl+click, or from settings.ini) stays until the slider is moved.
bool step_slider(const char* id, int& value, int min, int max, int step);
// The same for a value in hundredths, shown as 1.00; the mouse reaches every hundredth.
bool step_slider_hundredths(const char* id, int& value, int min, int max, int step);

// A wrapped text (a path, a status) to the right of a row's buttons, or below them where that leaves it only a
// few letters a line. `longest`: the longest text the row can show, so that the text never changes sides.
void text_beside(const char* text, const char* longest = nullptr);

// A warning line under the current row of an options table.
inline void warning_row(const char* text) {
    ImGui::TableNextRow();
    ImGui::TableSetColumnIndex(1);
    ImGui::PushTextWrapPos(0.0f);
    ImGui::TextColored(kWarnColor, "%s", text);
    ImGui::PopTextWrapPos();
}

}  // namespace menu_ui
