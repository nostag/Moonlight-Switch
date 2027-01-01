//
//  streaming_input_overlay.hpp
//  Moonlight
//
//  Created by Даниил Виноградов on 25.08.2021.
//

#pragma once

#include "keyboard_view.hpp"
#include "streaming_view.hpp"
#include <borealis.hpp>
#include <chrono>

class StreamingInputOverlay : public brls::Box {
  public:
    StreamingInputOverlay(StreamingView* streamView);
    ~StreamingInputOverlay() override;

    void show();

    void draw(NVGcontext* vg, float x, float y, float width, float height,
              brls::Style style, brls::FrameContext* ctx) override;
    brls::AppletFrame* getAppletFrame() override;
    void onFocusGained() override;
    bool isTranslucent() override { return true; }

  private:
    StreamingView* streamView;
    KeyboardView* keyboard = nullptr;
    bool isKeyboardOpen = false;
    bool hideHints = false;

    // Player one's gyroscope moves the cursor like a pointer.
    brls::Event<brls::SensorEvent>::Subscription gyroSubscription;
    std::chrono::steady_clock::time_point lastGyroEvent = {};
    float gyroRemainderX = 0;
    float gyroRemainderY = 0;
    void handleGyro(const brls::SensorEvent& event);

    void toggleKeyboard();
    void refreshKeyboard();
    void toggleHintsVisibility();

    void populateHintWithDefaultItems();
    void populateHintWithKeyboardItems();

    BRLS_BIND(brls::Box, inner, "inner");
    BRLS_BIND(brls::Box, hintBar, "hint_bar");
    BRLS_BIND(brls::AppletFrame, applet, "applet");

    std::vector<brls::ActionIdentifier> actionsToFree;
};
