#pragma once
#include <cstdint>

// Settings from neufoxWidescreen.ini. Values marked "live" are re-read while
// the game runs (see Poll); the others only matter when hooks are installed.
namespace config
{
    // How full-screen artwork and videos are shown, based on their own
    // aspect ratio.
    enum class Fit : uint8_t { Stretch, Crop, Pillarbox };

    enum class MenuLayout : uint8_t { Edges, Centered, Stretch };

    enum class Borders : uint8_t { Vanilla, Off, Pillarbox };

    enum class Textdraws : uint8_t { Off, Scale, Box };

    // FPS counter
    enum class FpsCorner : uint8_t { TopLeft, TopRight, BottomLeft, BottomRight };
    enum class FpsFont : uint8_t { Pricedown, Subtitles, Menu, Gothic };
    enum class FpsColour : uint8_t { White, Green, Blue, Yellow, Red, Auto };
    enum class FpsFormat : uint8_t { Suffix, Prefix, Number };  // "60 FPS", "FPS 60", "60"

    // Independently adjustable HUD parts.
    enum class HudPart : uint8_t
    {
        Radar, PlayerInfo, Wanted, Timers, ZoneNames, MissionTitle,
        HelpText, Subtitles, Messages, RadioName, Crosshair, Count
    };

    struct HudPartSettings
    {
        float scale = 1.0f;
        float width = 1.0f;     // extra horizontal factor
        float offsetX = 0.0f;   // pixels at 1080p, + is right
        float offsetY = 0.0f;   // pixels at 1080p, + is down
    };

    // [General] / [Camera]
    extern bool widescreen;         // live; master switch: off is the original game
    extern float forcedAspect;      // live; 0 = the window's real aspect ratio
    extern Textdraws textdraws;     // live; SA-MP textdraws on screens wider than 16:9
    extern bool textOutline;        // live; round outline on menu and HUD text instead of the shadow / blocky edge
    extern bool horPlus;            // keep the 4:3 vertical FOV, widen horizontally
    extern float fovScale;          // live; gameplay FOV multiplier, cutscenes excluded
    extern bool proportionalSprites;
    extern bool waterFix;           // draw the water blocks at the edges of a wide view

    // [HUD]
    extern bool hud;
    extern float hudScale, hudWidth, hudHeight;  // live
    extern float hudMaxAspect;                    // live; 0 = the whole screen
    extern bool scriptDrawing;      // SCM/CLEO text and sprites (off: CLEO mods position for 640x448)
    extern HudPartSettings hudParts[static_cast<int>(HudPart::Count)];  // live
    extern bool squareWeaponIcon;   // live; the original icon is drawn taller than its texture
    extern bool roundRadar;         // live; the original radar is 15% wider than tall even at 4:3

    inline const HudPartSettings& Part(HudPart p) { return hudParts[static_cast<int>(p)]; }

    // [Menus]
    extern bool frontend;
    extern MenuLayout menuLayout;   // live
    extern bool wideMap;            // the map page fills the screen width
    extern bool settingsMenu;       // add the Widescreen Settings page to the game's menu (off: ini only)
    extern bool liveMenuPreview;    // the game stays visible behind the Widescreen Settings page
    extern float menuMaxAspect;     // live
    extern Fit menuBackground;      // live
    extern Fit loadingScreens;      // live
    extern Fit videos;              // live; Stretch or Pillarbox

    // [Cutscenes]
    extern Borders borders;         // live
    extern float borderSize;        // live; factor on the bar height
    extern float borderSlide;       // live; seconds for the bars to slide in/out, 0 = instant

    // [FPS] (all live; work whether or not the widescreen fix is on)
    extern bool fps;
    extern FpsCorner fpsCorner;
    extern FpsFont fpsFont;
    extern FpsColour fpsColour;     // Auto: green, yellow or red by frame rate
    extern FpsFormat fpsFormat;
    extern float fpsSize;
    extern float fpsOffsetX, fpsOffsetY;  // pixels at 1080p, + is right / down

    // [Startup]
    extern bool skipIntro;          // skip the logo and title videos

    // [Debug]
    extern char logPath[260];

    void Load(const char* iniPath);
    // Saves one setting to the ini (from the in-game menu).
    void Write(const char* section, const char* key, const char* value);
    // Re-reads the ini when it has changed on disk (at most once a second).
    void Poll();
}
