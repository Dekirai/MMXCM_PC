// Leaving the game: when it was last saved, and the settings menu's button (leave_game.h).
#include "platform/leave_game.h"

#include "platform/game_state.h"
#include "platform/host.h"
#include "platform/overlay.h"

#include <imgui.h>

#include <chrono>
#include <cstdio>

namespace leave_game {
namespace {

using Clock = std::chrono::steady_clock;

bool g_saved = false;
Clock::time_point g_savedAt;

bool g_open = false;    // the button was pressed: the popup opens
bool g_asking = false;  // ... and is open

constexpr const char* kPopup = "Exit game?";

}  // namespace

void saved() {
    g_saved = true;
    g_savedAt = Clock::now();
}

void forget() { g_saved = false; }

std::string last_save(int language) {
    if (!g_saved) return {};
    const int l = language == 1 || language == 2 ? language : 0;
    const int minutes = static_cast<int>(std::chrono::duration_cast<std::chrono::minutes>(Clock::now() - g_savedAt).count());
    static const char* const kNow[3] = {"Last save: just now", "Dernière sauvegarde : à l'instant",
                                        "Zuletzt gespeichert: gerade eben"};
    static const char* const kMinutes[3] = {"Last save: %d min ago", "Dernière sauvegarde : il y a %d min",
                                            "Zuletzt gespeichert: vor %d Min."};
    static const char* const kHours[3] = {"Last save: %d h %02d min ago", "Dernière sauvegarde : il y a %d h %02d",
                                          "Zuletzt gespeichert: vor %d Std. %02d Min."};
    if (minutes < 1) return kNow[l];
    char line[96];
    if (minutes < 60) std::snprintf(line, sizeof(line), kMinutes[l], minutes);
    else std::snprintf(line, sizeof(line), kHours[l], minutes / 60, minutes % 60);
    return line;
}

void draw_button() {
    if (ImGui::Button(kButton)) g_open = true;
    ImGui::SetItemTooltip("Leaves the game. It asks first.");
}

void draw_popup() {
    if (g_open) {
        g_open = false;
        g_asking = true;
        ImGui::OpenPopup(kPopup);
    }
    const ImVec2 display = ImGui::GetIO().DisplaySize;
    ImGui::SetNextWindowPos(ImVec2(display.x * 0.5f, display.y * 0.5f), ImGuiCond_Always, ImVec2(0.5f, 0.5f));
    if (!ImGui::BeginPopupModal(kPopup, nullptr, ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoSavedSettings)) {
        g_asking = false;
        return;
    }
    if (!g_asking) {  // (left open by ImGui after the menu closed: the question is gone)
        ImGui::CloseCurrentPopup();
        ImGui::EndPopup();
        return;
    }
    ImGui::PushTextWrapPos(display.x * 0.85f);  // (a small window or a large menu size)
    if (game_state::in_game()) {
        ImGui::TextUnformatted("Leave the game? Everything since the last save is lost.");
        if (const std::string line = last_save(0); !line.empty()) ImGui::TextDisabled("%s", line.c_str());
    } else {
        ImGui::TextUnformatted("Leave the game?");
    }
    ImGui::PopTextWrapPos();
    const ImVec2 button(ImGui::GetFontSize() * 6.0f, 0.0f);
    if (ImGui::Button("Yes", button)) {
        g_asking = false;
        ImGui::CloseCurrentPopup();
        overlay::request_close();  // (as Close does: a chosen internal resolution or MSAA level still counts)
        host_quit("Exit game in the settings menu");
    }
    ImGui::SameLine();
    // (the highlight starts here; Esc and the controller's B are No as well)
    if (ImGui::Button("No", button) || (g_asking && overlay::cancel_pressed())) {
        g_asking = false;
        ImGui::CloseCurrentPopup();
    }
    ImGui::SetItemDefaultFocus();
    ImGui::EndPopup();
}

void menu_closed() { g_open = g_asking = false; }

}  // namespace leave_game
