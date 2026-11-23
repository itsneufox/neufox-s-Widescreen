#include "features.hpp"
#include "game.hpp"
#include "mem.hpp"
#include "scope.hpp"
#include "screen.hpp"

#include <windows.h>

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>

// FPS COUNTER, drawn like the game's own HUD text (the clock and money): its
// fonts, its colours and a black edge, in 4:3 proportions at a screen corner.
//
// It is printed just before the game's last CFont::DrawFonts of the frame, in
// Idle (in game) and in FrontendIdle (the main menu before a game is loaded),
// so it is on top of the HUD and the menus and drawn in the same frame.
namespace
{
    using DrawFontsFn = void(__cdecl*)();
    DrawFontsFn g_drawFonts[2];

    // Frames counted over half a second.
    LARGE_INTEGER g_freq, g_since, g_last;
    int g_frames = 0;
    int g_fps = 0;

    double Seconds(const LARGE_INTEGER& from, const LARGE_INTEGER& to)
    {
        return static_cast<double>(to.QuadPart - from.QuadPart) / static_cast<double>(g_freq.QuadPart);
    }

    void CountFrame()
    {
        LARGE_INTEGER now;
        QueryPerformanceCounter(&now);
        // A pause in this loop (a loading screen, which has its own, alt-tab,
        // a minimised window) is not frame time: start counting again after it.
        const bool paused = !g_last.QuadPart || Seconds(g_last, now) > 0.25;
        g_last = now;
        if (paused)
        {
            g_since = now;
            g_frames = 0;
            return;
        }
        ++g_frames;
        const double seconds = Seconds(g_since, now);
        if (seconds >= 0.5)
        {
            g_fps = static_cast<int>(std::lround(g_frames / seconds));
            g_frames = 0;
            g_since = now;
        }
    }

    uint32_t Rgba(uint8_t r, uint8_t g, uint8_t b) { return r | g << 8 | b << 16 | 0xFFu << 24; }

    // CHudColours: the clock, money, ammo, the wanted level's yellow and health.
    uint32_t Colour()
    {
        using config::FpsColour;
        const uint32_t white = Rgba(225, 225, 225), green = Rgba(54, 104, 44), blue = Rgba(172, 203, 241),
                       yellow = Rgba(226, 192, 99), red = Rgba(180, 25, 29);
        switch (config::fpsColour)
        {
        case FpsColour::White: return white;
        case FpsColour::Green: return green;
        case FpsColour::Blue: return blue;
        case FpsColour::Yellow: return yellow;
        case FpsColour::Red: return red;
        case FpsColour::Auto: return g_fps >= 50 ? green : g_fps >= 30 ? yellow : red;
        }
        return white;
    }

    uint8_t FontStyle()
    {
        using config::FpsFont;
        switch (config::fpsFont)
        {
        case FpsFont::Pricedown: return 3;
        case FpsFont::Subtitles: return 1;
        case FpsFont::Menu: return 2;
        case FpsFont::Gothic: return 0;
        }
        return 3;
    }

    // CFont::Details, put back after printing so the game's own text is
    // unaffected.
    constexpr uintptr_t kFontDetails = 0xC71A60;
    constexpr size_t kFontDetailsSize = 0x40;

