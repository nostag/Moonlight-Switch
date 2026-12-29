//
//  hotkey_recording_dialog.hpp
//  Moonlight
//

#pragma once

#include "ButtonHotkey.hpp"
#include <borealis.hpp>

// Records a hotkey for a few seconds: one button, several held together, or
// a sequence of them. Pressing nothing turns the hotkey off.
class HotkeyRecordingDialog : public brls::Dialog {
  public:
    ~HotkeyRecordingDialog();
    static HotkeyRecordingDialog*
    create(std::string titleText,
           std::function<void(ButtonHotkey)> callback);
    void open() override;

  private:
    brls::Animatable timer;
    std::function<void(ButtonHotkey)> callback;
    std::string titleText;
    ButtonHotkey hotkey;
    uint32_t oldButtons = 0;
    bool stepOpen = false;
    brls::Label* label;

    HotkeyRecordingDialog(brls::Box* box,
                          std::function<void(ButtonHotkey)> callback);

    void reloadLabel();

    void draw(NVGcontext* vg, float x, float y, float width, float height,
              brls::Style style, brls::FrameContext* ctx) override;
};
