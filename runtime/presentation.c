// SPDX-License-Identifier: MIT
#include "backend/native_function_abi.h"
#include "gcnllr/native_ui_view.h"
#include <stdlib.h>

extern int gcnllr_link_autostart(int consume);

void gm4_opening_input(DrNativeCpu *cpu) {
    // MovieApp accepts Start once it has finished loading the next scene.
    if (gcnllr_link_autostart(0) &&
        dr_native_load32(cpu, cpu->gpr[3] + 0x14, cpu->work) == 2)
        dr_native_store32(cpu, 0x803b442c, 0x1000, cpu->work);
}

// Use the same controls as Start, LAN Mode, Yes. Only press A in the
// specific LAN confirmation dialog. Card and other prompts stay interactive.
void gm4_title_input(DrNativeCpu *cpu) {
    if (!gcnllr_link_autostart(0)) return;
    const u32 scene = cpu->gpr[3];
    const u32 state = dr_native_load32(cpu, scene + 0x15c, cpu->work);
    const u32 trigger = 0x803b442c;
    if (state == 1) {
        dr_native_store32(cpu, trigger, 0x1000, cpu->work);
    } else if (state == 4) {
        const u32 menu = dr_native_load16(cpu, scene + 0x168, cpu->work);
        if (!(menu & 0xff)) {
            if (dr_native_load32(cpu, scene + 0x16c, cpu->work) != 1) return;
            dr_native_store16(cpu, scene + 0x168, 0x0300, cpu->work);
            dr_native_store32(cpu, 0x803b4440, 0, cpu->work);
            dr_native_store32(cpu, trigger, 0x100, cpu->work);
        } else if (menu == 0x0301) {
            const u32 dialog = dr_native_load32(cpu, scene + 0x154, cpu->work);
            if (dr_native_load32(cpu, dialog + 0x10, cpu->work) != 0x24 ||
                dr_native_load32(cpu, dialog + 0x1c, cpu->work) != 1 ||
                dr_native_load32(cpu, dialog + 0x14, cpu->work) != 2) return;
            const u32 pad = dr_native_load32(cpu, 0x803527f8, cpu->work);
            if (pad < 0x80000000 || pad >= 0x817fffc0) return;
            dr_native_store32(cpu, dialog + 0x18, 0, cpu->work);
            dr_native_store32(cpu, pad + 0x1c, 0x100, cpu->work);
        }
    } else if (state == 5 && dr_native_load32(cpu, scene + 0x164, cpu->work) == 8) {
        gcnllr_link_autostart(1);
    }
}

// Seed LANPlayInfo when the retail Select Mode screen reads the defaults.
// The game still builds the menu, negotiates the match and handles entry.
void gm4_lan_defaults(DrNativeCpu *cpu) {
    if (cpu->gpr[3] != 0x803c6c40u || !getenv("GCNLLR_LOCAL_PAIR")) return;
    const char *layout = getenv("GCNLLR_LAN_LAYOUT");
    if (!layout || (layout[0]!='0' && layout[0]!='1') ||
        (layout[1]!='1' && layout[1]!='2' && layout[1]!='4')) return;
    const u32 division = layout[1]=='4' ? 2 : layout[1]=='2' ? 1 : 0;
    dr_native_store8(cpu, cpu->gpr[3]+6, layout[0]-'0', cpu->work);
    dr_native_store8(cpu, cpu->gpr[3]+7, division, cpu->work);
}

// The local link has no DHCP server. Choose the game's AutoIP path
// directly. It still probes, assigns each address and discovers its peer.
void gm4_network_setup(DrNativeCpu *cpu) {
    const u32 state = cpu->gpr[3] + 0x96c;
    if (dr_native_load32(cpu, state, cpu->work) == 2 &&
        getenv("GCNLLR_LOCAL_PAIR"))
        dr_native_store32(cpu, state, 4, cpu->work);
}

// GM4E uses the upper-left 608 by 448 pixels of a 640 by 480 EFB.
static float expansion(void) {
    float r = dr_native_ui_view_pixel_aspect(608, 448);
    return r > 1.f ? r : 1.f;
}

static unsigned view_count(DrNativeCpu *cpu) {
    // Race2D::setLayoutData reads the console count through RaceMgr. The
    // singleton is absent during startup and menu-only camera passes.
    if (cpu->gpr[13] != 0x803d1420u) return 1;
    u32 manager = dr_native_load32(cpu, cpu->gpr[13] - 0x5c38, cpu->work);
    if (manager < 0x80000000u || manager > 0x817fffc4u || (manager & 3)) return 1;
    u32 info = dr_native_load32(cpu, manager + 0x38, cpu->work);
    if (info < 0x80000000u || info > 0x817fffdcu || (info & 3)) return 1;
    unsigned n = dr_native_load16(cpu, info + 0x20, cpu->work);
    return n >= 2 && n <= 4 ? n : 1;
}

