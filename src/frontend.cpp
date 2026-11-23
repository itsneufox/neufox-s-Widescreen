#include "features.hpp"
#include "mem.hpp"
#include "scope.hpp"
#include "screen.hpp"

#include <algorithm>
#include <cmath>
#include <cstring>
#include <utility>

extern "C" void ws_menu_mouse_x();
extern "C" void ws_map_scroll();

// The menus are drawn as one 4:3 picture in the middle of the screen. Their
// hit-testing compares the mouse with the untransformed layout, so the mouse
// is moved into that space as it arrives from the window procedure; the
// cursor is drawn inside the scope and lands back under the real pointer.
namespace
{
    // The map frame (x = 60..580) is widened by the inverse of the menu's
    // 4:3 narrowing wherever the game reads it, so the map fills the width.
    constexpr float kMapLeft = 60.0f, kMapRight = 580.0f, kCanvasCentre = 320.0f, kCanvasWidth = 640.0f;
    float g_mapLeft = kMapLeft, g_mapRight = kMapRight;
    float g_mapLeftScale = kMapLeft / kCanvasWidth, g_mapRightScale = kMapRight / kCanvasWidth;
    // How far the map cursor may go (x = 64..576), widened the same way.
    constexpr float kCursorLeft = 64.0f, kCursorRight = 576.0f;
    float g_cursorLeft = kCursorLeft, g_cursorRight = kCursorRight;
    // Left and right scroll limits. The game moves the map so its left edge is
    // not inside the frame, then so its right edge is not, both from where the
    // map was. Zoomed out, the map is narrower than the wide frame: both fire,
    // and the map flips to the other side of the centre every frame (the
    // shaking). Then the limits are chosen so either one puts it in the middle.
    float g_scrollLeft = kMapLeft, g_scrollRight = kMapRight;

    void UpdateMapFrame(float kx)
    {
        g_mapLeft = kCanvasCentre - (kCanvasCentre - kMapLeft) / kx;
        g_mapRight = kCanvasCentre + (kMapRight - kCanvasCentre) / kx;
        g_mapLeftScale = g_mapLeft / kCanvasWidth;
        g_mapRightScale = g_mapRight / kCanvasWidth;
        g_cursorLeft = kCanvasCentre - (kCanvasCentre - kCursorLeft) / kx;
        g_cursorRight = kCanvasCentre + (kCursorRight - kCanvasCentre) / kx;
    }

    // CMenuManager::StretchX(60 / 580) in the map's mouse hit test.
    float __thiscall MapMouseLeft(void*, float) { return g_mapLeft * screen::Width() / kCanvasWidth; }
    float __thiscall MapMouseRight(void*, float) { return g_mapRight * screen::Width() / kCanvasWidth; }

    scope::Xform Menu()
    {
        scope::Xform xf;
        if (config::widescreen && config::menuLayout != config::MenuLayout::Stretch)
            xf.kx = std::min(1.0f, screen::HudSquash());
        UpdateMapFrame(config::wideMap ? xf.kx : 1.0f);
        xf.ax = 0.5f * screen::Width();
        xf.flags = scope::kKeepFullWidth;
        xf.fit = config::menuBackground;
        return xf;
    }

    // The map page: one picture made of many tiles (no edge anchors), framed
    // by black masks that must keep reaching the screen edges.
    scope::Xform Map()
    {
        scope::Xform xf = Menu();
        // Zoomed in, one tile can cover the whole screen: it is part of the
        // map, not background artwork, so it is narrowed like the others.
        xf.flags = scope::kPinScreenEdges;
        xf.fit = scope::Fit::Stretch;
        return xf;
    }

    // Loading screens are 640x448 layouts too; their artwork keeps its own
    // aspect ratio, with black bars when pillarboxed.
    scope::Xform Loading()
    {
        scope::Xform xf = Menu();
        xf.flags |= scope::kFillSides;
        xf.fit = config::loadingScreens;
        return xf;
    }

