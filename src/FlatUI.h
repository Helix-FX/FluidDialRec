// Copyright (c) 2026
// Use of this source code is governed by a GPLv3 license that can be found in the LICENSE file.

// Flat UI kit for the portrait CYD layout (240x276 canvas + action bar).
// Dark cards, no outlines, one accent color per function, simple vector icons.

#pragma once
#ifdef CYD_FLAT_BAR
#    include <cstdint>
#    include "Theme.h"

namespace ui {
    enum icon_t {
        ICON_STATUS,
        ICON_HOME,
        ICON_JOG,
        ICON_PROBE,
        ICON_TOOL,
        ICON_FILES,
        ICON_MACRO,
        ICON_GEAR,
        ICON_BACK,
        ICON_PLAY,
        ICON_PAUSE,
        ICON_STOP,
        ICON_FOLDER,
        ICON_CHEVRON,
    };

    // Per-function accent colors (picked on the RGB332 grid)
    constexpr uint16_t C_TEAL   = rgb565(0, 219, 170);
    constexpr uint16_t C_BLUE   = rgb565(73, 146, 255);
    constexpr uint16_t C_GREEN  = rgb565(73, 219, 85);
    constexpr uint16_t C_AMBER  = rgb565(255, 182, 0);
    constexpr uint16_t C_PINK   = rgb565(255, 109, 170);
    constexpr uint16_t C_VIOLET = rgb565(182, 109, 255);
    constexpr uint16_t C_ORANGE = rgb565(255, 146, 0);
    constexpr uint16_t C_GREY   = rgb565(146, 146, 170);

    constexpr int MARGIN   = 8;
    constexpr int GAP      = 8;
    constexpr int RADIUS   = 10;
    constexpr int HEADER_H = 34;  // title row

    // Header: title on the left, machine state chip on the right
    void header(const char* title);
    // Plain dark card
    void card(int x, int y, int w, int h, bool selected = false);
    // Icon in a colored circle (or grey when disabled)
    void iconBadge(int cx, int cy, int r, icon_t icon, uint16_t color, bool enabled = true);
    // Bare icon glyph, drawn in color, roughly 2*s x 2*s
    void icon(int cx, int cy, int s, icon_t icon, uint16_t color);
    // Menu tile: badge on the left, label on the right
    void tile(int x, int y, int w, int h, const char* label, icon_t ic, uint16_t accent, bool enabled, bool selected);
    // List row: optional icon, label, value on the right, chevron
    void row(int x, int y, int w, int h, const char* label, const char* value, bool selected, bool chevron = true);
    // Big pill button (primary action)
    void pill(int x, int y, int w, int h, const char* label, uint16_t bg, uint16_t fg);
    // Segmented control, e.g. step sizes
    void segments(int x, int y, int w, int h, const char* const* labels, int n, int active);
    // Section label like "Steuerung"
    void section(const char* label, int y);
}
#endif
