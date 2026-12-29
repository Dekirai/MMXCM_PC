// The settings menu's text beside a row's buttons (menu_ui.h).
#include "platform/menu_ui.h"

namespace menu_ui {
void text_beside(const char* text, const char* longest) {
    ImGui::SameLine();
    const float room = ImGui::GetContentRegionAvail().x;
    if (room < 16.0f * ImGui::GetFontSize() && room < ImGui::CalcTextSize(longest ? longest : text).x) ImGui::NewLine();
    ImGui::TextWrapped("%s", text);
}

}  // namespace menu_ui