    // The menus themselves: the interactive middle as one 4:3 block (the mouse
    // is remapped to match), titles, header pictures and footers at the edges.
    scope::Xform Menus()
    {
        scope::Xform xf = Menu();
        if (config::menuLayout == config::MenuLayout::Edges)
        {
            const screen::Span region = screen::Region(config::menuMaxAspect);
            xf.flags |= scope::kEdgeAnchors;
            xf.edgeLeft = region.left;
            xf.edgeRight = region.right;
        }
        return xf;
    }

    scope::Hook g_drawFrontEnd = { "CMenuManager::DrawFrontEnd", 0x57C290, 6, { 0x56, 0x8B, 0xF1, 0x8A, 0x46, 0x32 }, &Menus };
    scope::Hook g_printMap = { "CMenuManager::PrintMap", 0x575130, 5, { 0x83, 0xEC, 0x54, 0x53, 0x55 }, &Map };
    scope::Hook g_loading[] = {
        // sub esp, 18h; call rel32 (relocated into the trampoline)
        { "CLoadingScreen::RenderSplash", 0x58FF60, 8, { 0x83, 0xEC, 0x18, 0xE8, 0xE8, 0x73, 0x19, 0x00 }, &Loading, &scope::FillSides, nullptr, nullptr, 3 },
        { "CLoadingScreen::RenderLoadingBar", 0x590370, 5, { 0x83, 0xEC, 0x10, 0x56, 0x57 }, &Menu },
    };
}

// Called by ws_map_scroll just before the scroll limits, with the menu
// manager: m_fMapZoom (half the map's width) at +0x64.
extern "C" void __cdecl UpdateMapScroll(const uint8_t* menu)
{
    const float halfWidth = *reinterpret_cast<const float*>(menu + 0x64);
    if (2.0f * halfWidth >= g_mapRight - g_mapLeft)
    {
        g_scrollLeft = g_mapLeft;
        g_scrollRight = g_mapRight;
    }
    else
    {
        g_scrollLeft = kCanvasCentre - halfWidth;
        g_scrollRight = kCanvasCentre + halfWidth;
    }
}

extern "C" int __cdecl RemapMenuMouseX(int x)
{
    const scope::Xform xf = Menu();
    if (xf.kx >= 1.0f)
        return x;
    // The real screen, 0..width, in the menu's own (wider) space: the cursor
    // can reach the wide map's sides and is drawn back under the pointer.
    const float v = xf.ax + (static_cast<float>(x) - xf.ax) / xf.kx;
    const float lo = xf.ax - xf.ax / xf.kx, hi = xf.ax + (screen::Width() - xf.ax) / xf.kx;
    return static_cast<int>(std::lround(std::clamp(v, lo, hi)));
}