void gm4_race_view(DrNativeCpu *cpu) {
    unsigned views = view_count(cpu);
    dr_native_ui_view_layout(cpu, views >= 3 ? 2 : 1, views >= 2 ? 2 : 1, views);
}

// Preserve vertical FOV and near/far planes. All player viewports grow
// by the same factor, including half-height and quarter-screen cameras.
void gm4_perspective(DrNativeCpu *cpu) {
    // The selection preview is framed as a unit with its screen slot.
    if (cpu->lr == 0x801677c4u || cpu->lr == 0x80167bacu) return;
    float r = expansion();
    if (r != 1.f)
        cpu->fpr[2].lane[0] = (float)(cpu->fpr[2].lane[0] * r);
}

void gm4_frustum(DrNativeCpu *cpu) {
    float r = expansion();
    if (r == 1.f) return;
    double extra = (cpu->fpr[4].lane[0] - cpu->fpr[3].lane[0]) * (r - 1.f) * .5;
    cpu->fpr[3].lane[0] -= extra;
    cpu->fpr[4].lane[0] += extra;
}

static u32 anchored(DrNativeCpu *cpu, float x) {
    return dr_native_ui_view_begin(cpu, expansion(), x / 320.f - 1.f);
}

u32 gm4_kart_preview(DrNativeCpu *cpu) { return anchored(cpu, 304.f); }
u32 gm4_team_preview(DrNativeCpu *cpu) { return anchored(cpu, 304.f); }

u32 gm4_movie_frame(DrNativeCpu *cpu) {
    dr_native_ui_view_artwork(1.f / expansion());
    return anchored(cpu, 304.f);
}

// One common transform keeps a screen's children, animation and cursor
// together. Child panes inherit the enclosing view on recursive calls.
static _Thread_local int title_art;
static _Thread_local int player_badges;

static float coord(DrNativeCpu *cpu, u32 address) {
    u32 word = dr_native_load32(cpu, address, cpu->work);
    float value;
    memcpy(&value, &word, sizeof(value));
    return value;
}

// The race camera builds J3DUClipper independently of its projection.
// Both setup and update read the aspect at +0x168 and cache it at +0x16c.
// Pass the expanded value through the game's cache comparison as well as
// the plane calculation so a resize refreshes even a stationary camera.
// Restore the base aspect on exit to keep projection and gameplay unscaled.
u32 gm4_clip_aspect(DrNativeCpu *cpu, u32 address) {
    float r = expansion();
    if (r == 1.f) return 0;
    float aspect = coord(cpu, address);
    if (!(aspect > 0.f)) return 0;
    u32 original, wide;
    memcpy(&original, &aspect, sizeof(original));
    aspect *= r;
    memcpy(&wide, &aspect, sizeof(wide));
    dr_native_store32(cpu, address, wide, cpu->work);
    return original;
}

u32 gm4_pane_draw(DrNativeCpu *cpu) {
    if (cpu->lr == 0x80029354u) {
        // The pre-start badge is a group containing a border and a label.
        // Its original X position selects the outer edge for both horizontal
        // splits (both left) and the four-camera grid (alternating sides).
        if (player_badges) {
            u32 pane = cpu->gpr[3];
            u32 tag = dr_native_load32(cpu, pane + 0x14, cpu->work);
            if (tag == 0x4e503131u || tag == 0x4e503132u || tag == 0x4e503231u ||
                tag == 0x4e503331u || tag == 0x4e503431u)
                return anchored(cpu, coord(cpu, pane + 0xd4) < 304.f ? 0.f : 608.f);
        }
        return UINT32_MAX;
    }
    // SceneTitle calls Screen::draw once for the painted logo and racers.
    // Its separate card dialog draws later. Inspect the verified screen
    // frame's saved return address only at its direct pane call sites.
    u32 caller = (cpu->lr == 0x80030fc0u || cpu->lr == 0x80031008u)
               ? dr_native_load32(cpu, cpu->gpr[1] + 0x124, cpu->work) : 0;
    title_art = caller == 0x8012d8c8u;
    player_badges = caller == 0x80177af4u;
    if (title_art) dr_native_ui_view_artwork(1.f / expansion());
    return anchored(cpu, 304.f);
}

