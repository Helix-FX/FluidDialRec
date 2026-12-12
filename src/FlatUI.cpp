// Copyright (c) 2026
// Use of this source code is governed by a GPLv3 license that can be found in the LICENSE file.

#ifdef CYD_FLAT_BAR
#    include "FlatUI.h"
#    include "System.h"
#    include "Drawing.h"
#    include "Text.h"
#    include <math.h>
extern const GFXfont* font[];

namespace ui {
    void header(const char* title) {
        text(title, MARGIN + 26, HEADER_H / 2, theme::TEXT, SMALL, middle_left);
        uint16_t    fg, bg;
        const char* label = state_label_de();
        state_colors(fg, bg);
        canvas.setFont(font[TINY]);
        int w = canvas.textWidth(label) + 18;
        int x = CANVAS_W - MARGIN - w;
        canvas.fillRoundRect(x, HEADER_H / 2 - 11, w, 22, 11, bg);
        text(label, x + w / 2, HEADER_H / 2 + 1, fg, TINY, middle_center);
    }

    void card(int x, int y, int w, int h, bool selected) {
        canvas.fillRoundRect(x, y, w, h, RADIUS, selected ? theme::ACCENT_DK : theme::SURFACE);
        if (selected) {
            canvas.drawRoundRect(x, y, w, h, RADIUS, theme::ACCENT);
            canvas.drawRoundRect(x + 1, y + 1, w - 2, h - 2, RADIUS - 1, theme::ACCENT);
        }
    }

    static void thickLine(int x0, int y0, int x1, int y1, uint16_t c) {
        canvas.drawWideLine(x0, y0, x1, y1, 1.6f, c);
    }

    void icon(int cx, int cy, int s, icon_t ic, uint16_t c) {
        switch (ic) {
            case ICON_STATUS:  // three bars
                canvas.fillRoundRect(cx - s, cy, s / 2 + 1, s, 2, c);
                canvas.fillRoundRect(cx - s / 4, cy - s / 2, s / 2 + 1, s + s / 2, 2, c);
                canvas.fillRoundRect(cx + s / 2, cy - s, s / 2 + 1, 2 * s, 2, c);
                break;
            case ICON_HOME:  // house
                canvas.fillTriangle(cx - s, cy - 1, cx, cy - s, cx + s, cy - 1, c);
                canvas.fillRect(cx - s * 2 / 3, cy - 1, s * 4 / 3 + 1, s, c);
                break;
            case ICON_JOG: {  // four arrows
                int a = s / 2;
                canvas.fillTriangle(cx, cy - s, cx - a, cy - s + a, cx + a, cy - s + a, c);
                canvas.fillTriangle(cx, cy + s, cx - a, cy + s - a, cx + a, cy + s - a, c);
                canvas.fillTriangle(cx - s, cy, cx - s + a, cy - a, cx - s + a, cy + a, c);
                canvas.fillTriangle(cx + s, cy, cx + s - a, cy - a, cx + s - a, cy + a, c);
                canvas.fillCircle(cx, cy, s / 4 + 1, c);
                break;
            }
            case ICON_PROBE:  // arrow down onto surface
                canvas.fillRect(cx - 1, cy - s, 3, s, c);
                canvas.fillTriangle(cx - s / 2, cy - 2, cx + s / 2, cy - 2, cx, cy + s / 2, c);
                canvas.fillRect(cx - s, cy + s - 2, 2 * s + 1, 3, c);
                break;
            case ICON_TOOL:  // end mill: shank + fluted tip
                canvas.fillRect(cx - s / 3, cy - s, s * 2 / 3 + 1, s, c);
                for (int i = 0; i < 3; ++i) {
                    int y = cy + i * s / 3;
                    thickLine(cx - s / 3, y, cx + s / 3, y + s / 4, c);
                }
                canvas.fillTriangle(cx - s / 3, cy + s, cx + s / 3, cy + s, cx, cy + s + s / 4, c);
                break;
            case ICON_FILES:  // document with folded corner
                canvas.fillRect(cx - s * 2 / 3, cy - s, s, 2 * s, c);
                canvas.fillRect(cx - s * 2 / 3, cy - s / 3, s * 4 / 3, s * 4 / 3 + 1, c);
                canvas.fillTriangle(cx + s / 3, cy - s, cx + s * 2 / 3, cy - s / 3, cx + s / 3, cy - s / 3, c);
                break;
            case ICON_FOLDER:
                canvas.fillRoundRect(cx - s, cy - s * 2 / 3, s, s / 2, 2, c);
                canvas.fillRoundRect(cx - s, cy - s / 3, 2 * s, s + s / 3, 2, c);
                break;
            case ICON_MACRO:  // lightning bolt
                canvas.fillTriangle(cx + s / 3, cy - s, cx - s / 2, cy + s / 6, cx + s / 6, cy + s / 6, c);
                canvas.fillTriangle(cx - s / 3, cy + s, cx + s / 2, cy - s / 6, cx - s / 6, cy - s / 6, c);
                break;
            case ICON_GEAR: {  // ring with teeth
                for (int i = 0; i < 8; ++i) {
                    float a = i * 3.14159f / 4;
                    int   x = cx + (int)(cosf(a) * (s - 2));
                    int   y = cy + (int)(sinf(a) * (s - 2));
                    canvas.fillCircle(x, y, s / 4 + 1, c);
                }
                canvas.fillCircle(cx, cy, s * 3 / 4, c);
                break;
            }
            case ICON_BACK:
                thickLine(cx + s / 3, cy - s * 2 / 3, cx - s / 3, cy, c);
                thickLine(cx - s / 3, cy, cx + s / 3, cy + s * 2 / 3, c);
                break;
            case ICON_CHEVRON:
                thickLine(cx - s / 4, cy - s / 2, cx + s / 4, cy, c);
                thickLine(cx + s / 4, cy, cx - s / 4, cy + s / 2, c);
                break;
            case ICON_PLAY:
                canvas.fillTriangle(cx - s / 2, cy - s, cx - s / 2, cy + s, cx + s, cy, c);
                break;
            case ICON_PAUSE:
                canvas.fillRect(cx - s * 2 / 3, cy - s, s / 2, 2 * s, c);
                canvas.fillRect(cx + s / 6, cy - s, s / 2, 2 * s, c);
                break;
            case ICON_STOP:
                canvas.fillRoundRect(cx - s * 3 / 4, cy - s * 3 / 4, s * 3 / 2, s * 3 / 2, 2, c);
                break;
        }
    }

