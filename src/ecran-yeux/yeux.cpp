#include "yeux.h"
#include <esp_system.h>
#include <string.h>
#include "yeux_frames.h"

namespace {
    // Frames are centered on the 240x240 round screen
    constexpr int FRAME_X = (240 - YEUX_FRAME_W) / 2;
    constexpr int FRAME_Y = (240 - YEUX_FRAME_H) / 2;

    // Small RAM buffer used to send a frame in strips (about 4.9 KB, shared by both eyes)
    constexpr int STRIP_ROWS = 12;
    uint16_t strip[YEUX_FRAME_W * STRIP_ROWS];

    // Blink: open -> half -> almost closed -> closed -> almost closed -> half -> open
    const YeuxFrame BLINK_SEQ[]            = { FR_BLINK1, FR_BLINK2, FR_CLOSED, FR_BLINK2, FR_BLINK1 };
    const unsigned long BLINK_STEP_MS[]    = {         0,         0,        70,         0,         0 };
    constexpr uint8_t BLINK_LEN = sizeof(BLINK_SEQ) / sizeof(BLINK_SEQ[0]);

    const unsigned long HAPPY_FRAME_MS = 350;
}

RobotEyes& RobotEyes::instance() {
    static RobotEyes inst;
    return inst;
}

RobotEyes::RobotEyes()
     :_left(&SPI, EYE_DC, EYE_CS_LEFT, -1),
      _right(&SPI, EYE_DC, EYE_CS_RIGHT, -1),
      _csLeft(EYE_CS_LEFT),
      _csRight(EYE_CS_RIGHT),
      _rstPin(EYE_RST),
      _playing(false),
      _state(YEUX_STATE_NONE),
      _blinking(false),
      _blinkIdx(0),
      _lastBlink(0),
      _lastBlinkStep(0),
      _nextBlink(1200),
      _happyAlt(false),
      _lastHappy(0) {
}

void RobotEyes::begin(uint32_t spiHz) {
    pinMode(_csLeft, OUTPUT);
    pinMode(_csRight, OUTPUT);
    digitalWrite(_csLeft, HIGH);
    digitalWrite(_csRight, HIGH);

    SPI.begin(EYE_SCK, -1, EYE_MOSI, -1);

    pinMode(_rstPin, OUTPUT);
    digitalWrite(_rstPin, LOW);
    delay(50);
    digitalWrite(_rstPin, HIGH);
    delay(150);

    _left.begin(spiHz);
    _right.begin(spiHz);

    // The part of the round screen outside the frame gets the frame's background color
    _left.fillScreen(YEUX_BG_COLOR);
    _right.fillScreen(YEUX_BG_COLOR);

    randomSeed(esp_random());
}

void RobotEyes::setMusicPlaying(uint8_t playing) {
    _playing = playing;
}

RobotEyes::State RobotEyes::state() const {
    return _state;
}

// --------------------------------------------------
// DRAWING
// --------------------------------------------------

// Sends one frame from flash to a screen, a few rows at a time.
// mirror = true flips it horizontally (used for the right eye).
void RobotEyes::drawFrame(Adafruit_GC9A01A &d, YeuxFrame frame, bool mirror) {
    const uint16_t *src = YEUX_FRAMES[frame];

    for (int y0 = 0; y0 < YEUX_FRAME_H; y0 += STRIP_ROWS) {
        int rows = YEUX_FRAME_H - y0;
        if (rows > STRIP_ROWS) rows = STRIP_ROWS;

        for (int r = 0; r < rows; r++) {
            const uint16_t *line = src + (y0 + r) * YEUX_FRAME_W;
            uint16_t *out = strip + r * YEUX_FRAME_W;

            if (mirror) {
                for (int x = 0; x < YEUX_FRAME_W; x++) {
                    out[x] = line[YEUX_FRAME_W - 1 - x];
                }
            } else {
                memcpy(out, line, YEUX_FRAME_W * sizeof(uint16_t));
            }
        }
        d.drawRGBBitmap(FRAME_X, FRAME_Y + y0, strip, YEUX_FRAME_W, rows);
    }
}

void RobotEyes::showFrame(YeuxFrame frame) {
    drawFrame(_left,  frame, YEUX_SWAP_MIRROR);
    drawFrame(_right, frame, !YEUX_SWAP_MIRROR);
}

// --------------------------------------------------
// MAIN UPDATE
// --------------------------------------------------

void RobotEyes::update() {
    const unsigned long now = millis();
    const State wanted = (_playing == 2) ? YEUX_STATE_HAPPY : YEUX_STATE_IDLE;

    if (wanted != _state) {
        _state = wanted;
        _blinking = false;

        if (_state == YEUX_STATE_IDLE) {
            _lastBlink = now;
            _nextBlink = random(900, 1800);
            showFrame(FR_IDLE);
        } else {
            _happyAlt = false;
            _lastHappy = now;
            showFrame(FR_HAPPY1);
        }
        return;
    }

    if (_state == YEUX_STATE_IDLE) {
        if (_blinking) {
            if (now - _lastBlinkStep >= BLINK_STEP_MS[_blinkIdx]) {
                _blinkIdx++;
                if (_blinkIdx >= BLINK_LEN) {
                    _blinking = false;
                    _lastBlink = now;
                    _nextBlink = random(1500, 3500);
                    showFrame(FR_IDLE);
                } else {
                    showFrame(BLINK_SEQ[_blinkIdx]);
                    _lastBlinkStep = millis();
                }
            }
        } else if (now - _lastBlink >= _nextBlink) {
            _blinking = true;
            _blinkIdx = 0;
            showFrame(BLINK_SEQ[0]);
            _lastBlinkStep = millis();
        }
    } else if (_state == YEUX_STATE_HAPPY) {
        if (now - _lastHappy >= HAPPY_FRAME_MS) {
            _lastHappy = now;
            _happyAlt = !_happyAlt;
            showFrame(_happyAlt ? FR_HAPPY2 : FR_HAPPY1);
        }
    }
}