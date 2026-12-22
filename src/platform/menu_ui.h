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
// would leave the window).
inline void tip(const char* tooltip) {
    if (!tooltip || !ImGui::BeginItemTooltip()) return;
    ImGui::PushTextWrapPos(ImGui::GetFontSize() * 36.0f);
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

inline bool combo(const char* id, int& value, const char* const* items, int count, const char* tooltip) {
    bool changed = false;
    if (ImGui::BeginCombo(id, items[std::clamp(value, 0, count - 1)])) {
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

// A warning line under the current row of an options table.
inline void warning_row(const char* text) {
    ImGui::TableNextRow();
    ImGui::TableSetColumnIndex(1);
    ImGui::PushTextWrapPos(0.0f);
    ImGui::TextColored(kWarnColor, "%s", text);
    ImGui::PopTextWrapPos();
}

}  // namespace menu_ui
