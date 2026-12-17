# SPDX-License-Identifier: MIT
"""Native entry hooks for the verified US revision."""

from native_hook_codegen import wrap_bodies


# DarkAnmPlayer::setKartColorData receives the normal profile in r5 and
# separate ghost, shadow and course-specific profiles in the other arguments.
# The three driver palettes share a -20 RGB bias but have different alpha.
# Match both the small-data address and the complete signed RGBA value before
# adjusting the normal endpoint. Kart bodies and wheels have their own tables.
DRIVER_LIGHT = """
    {
        extern int gcnllr_title_mod_enabled(const char *);
        const u32 palette = cpu->gpr[5];
        const u32 offset = cpu->gpr[13] - palette;
        const u32 alpha = offset == 0x5a5cu ? 80u : offset == 0x5a24u ? 100u :
                          offset == 0x59ecu ? 60u : 0u;
        if (alpha && palette >= 0x80000000u && palette <= 0x817ffff8u &&
            cpu->gpr[4] != 1 && cpu->gpr[4] != 2 &&
            !gcnllr_title_mod_enabled("title.original-driver-shading") &&
            dr_native_load32(cpu, palette, cpu->work) == 0xffecffecu &&
            dr_native_load32(cpu, palette + 4, cpu->work) == (0xffec0000u | alpha)) {
            dr_native_store32(cpu, palette, 0, cpu->work);
            dr_native_store16(cpu, palette + 4, 0, cpu->work);
        }
    }"""


def after_dol(directory, profile, options):
    bindings = profile["function_native"]
    hooks = {bindings["set_kart_color_data"]: (DRIVER_LIGHT, "")}
    for name in ("clip_init", "clip_update"):
        hooks[bindings[name]] = ("""
    extern u32 gm4_clip_aspect(DrNativeCpu *, u32);
    const u32 gm4_aspect = cpu->gpr[3] + 0x168;
    const u32 gm4_original = gm4_clip_aspect(cpu, gm4_aspect);""",
                                 "if (gm4_original) dr_native_store32(cpu, gm4_aspect, gm4_original, cpu->work);")
    for name in ("perspective", "frustum", "race_view", "picture_texcoords",
                 "opening_input", "title_input", "network_setup", "lan_defaults"):
        hooks[bindings[name]] = (f"""
    extern void gm4_{name}(DrNativeCpu *);
    gm4_{name}(cpu);""", "")
    for name in ("pane_draw", "picture_draw", "picture_self", "picture_ex_self",
                 "kart_preview", "team_preview", "movie_frame"):
        hooks[bindings[name]] = (f"""
    extern u32 gm4_{name}(DrNativeCpu *);
    extern void dr_native_ui_view_end(DrNativeCpu *, u32);
    const u32 gm4_view = gm4_{name}(cpu);""",
                                  "dr_native_ui_view_end(cpu, gm4_view);")
    wrap_bodies(directory, hooks)
