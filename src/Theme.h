// Copyright (c) 2026
// Use of this source code is governed by a GPLv3 license that can be found in the LICENSE file.

// Shared color theme for the CYD layouts.
// The canvas is 8-bit (RGB332), so values are picked on that grid:
// red/green in steps of ~36, blue in steps of 85.

#pragma once
#include <cstdint>

constexpr uint16_t rgb565(uint8_t r, uint8_t g, uint8_t b) {
    return (uint16_t)(((r & 0xF8) << 8) | ((g & 0xFC) << 3) | (b >> 3));
}

namespace theme {
    constexpr uint16_t BG         = rgb565(0, 0, 0);
    constexpr uint16_t SURFACE    = rgb565(36, 36, 85);     // cards, idle buttons
    constexpr uint16_t SURFACE_HI = rgb565(73, 73, 85);     // separators
    constexpr uint16_t TEXT       = rgb565(219, 219, 255);  // primary text
    constexpr uint16_t MUTED      = rgb565(146, 146, 170);  // secondary text
    constexpr uint16_t ACCENT     = rgb565(0, 219, 170);    // teal: selection
    constexpr uint16_t ACCENT_DK  = rgb565(0, 73, 85);      // teal tint: selected row
    constexpr uint16_t HILITE     = rgb565(255, 182, 0);    // amber: active digit
    constexpr uint16_t GOOD       = rgb565(73, 219, 85);
    constexpr uint16_t WARN       = rgb565(255, 182, 0);
    constexpr uint16_t ERR        = rgb565(255, 73, 85);
    constexpr uint16_t GOOD_DK    = rgb565(0, 73, 0);
    constexpr uint16_t WARN_DK    = rgb565(109, 73, 0);
    constexpr uint16_t ERR_DK     = rgb565(109, 0, 0);
    constexpr uint16_t INFO       = rgb565(109, 182, 255);
    constexpr uint16_t INFO_DK    = rgb565(0, 36, 170);
}

// Layout of the full-height CYD canvas
constexpr int CANVAS_W = 240;
constexpr int CANVAS_H = 320;
constexpr int BAR_TOP  = 276;   // flat action bar: y 276..319
constexpr int BAR_HGT  = 44;

// German state label and chip colors for the status bar
const char* state_label_de();
void        state_colors(uint16_t& fg, uint16_t& bg);
void        drawStateChip(int x, int y);
