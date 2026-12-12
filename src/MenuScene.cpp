#include "Menu.h"
#include "PieMenu.h"
#ifdef USE_WMB_FSS
#    include "FileMenu.h"
#endif
#include "System.h"
#ifdef USE_WIFI
#    include "WiFiSetupScene.h"
#endif

void noop(void* arg) {}

const int buttonRadius = 30;

static const char* menu_help_text[] = { "FluidDial",
                                        "Touch icon for scene",
                                        "Touch center for help",
                                        "Flick left to go back",
                                        "Authors: @bdring,@Mitch",
                                        "Bradley,@bDuthieDev,",
                                        "@Design8Studio",
                                        "WiFi by @Figamore",
                                        NULL };

// PieMenu axisMenu("Axes", buttonRadius);

class LB : public RoundButton {
public:
    LB(const char* text, callback_t callback, color_t base_color) :
        RoundButton(text, callback, buttonRadius, base_color, GREEN, BLUE, WHITE) {}
    LB(const char* text, Scene* scene, color_t base_color) : RoundButton(text, scene, buttonRadius, base_color, GREEN, BLUE, WHITE) {}
};

constexpr int LIGHTYELLOW = 0xFFF0;
class IB : public ImageButton {
public:
    IB(const char* text, callback_t callback, const char* filename) : ImageButton(text, callback, filename, buttonRadius, WHITE) {}
    IB(const char* text, Scene* scene, const char* filename) : ImageButton(text, scene, filename, buttonRadius, WHITE) {}
};

extern Scene homingScene;
//extern Scene joggingScene;
//extern Scene joggingScene2;
extern Scene multiJogScene;
extern Scene probingScene;
extern Scene toolchangeScene;
extern Scene statusScene;
extern Scene macroMenu;

#ifdef USE_WMB_FSS
extern Scene wmbFileSelectScene;
#else
extern Scene fileSelectScene;
#endif

Scene& jogScene = multiJogScene;

extern Scene controlScene;
extern Scene aboutScene;

IB statusButton("Status", &statusScene, "statustp.png");
IB homingButton("Homing", &homingScene, "hometp.png");
IB jogButton("Jog", &jogScene, "jogtp.png");
IB probeButton("Probe", &probingScene, "probetp.png");
IB toolchangeButton("Tools", &toolchangeScene, "toolchangetp.png");

#ifdef USE_WMB_FSS
IB filesButton("Files", &wmbFileSelectScene, "filestp.png");
#else
IB filesButton("Files", &fileSelectScene, "filestp.png");
#endif

IB controlButton("Macros", &macroMenu, "macrostp.png");
#ifdef USE_WIFI
// WiFi scene replaces About button; will reintroduce display orientation later
extern WiFiSetupScene wifiSetupScene;
IB setupButton("Settings", &wifiSetupScene, "abouttp.png");
#else
IB setupButton("About", &aboutScene, "abouttp.png");
#endif

#ifdef CYD_FLAT_BAR
#    include "FlatUI.h"
// Flat 2x4 tile grid for the portrait CYD. Tap a tile to open it,
// the encoder moves the selection, the middle bar button opens it.
static const char*    tile_label[]  = { "Status", "Referenz", "Jog", "Antasten", "Werkzeug", "Dateien", "Makros", "System" };
static const ui::icon_t tile_icon[] = { ui::ICON_STATUS, ui::ICON_HOME, ui::ICON_JOG,   ui::ICON_PROBE,
                                        ui::ICON_TOOL,   ui::ICON_FILES, ui::ICON_MACRO, ui::ICON_GEAR };
static const uint16_t tile_color[]  = { ui::C_BLUE, ui::C_TEAL,   ui::C_GREEN,  ui::C_AMBER,
                                        ui::C_PINK, ui::C_ORANGE, ui::C_VIOLET, ui::C_GREY };

class MenuScene : public Menu {
    static const int COLS   = 2;
    static const int GRID_Y = ui::HEADER_H + 2;
    static const int GRID_B = 272;
    static const int TGAP   = 6;
    int              _pressed = -1;

    int rows() { return (num_items() + COLS - 1) / COLS; }
    int tile_w() { return (CANVAS_W - 2 * ui::MARGIN - (COLS - 1) * TGAP) / COLS; }
    int tile_h() { return (GRID_B - GRID_Y - (rows() - 1) * TGAP) / rows(); }