namespace
{
    void InstallWideMap()
    {
        struct Site { uintptr_t at; uint8_t op0, op1; uint32_t operand; const float* to; };
        const Site sites[] = {
            // CMenuManager::PrintMap: the frame (640-wide screens, then the scale for others)
            { 0x57532E, 0xD9, 0x05, 0x858B34, &g_mapLeft },  { 0x575353, 0xD9, 0x05, 0x865260, &g_mapRight },
            { 0x57533C, 0xD8, 0x0D, 0x8652B8, &g_mapLeftScale }, { 0x575361, 0xD8, 0x0D, 0x86536C, &g_mapRightScale },
            // Which tiles are streamed in
            { 0x573D64, 0xD9, 0x05, 0x858B34, &g_mapLeft },  { 0x573DCD, 0xD8, 0x05, 0x865260, &g_mapRight },
            // Scroll limits (x only; y stays)
            { 0x5787A5, 0xD8, 0x15, 0x858B34, &g_scrollLeft },  { 0x5787B2, 0xD8, 0x25, 0x858B34, &g_scrollLeft },
            { 0x5787C6, 0xD8, 0x1D, 0x865260, &g_scrollRight }, { 0x5787D3, 0xD9, 0x05, 0x865260, &g_scrollRight },
            // Keyboard/pad cursor reaching the left and right of the frame
            { 0x5782D0, 0xD8, 0x1D, 0x858B34, &g_mapLeft },  { 0x578374, 0xD8, 0x1D, 0x858B34, &g_mapLeft },
            { 0x5783F8, 0xD8, 0x1D, 0x858B34, &g_mapLeft },  { 0x577E1D, 0xD8, 0x1D, 0x865260, &g_mapRight },
            { 0x577EC1, 0xD8, 0x1D, 0x865260, &g_mapRight }, { 0x577F45, 0xD8, 0x1D, 0x865260, &g_mapRight },
            // CRadar::DrawBlips: the gold ruler lines show while the mouse is inside
            // StretchX(60) .. width - StretchX(60) (the right edge mirrors the left)
            { 0x588095, 0xD8, 0x0D, 0x858B34, &g_mapLeft },
            // How far the map cursor follows the mouse / zoom keeps it (x only; y stays)
            { 0x577714, 0xD8, 0x1D, 0x8653E0, &g_cursorRight }, { 0x577780, 0xD8, 0x1D, 0x8653E0, &g_cursorRight },
            { 0x578074, 0xD8, 0x1D, 0x8653E0, &g_cursorRight }, { 0x578289, 0xD8, 0x1D, 0x8653E0, &g_cursorRight },
            { 0x577794, 0xD8, 0x1D, 0x859A44, &g_cursorLeft },  { 0x577800, 0xD8, 0x1D, 0x859A44, &g_cursorLeft },
            { 0x577FC4, 0xD8, 0x1D, 0x859A44, &g_cursorLeft },  { 0x57841C, 0xD8, 0x1D, 0x859A44, &g_cursorLeft },
        };
        for (const Site& s : sites)
        {
            const uint8_t op[] = { s.op0, s.op1 };
            mem::RepointOperand(s.at, op, sizeof(op), s.operand, s.to);
        }

        // The start of the scroll limits: the limits for this zoom are set first.
        static const uint8_t scrollStart[] = { 0xD9, 0x46, 0x6C, 0xD8, 0x66, 0x64 };  // fld [esi+6Ch]; fsub [esi+64h]
        if (mem::Matches(0x578785, scrollStart, sizeof(scrollStart)))
            mem::WriteCall(0x578785, reinterpret_cast<const void*>(&ws_map_scroll), sizeof(scrollStart));
        else
            Log("skip: map scroll limits at 00578785 are already patched; the zoomed-out map may shake");

        // Mouse inside the map: call CMenuManager::StretchX (0x5733E0) with 60 / 580.
        // The cursor turns into the map's crosshair while dragging inside
        // StretchX(60) .. width - StretchX(60): both calls get the left edge.
        for (auto [at, fn] : { std::pair<uintptr_t, const void*>{ 0x577CB7, reinterpret_cast<const void*>(&MapMouseLeft) },
                               std::pair<uintptr_t, const void*>{ 0x577CD0, reinterpret_cast<const void*>(&MapMouseRight) },
                               std::pair<uintptr_t, const void*>{ 0x57BFB0, reinterpret_cast<const void*>(&MapMouseLeft) },
                               std::pair<uintptr_t, const void*>{ 0x57BFCF, reinterpret_cast<const void*>(&MapMouseLeft) } })
        {
            const int32_t rel = static_cast<int32_t>(0x5733E0 - (at + 5));
            uint8_t call[5] = { 0xE8 };
            std::memcpy(call + 1, &rel, 4);
            if (mem::Matches(at, call, sizeof(call)))
                mem::WriteCall(at, fn, sizeof(call));
            else
                Log("skip: map mouse bounds at %08X are already patched", static_cast<unsigned>(at));
        }
    }
}

namespace
{
    // The menu mouse cursor (and its shadow) is drawn by CMenuManager::DrawBackground
    // with CSprite2d::Draw. In the top quarter the menu layout would take it for
    // title decoration and push it to the screen edge, away from the pointer:
    // the cursor keeps the menu's transform without the edge anchoring.
    using SpriteDrawFn = void(__thiscall*)(void* sprite, const void* rect, const void* rgba);
    SpriteDrawFn g_spriteDraw;