    void Print()
    {
        if (!config::fps || g_fps <= 0)
            return;
        const float w = screen::Width(), h = screen::Height();
        if (w <= 0.0f || h <= 0.0f)
            return;

        char text[32];
        switch (config::fpsFormat)
        {
        case config::FpsFormat::Suffix: std::snprintf(text, sizeof(text), "%d FPS", g_fps); break;
        case config::FpsFormat::Prefix: std::snprintf(text, sizeof(text), "FPS %d", g_fps); break;
        case config::FpsFormat::Number: std::snprintf(text, sizeof(text), "%d", g_fps); break;
        }

        uint8_t saved[kFontDetailsSize];
        std::memcpy(saved, reinterpret_cast<const void*>(kFontDetails), sizeof(saved));

        // Canvas units, kept 4:3 when the fix is on (the game's HUD text is
        // stretched with the screen otherwise, and so is this).
        const float unitY = h / 448.0f;
        const float unitX = (config::widescreen ? screen::HudSquash() : 1.0f) * w / 640.0f;
        const float size = config::fpsSize;
        const float scaleX = 0.4f * size * unitX, scaleY = 0.8f * size * unitY;

        using config::FpsCorner;
        const bool right = config::fpsCorner == FpsCorner::TopRight || config::fpsCorner == FpsCorner::BottomRight;
        const bool bottom = config::fpsCorner == FpsCorner::BottomLeft || config::fpsCorner == FpsCorner::BottomRight;
        const screen::Span region = screen::Region(config::widescreen ? config::hudMaxAspect : 0.0f);
        const float margin = 8.0f * unitY;
        const float lineHeight = 18.0f * scaleY;  // CFont glyphs are 32 px tall at scale 1, with some of it spacing
        const float x = (right ? region.right - margin : region.left + margin) + screen::Px1080(config::fpsOffsetX);
        const float y = (bottom ? h - margin - lineHeight : margin) + screen::Px1080(config::fpsOffsetY);

        const auto call = [](uintptr_t at, auto... args) {
            reinterpret_cast<void(__cdecl*)(decltype(args)...)>(at)(args...);
        };
        call(0x719490, FontStyle());                          // CFont::SetFontStyle
        call(0x719380, scaleX, scaleY);                       // CFont::SetScale
        call(0x7195B0, true);                                 // CFont::SetProportional
        call(0x7195C0, false, false);                         // CFont::SetBackground
        call(0x719610, static_cast<int8_t>(right ? 2 : 1));   // CFont::SetOrientation (right / left)
        call(0x719430, Colour());                             // CFont::SetColor
        call(0x719510, Rgba(0, 0, 0));                        // CFont::SetDropColor
        call(0x719590, static_cast<int8_t>(std::max(1, static_cast<int>(std::lround(size)))));  // CFont::SetEdge

        // A scope with no transform: the text stays where it is, and gets the
        // round TEXT OUTLINE like the rest of the HUD.
        scope::Push(scope::Xform{});
        call(0x71A700, x, y, static_cast<const char*>(text));  // CFont::PrintString
        scope::Pop();

        std::memcpy(reinterpret_cast<void*>(kFontDetails), saved, sizeof(saved));
    }

    template <int i>
    void __cdecl DrawFonts()
    {
        CountFrame();
        Print();
        g_drawFonts[i]();
    }

    // Repoints `call CFont::DrawFonts` at `at`; another mod's redirection of
    // it is chained.
    DrawFontsFn Redirect(uintptr_t at, const void* to)
    {
        constexpr uintptr_t kDrawFonts = 0x71A210;
        const uintptr_t site = mem::Address(at);
        if (*reinterpret_cast<const uint8_t*>(site) != 0xE8)
        {
            Log("fps: CFont::DrawFonts call at %08X is not a call any more; no FPS counter there", static_cast<unsigned>(at));
            return nullptr;
        }
        const uintptr_t current = site + 5 + *reinterpret_cast<const int32_t*>(site + 1);
        if (current != mem::Address(kDrawFonts))
            Log("fps: CFont::DrawFonts call at %08X was redirected by another mod; chaining", static_cast<unsigned>(at));
        if (!mem::WriteCall(at, to, 5))
            return nullptr;
        return reinterpret_cast<DrawFontsFn>(current);
    }
}

void InstallFpsCounter()
{
    QueryPerformanceFrequency(&g_freq);
    // A frame takes one path or the other, so frames are never counted twice.
    g_drawFonts[0] = Redirect(0x53EBB1, reinterpret_cast<const void*>(&DrawFonts<0>));  // Idle
    g_drawFonts[1] = Redirect(0x53E84B, reinterpret_cast<const void*>(&DrawFonts<1>));  // FrontendIdle
}