static u32 picture_view(DrNativeCpu *cpu) {
    u32 pane = cpu->gpr[3];
    float width = coord(cpu, pane + 0x28) - coord(cpu, pane + 0x20);
    float height = coord(cpu, pane + 0x2c) - coord(cpu, pane + 0x24);
    // P3Mask frames the spectator camera. Keep it with the fourth
    // viewport while the smaller course badge stays right-aligned.
    int spectator = width == 304.f && height == 224.f &&
        dr_native_load32(cpu, pane + 0x10, cpu->work) == 0x00005033u &&
        dr_native_load32(cpu, pane + 0x14, cpu->work) == 0x4d61736bu;
    // The largest rotating gear in Options is a 602-square sprite.
    // Only landscape backdrops should fill the expanded canvas.
    if (spectator || (!title_art && width >= 600.f && height >= 440.f && width > height))
        return dr_native_ui_view_begin(cpu, 1.f, 0.f);
    return UINT32_MAX;
}

u32 gm4_picture_self(DrNativeCpu *cpu) { return picture_view(cpu); }
u32 gm4_picture_ex_self(DrNativeCpu *cpu) { return picture_view(cpu); }

void gm4_picture_texcoords(DrNativeCpu *cpu) {
    // J2DPictureEx::drawSelf passes four signed UV pairs. Repeat the
    // scrolling B_mozi tiles at their original scale. The clocks in Records
    // use five horizontal repeats where the stars use four.
    // Only change the draw arguments, leaving the animated pane intact.
    u32 span = cpu->gpr[6];
    if (cpu->lr != 0x800455d8u || cpu->gpr[4] || cpu->gpr[8] ||
        (span != 0x400 && span != 0x500) || cpu->gpr[10] != span) return;
    u32 pane = cpu->gpr[3];
    if (dr_native_load32(cpu, pane + 0x10, cpu->work) != 0x0000425fu ||
        dr_native_load32(cpu, pane + 0x14, cpu->work) != 0x6d6f7a69u) return;
    float r = expansion();
    float padding = (r - 1.f) * .5f * span;
    if (r <= 1.f || span + padding > 32767.f) return;
    int extra = (int)(padding + .5f);
    cpu->gpr[4] = cpu->gpr[8] = (u32)-extra;
    cpu->gpr[6] = cpu->gpr[10] = span + (u32)extra;
}

u32 gm4_picture_draw(DrNativeCpu *cpu) {
    float x = (float)cpu->fpr[1].lane[0];
    float width = (float)cpu->fpr[3].lane[0];
    float height = (float)cpu->fpr[4].lane[0];
    if (width >= 600.f && height >= 440.f)
        return dr_native_ui_view_begin(cpu, 1.f, 0.f);
    // Race2D submits independent sprites outside the pane hierarchy.
    // Use the player's own edges and keep the middle of each view fixed.
    if (cpu->lr >= 0x8014573cu && cpu->lr < 0x8014951cu) {
        float span = view_count(cpu) >= 3 ? 304.f : 608.f;
        float center = x + .5f * width;
        // Player flags have already been projected by their camera.
        // Preserve their projected positions, scaling just the flag.
        if (cpu->lr < 0x80145bc8u) return anchored(cpu, center);
        // Race2D draws the clock as ten sprites. At the finish they share
        // the slide at sp+12 (0 to -217, then off to the right). Move
        // their anchor together so the digits never split across the screen.
        if (cpu->lr == 0x80146b44u) {
            float slide = coord(cpu, cpu->gpr[1] + 12);
            float phase = slide >= 0.f ? 0.f : slide <= -217.f ? 1.f : slide / -217.f;
            return anchored(cpu, 608.f - 304.f * phase);
        }
        // The lap table slides in separately from beyond the right edge.
        if (cpu->lr == 0x80146b90u || cpu->lr == 0x80146c08u)
            return anchored(cpu, 608.f);
        // Bob-omb Blast draws the stars in three passes, Shine Thief
        // draws the timers in two. Use the whole viewport to select
        // the edge so the inner star stays with the rest of its row.
        if (cpu->lr == 0x80147bf8u || cpu->lr == 0x80147d0cu ||
            cpu->lr == 0x80147e20u || cpu->lr == 0x801481f0u ||
            cpu->lr == 0x801482ccu)
            return anchored(cpu, span == 304.f && center < 304.f ? 0.f : 608.f);
        // drawCourse starts with the GP standings. Both portraits and
        // the position markers enter from the left, opposite the map.
        if (cpu->lr >= 0x801483b4u && cpu->lr < 0x80148d2cu)
            return anchored(cpu, 0.f);
        // The horizontal split shares a map on its right edge. Only the
        // four-camera grid puts it on the central vertical divider.
        if (cpu->lr >= 0x80148d2cu)
            return anchored(cpu, view_count(cpu) <= 2 ? 608.f : 304.f);
        float left = span == 304.f && center >= 304.f ? 304.f : 0.f;
        float local = (center - left) / span;
        return anchored(cpu, left + span * (local < .4f ? 0.f : local > .6f ? 1.f : .5f));
    }
    return anchored(cpu, 304.f);
}