    void __thiscall CursorDraw(void* sprite, const void* rect, const void* rgba)
    {
        scope::Frame* f = scope::Top();
        if (!f || !(f->xf.flags & scope::kEdgeAnchors))
            return g_spriteDraw(sprite, rect, rgba);
        scope::Xform xf = f->xf;
        xf.flags &= ~scope::kEdgeAnchors;
        scope::Push(xf);
        g_spriteDraw(sprite, rect, rgba);
        scope::Pop();
    }

    // CMenuManager::DrawStandardMenus places the marker beside the selected row
    // with StretchX for its height too (y - StretchX(5) .. y + StretchX(47)), so
    // it grows taller with wider screens while the scope only narrows it. Those
    // offsets get the same narrowing, which gives them their 4:3 length.
    void __thiscall MenuMarkerDraw(void* sprite, const void* rect, const void* rgba)
    {
        scope::Frame* f = scope::Top();
        if (!f || f->xf.Identity())
            return g_spriteDraw(sprite, rect, rgba);
        game::Rect r = *static_cast<const game::Rect*>(rect);
        const float row = r.top + 5.0f * screen::Width() / kCanvasWidth;
        r.top = row + (r.top - row) * f->xf.kx;
        r.bottom = row + (r.bottom - row) * f->xf.kx;
        g_spriteDraw(sprite, &r, rgba);
    }

    void InstallCursorFix()
    {
        g_spriteDraw = reinterpret_cast<SpriteDrawFn>(mem::Address(0x728350));  // CSprite2d::Draw(const CRect&, const CRGBA&)
        {
            constexpr uintptr_t at = 0x57A5EC;
            const int32_t rel = static_cast<int32_t>(0x728350 - (at + 5));
            uint8_t call[5] = { 0xE8 };
            std::memcpy(call + 1, &rel, 4);
            if (mem::Matches(at, call, sizeof(call)))
                mem::WriteCall(at, reinterpret_cast<const void*>(&MenuMarkerDraw), sizeof(call));
            else
                Log("skip: menu marker draw at %08X is already patched", static_cast<unsigned>(at));
        }
        for (uintptr_t at : { 0x57C0BCu, 0x57C128u, 0x57C1B2u, 0x57C21Eu })
        {
            const int32_t rel = static_cast<int32_t>(0x728350 - (at + 5));
            uint8_t call[5] = { 0xE8 };
            std::memcpy(call + 1, &rel, 4);
            if (mem::Matches(at, call, sizeof(call)))
                mem::WriteCall(at, reinterpret_cast<const void*>(&CursorDraw), sizeof(call));
            else
                Log("skip: menu cursor draw at %08X is already patched", static_cast<unsigned>(at));
        }
    }
}

void InstallFrontendFixes()
{
    for (scope::Hook& h : g_loading)
        scope::Install(h);
    InstallVideoFix();

    if (!scope::Install(g_drawFrontEnd))
        return;
    scope::Install(g_printMap);
    InstallCursorFix();
    if (config::wideMap)
        InstallWideMap();
    if (config::settingsMenu)
        InstallMenuSettings();

    static const uint8_t storeMouseX[] = { 0x89, 0x0D, 0x28, 0x68, 0xBA, 0x00 };  // mov [m_nMousePosWinX], ecx
    if (mem::Matches(0x748323, storeMouseX, sizeof(storeMouseX)))
        mem::WriteCall(0x748323, reinterpret_cast<void*>(&ws_menu_mouse_x), sizeof(storeMouseX));
    else
        Log("skip: menu mouse input at 00748323 is already patched; menu clicks may be offset");

    // CMenuManager::UserInput clamps the mouse to 0..width again; the range
    // above already is the screen, so both X clamps become jumps.
    static const uint8_t clampLow[] = { 0x7D, 0x0A }, clampHigh[] = { 0x7E, 0x06 };  // jge / jle
    static const uint8_t jmpLow[] = { 0xEB, 0x0A }, jmpHigh[] = { 0xEB, 0x06 };
    if (mem::Matches(0x580004, clampLow, 2) && mem::Matches(0x58001B, clampHigh, 2))
    {
        mem::Write(0x580004, jmpLow, 2);
        mem::Write(0x58001B, jmpHigh, 2);
    }
    else
        Log("skip: menu mouse clamp at 00580004 is already patched");
}