    int itemAt(int x, int y) {
        if (y < GRID_Y || y >= GRID_B) return -1;
        int c = (x - ui::MARGIN) / (tile_w() + TGAP);
        int r = (y - GRID_Y) / (tile_h() + TGAP);
        if (c < 0) c = 0;
        if (c >= COLS) c = COLS - 1;
        int i = r * COLS + c;
        return (i >= 0 && i < num_items()) ? i : -1;
    }
    void open(int i) {
        if (i < 0 || _items[i]->disabled()) return;
        select(i);
        ackBeep();
        invoke();
    }

public:
    MenuScene() : Menu("Main", menu_help_text) {}
    void disableIcons() {
        for (auto it : _items) it->disable();
        setupButton.enable();
    }
    void enableIcons() {
        for (auto it : _items) it->enable();
    }
    void onEntry(void* arg) override {
        Menu::onEntry(arg);
        if (state == Disconnected) {
            disableIcons();
        } else {
            enableIcons();
        }
    }
    void reDisplay() override {
        background();
        ui::header("LowRider");
        for (int i = 0; i < num_items(); ++i) {
            int x = ui::MARGIN + (i % COLS) * (tile_w() + TGAP);
            int y = GRID_Y + (i / COLS) * (tile_h() + TGAP);
            ui::tile(x, y, tile_w(), tile_h(), tile_label[i], tile_icon[i], tile_color[i], _items[i]->enabled(), i == _selected);
        }
        drawButtonLegends("", "", _items[_selected]->enabled() ? "Öffnen" : "");
        refreshDisplay();
    }
    // Touch: highlight on touch-down, open on release (also if the finger slid a bit)
    void onTouchPress() override {
        _pressed = itemAt(touchX, touchY);
        if (touchY < ui::HEADER_H && state == Alarm) {
            push_scene(&statusScene);
            return;
        }
        if (_pressed != -1) select(_pressed);
    }
    void onTouchClick() override { open(_pressed); }
    void onTouchFlick() override { open(_pressed); }
    void onLeftFlick() override { open(_pressed); }
    void onTouchHold() override {}
    void onDialButtonPress() override { open(_selected); }
    void onGreenButtonPress() override { open(_selected); }
    void onStateChange(state_t old_state) override {
        if (state != Disconnected) {
            enableIcons();
            if (old_state == Disconnected) {
#    ifdef AUTO_JOG_SCENE
                if (state == Idle) {
                    push_scene(&jogScene);
                    return;
                }
#    endif
#    ifdef AUTO_HOMING_SCENE
                if (state == Alarm && lastAlarm == 14) {
                    push_scene(&homingScene, (void*)"auto");
                    return;
                }
#    endif
            }
        } else {
            disableIcons();
        }
        reDisplay();
    }
} menuScene;
#else
class MenuScene : public PieMenu {
public:
    MenuScene() : PieMenu("Main", buttonRadius, menu_help_text) {}
    void disableIcons() {
        statusButton.disable();
        homingButton.disable();
        jogButton.disable();
        probeButton.disable();
        toolchangeButton.disable();
        filesButton.disable();
        controlButton.disable();
        setupButton.enable();
    }
    void enableIcons() {
        statusButton.enable();
        homingButton.enable();
        jogButton.enable();
        probeButton.enable();
        toolchangeButton.enable();
        filesButton.enable();
        controlButton.enable();
        setupButton.enable();
    }
    void onEntry(void* arg) {
        PieMenu::onEntry(arg);
        if (state == Disconnected) {
            disableIcons();
        } else {
            enableIcons();
        }
    }
    void onTouchClick() override {
        if (touchIsCenter() && state == Alarm) {
            push_scene(&statusScene);
            return;
        }
        PieMenu::onTouchClick();
    }
    void onStateChange(state_t old_state) override {
        if (state != Disconnected) {
            enableIcons();
            if (old_state == Disconnected) {
#ifdef AUTO_JOG_SCENE
                if (state == Idle) {
                    push_scene(&jogScene);
                    return;
                }
#endif
#ifdef AUTO_HOMING_SCENE
                if (state == Alarm && lastAlarm == 14) {  // Unknown or Unhomed
                    push_scene(&homingScene, (void*)"auto");
                    return;
                }
#endif
            }
        }
        reDisplay();
    }
} menuScene;
#endif

Scene* initMenus() {
    menuScene.addItem(&statusButton);
    menuScene.addItem(&homingButton);
    menuScene.addItem(&jogButton);
    menuScene.addItem(&probeButton);
    menuScene.addItem(&toolchangeButton);
    menuScene.addItem(&filesButton);
    menuScene.addItem(&controlButton);
    menuScene.addItem(&setupButton);

    return &menuScene;
}
