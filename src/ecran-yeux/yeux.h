#ifndef YEUX_H
#define YEUX_H

#include <Arduino.h>
#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_GC9A01A.h>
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
    enum State : uint8_t {
        YEUX_STATE_NONE,
        YEUX_STATE_IDLE,
        YEUX_STATE_HAPPY
    };

    RobotEyes();

    // 20 MHz is safer than 40 MHz on jumper wires; raise it if everything is stable
    void begin(uint32_t spiHz = 20000000);
    void setMusicPlaying(bool playing);
    void update();
    State state() const;

private:
    void drawFrame(Adafruit_GC9A01A &display, YeuxFrame frame, bool mirror);
    void showFrame(YeuxFrame frame);

    Adafruit_GC9A01A _left;
    Adafruit_GC9A01A _right;
    uint8_t _csLeft;
    uint8_t _csRight;
    uint8_t _rstPin;

    bool _playing;
    State _state;

    // idle / blink
    bool _blinking;
    uint8_t _blinkIdx;
    unsigned long _lastBlink;
    unsigned long _lastBlinkStep;
    unsigned long _nextBlink;

    // happy
    bool _happyAlt;
    unsigned long _lastHappy;
};

#endif
