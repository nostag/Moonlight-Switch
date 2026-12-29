//
//  hotkey_recording_dialog.cpp
//  Moonlight
//

#include "hotkey_recording_dialog.hpp"

using namespace brls;
using namespace brls::literals;

namespace {
constexpr int RECORDING_SECONDS = 3;
constexpr size_t MAX_STEPS = 6;
}

HotkeyRecordingDialog::HotkeyRecordingDialog(
    Box* box, std::function<void(ButtonHotkey)> callback)
    : Dialog(box), callback(callback) {}

HotkeyRecordingDialog::~HotkeyRecordingDialog() {
    Application::unblockInputs();
}

HotkeyRecordingDialog*
HotkeyRecordingDialog::create(std::string titleText,
                              std::function<void(ButtonHotkey)> callback) {
    Style style = Application::getStyle();

    Label* label = new Label();
    label->setFontSize(style["brls/dialog/fontSize"]);
    label->setHorizontalAlign(HorizontalAlign::CENTER);

    Box* box = new Box();
    box->addView(label);
    box->setAlignItems(AlignItems::CENTER);
    box->setJustifyContent(JustifyContent::CENTER);
    box->setPadding(style["brls/dialog/paddingTopBottom"],
                    style["brls/dialog/paddingLeftRight"],
                    style["brls/dialog/paddingTopBottom"],
                    style["brls/dialog/paddingLeftRight"]);

    auto* dialog = new HotkeyRecordingDialog(box, callback);
    dialog->titleText = titleText;
    dialog->label = label;
    dialog->setCancelable(false);
    dialog->reloadLabel();

    dialog->button1->setHideHighlight(true);
    dialog->button2->setHideHighlight(true);
    dialog->button3->setHideHighlight(true);

    dialog->addButton("common/cancel"_i18n, [] {});
    dialog->addButton("common/confirm"_i18n,
                      [dialog] { dialog->callback(dialog->hotkey); });

    dialog->timer.reset(RECORDING_SECONDS);
    dialog->timer.addStep(0, RECORDING_SECONDS * 1000);
    dialog->timer.setTickCallback([dialog] {
        dialog->button2->setText("common/confirm"_i18n + " (" +
                                 std::to_string((int)dialog->timer + 1) + ")");
    });
    dialog->timer.setEndCallback([dialog](bool finished) {
        if (!finished)
            return;
        dialog->callback(dialog->hotkey);
        dialog->dismiss();
    });
    dialog->timer.start();

    return dialog;
}

void HotkeyRecordingDialog::open() {
    ControllerState state{};
    Application::getPlatform()->getInputManager()->updateUnifiedControllerState(
        &state);
    // Buttons already down, like the A that opened this, don't count.
    oldButtons = controllerButtonsMask(state);
    Dialog::open();
    Application::blockInputs();
}

void HotkeyRecordingDialog::reloadLabel() {
    label->setText(titleText + hotkeyText(hotkey));
}

void HotkeyRecordingDialog::draw(NVGcontext* vg, float x, float y, float width,
                                 float height, Style style, FrameContext* ctx) {
    Dialog::draw(vg, x, y, width, height, style, ctx);

    ControllerState state{};
    Application::getPlatform()->getInputManager()->updateUnifiedControllerState(
        &state);
    const uint32_t buttons = controllerButtonsMask(state);
    const uint32_t pressed = buttons & ~oldButtons;
    oldButtons = buttons;

    bool changed = false;
    for (int i = 0; i < _BUTTON_MAX; i++) {
        if (!(pressed & (1U << i)))
            continue;

        auto button = (ControllerButton)i;
        if (stepOpen && !hotkey.empty()) {
            // Pressed while the step's other buttons are still held: they
            // are part of the same step.
            auto& step = hotkey.back();
            if (std::find(step.begin(), step.end(), button) == step.end())
                step.push_back(button);
        } else if (hotkey.size() < MAX_STEPS) {
            hotkey.push_back({button});
        } else {
            continue;
        }
        stepOpen = true;
        changed = true;
    }

    // A step ends once all of its buttons are let go.
    if (stepOpen && !hotkey.empty() && !(buttons & buttonsMask(hotkey.back())))
        stepOpen = false;

    if (changed)
        reloadLabel();
}