    void iconBadge(int cx, int cy, int r, icon_t ic, uint16_t color, bool enabled) {
        canvas.fillCircle(cx, cy, r, enabled ? color : theme::SURFACE_HI);
        // The gear's inner hole is punched out in the badge color
        icon(cx, cy, r * 3 / 5, ic, enabled ? theme::BG : theme::MUTED);
        if (ic == ICON_GEAR) {
            canvas.fillCircle(cx, cy, r / 6 + 1, enabled ? color : theme::SURFACE_HI);
        }
    }

    void tile(int x, int y, int w, int h, const char* label, icon_t ic, uint16_t accent, bool enabled, bool selected) {
        // Stacked: badge on top, label centered below (labels need ~80 px)
        card(x, y, w, h, selected);
        int r = (h - 26) / 2;
        if (r > 16) r = 16;
        if (r < 10) r = 10;
        iconBadge(x + w / 2, y + 4 + r, r, ic, accent, enabled);
        text(label, x + w / 2, y + h - 10, enabled ? theme::TEXT : theme::MUTED, TINY, middle_center);
    }

    void row(int x, int y, int w, int h, const char* label, const char* value, bool selected, bool chevron) {
        card(x, y, w, h, selected);
        int right = x + w - 12;
        if (chevron) {
            icon(right - 4, y + h / 2, 12, ICON_CHEVRON, theme::MUTED);
            right -= 16;
        }
        if (value && *value) {
            text(value, right, y + h / 2 + 1, theme::MUTED, TINY, middle_right);
            canvas.setFont(font[TINY]);
            right -= canvas.textWidth(value) + 8;
        }
        auto_text(label, x + 12, y + h / 2 + 1, right - x - 12, theme::TEXT, TINY, middle_left, false, false);
    }

    void pill(int x, int y, int w, int h, const char* label, uint16_t bg, uint16_t fg) {
        canvas.fillRoundRect(x, y, w, h, h / 2, bg);
        text(label, x + w / 2, y + h / 2 + 1, fg, SMALL, middle_center);
    }

    void segments(int x, int y, int w, int h, const char* const* labels, int n, int active) {
        canvas.fillRoundRect(x, y, w, h, RADIUS, theme::SURFACE);
        int sw = w / n;
        for (int i = 0; i < n; ++i) {
            int sx = x + i * sw;
            if (i == active) {
                canvas.fillRoundRect(sx + 2, y + 2, sw - 4, h - 4, RADIUS - 2, theme::GOOD_DK);
            }
            text(labels[i], sx + sw / 2, y + h / 2 + 1, i == active ? theme::GOOD : theme::MUTED, TINY, middle_center);
        }
    }

    void section(const char* label, int y) {
        text(label, MARGIN + 4, y, theme::MUTED, TINY, middle_left);
    }
}
#endif
