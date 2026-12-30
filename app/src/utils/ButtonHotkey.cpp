//
//  ButtonHotkey.cpp
//  Moonlight
//

#include "ButtonHotkey.hpp"

using namespace brls::literals;

namespace {
// The next step of a sequence has to come within this time of the last one.
constexpr auto HOTKEY_STEP_WINDOW = std::chrono::milliseconds(700);

bool isNavigationButton(int button) {
    return button == brls::BUTTON_NAV_UP || button == brls::BUTTON_NAV_DOWN ||
           button == brls::BUTTON_NAV_LEFT || button == brls::BUTTON_NAV_RIGHT;
}
}

uint32_t buttonsMask(const std::vector<brls::ControllerButton>& buttons) {
    uint32_t mask = 0;
    for (auto button : buttons)
        if (button >= 0 && button < brls::_BUTTON_MAX)
            mask |= 1U << button;
    return mask;
}

uint32_t controllerButtonsMask(const brls::ControllerState& state) {
    uint32_t mask = 0;
    for (int i = 0; i < brls::_BUTTON_MAX; i++)
        if (state.buttons[i] && !isNavigationButton(i))
            mask |= 1U << i;
    return mask;
}

std::string hotkeyText(const ButtonHotkey& hotkey) {
    if (hotkey.empty())
        return "settings/hotkey_none"_i18n;

    std::string text;
    for (size_t step = 0; step < hotkey.size(); step++) {
        if (step > 0)
            text += ", ";
        for (size_t i = 0; i < hotkey[step].size(); i++) {
            if (i > 0)
                text += " + ";
            text += brls::Hint::getKeyIcon(hotkey[step][i], true);
        }
    }
    return text;
}

void HotkeyMatcher::hold(uint32_t buttons) {
    step = 0;
    last = buttons;
    waitRelease |= buttons;
}

bool HotkeyMatcher::update(const ButtonHotkey& hotkey, uint32_t buttons,
                           std::chrono::steady_clock::time_point now) {
    const uint32_t pressed = buttons & ~last;
    last = buttons;

    if (hotkey.empty()) {
        step = 0;
        waitRelease = 0;
        return false;
    }

    // After the hotkey fires, its buttons must be let go before it can fire
    // again, so holding them doesn't repeat it.
    if (waitRelease) {
        waitRelease &= buttons;
        if (waitRelease)
            return false;
    }

    if (step >= hotkey.size() ||
        (step > 0 && now - stepTime > HOTKEY_STEP_WINDOW))
        step = 0;

    uint32_t mask = buttonsMask(hotkey[step]);
    if (pressed & ~mask) {
        // Another button broke the sequence; it may still start it over.
        step = 0;
        mask = buttonsMask(hotkey[0]);
        if (pressed & ~mask)
            return false;
    }

    if (mask && (buttons & mask) == mask && (pressed & mask)) {
        step++;
        stepTime = now;
        if (step == hotkey.size()) {
            step = 0;
            uint32_t all = 0;
            for (auto& keys : hotkey)
                all |= buttonsMask(keys);
            waitRelease = buttons & all;
            return true;
        }
    }
    return false;
}
