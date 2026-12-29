//
//  ButtonHotkey.hpp
//  Moonlight
//

#pragma once

#include <borealis.hpp>
#include <chrono>
#include <cstdint>
#include <string>
#include <vector>

// A hotkey is a sequence of steps. Each step is a set of buttons held
// together, so {{A}, {A}} is "A twice" and {{RB, B}} is "R + B".
using ButtonHotkey = std::vector<std::vector<brls::ControllerButton>>;

uint32_t buttonsMask(const std::vector<brls::ControllerButton>& buttons);
uint32_t controllerButtonsMask(const brls::ControllerState& state);
std::string hotkeyText(const ButtonHotkey& hotkey);

// Recognises one hotkey from the buttons held each frame.
class HotkeyMatcher {
  public:
    // Returns true on the frame the last step of the hotkey is completed.
    bool update(const ButtonHotkey& hotkey, uint32_t buttons,
                std::chrono::steady_clock::time_point now);
    // Buttons down now don't count until they are let go, for frames where
    // the hotkey isn't being watched, like while another screen is open.
    void hold(uint32_t buttons);

  private:
    size_t step = 0;
    uint32_t last = 0;
    uint32_t waitRelease = 0;
    std::chrono::steady_clock::time_point stepTime = {};
};
