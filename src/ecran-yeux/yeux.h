#pragma once

#include <Arduino.h>
#include <SPI.h>
#include <Adafruit_GC9A01A.h>
#include <Adafruit_GFX.h>
#include "yeux_frames.h"

// 0 = normal, 1 = swap which eye gets the flipped image
#define YEUX_SWAP_MIRROR 1

// ESP32-WROOM-32 display wiring
#define EYE_SCK       18
#define EYE_MOSI      23

// If the left/right images look swapped on the robot, swap these two numbers
#define EYE_CS_LEFT   4
#define EYE_CS_RIGHT  5

#define EYE_DC        22
#define EYE_RST       21



class RobotEyes {
public:
    enum State {
        YEUX_STATE_NONE,
        YEUX_STATE_IDLE,
        YEUX_STATE_HAPPY
    };

    // Singleton access point
    static RobotEyes& instance();

    // Prevent copying or moving
    RobotEyes(const RobotEyes&) = delete;
    RobotEyes& operator=(const RobotEyes&) = delete;
    RobotEyes(RobotEyes&&) = delete;
    RobotEyes& operator=(RobotEyes&&) = delete;

    void begin(uint32_t spiHz = 40000000);
    void setMusicPlaying(uint8_t playing);
    State state() const;
    void update();

private:
    // Private constructor so only instance() can create it
    RobotEyes();

    void drawFrame(Adafruit_GC9A01A &d, YeuxFrame frame, bool mirror);
    void showFrame(YeuxFrame frame);

    Adafruit_GC9A01A _left;
    Adafruit_GC9A01A _right;
    uint8_t _csLeft;
    uint8_t _csRight;
    uint8_t _rstPin;
    uint8_t _playing;
    State _state;
    bool _blinking;
    uint8_t _blinkIdx;
    unsigned long _lastBlink;
    unsigned long _lastBlinkStep;
    unsigned long _nextBlink;
    bool _happyAlt;
    unsigned long _lastHappy;
};
