#!/usr/bin/env python3
"""Writes mod/assets/pak/Libs/UI/MoonshineAutopilotHud.gfx: KCD2-styled bottom-right
card for Autopilot hints, active walking indicator, and Tier 1 shortlist picker.

Driven from Lua via UIAction.ShowElement("MoonshineAutopilotHud", 0) and UIAction.SetVariable(...):
  - panelVisible : panel._visible (boolean)
  - panelAlpha   : panel._alpha (0..100)
  - bodyHtml     : panel.body.htmlText (HTML string)
  - bgScaleY     : panel.bg._yscale (percent of 100px base height; grows upward)
"""
import os
import struct
import sys
import zlib


def u8(v): return struct.pack('<B', v)
def u16(v): return struct.pack('<H', v)
def s16(v): return struct.pack('<h', v)
def u32(v): return struct.pack('<I', v)
def s32(v): return struct.pack('<i', v)
def cstr(s): return s.encode('utf-8') + b'\x00'


class Bits:
    def __init__(self): self.bits = []
    def ub(self, n, v):
        for i in range(n - 1, -1, -1): self.bits.append((v >> i) & 1)
    def sb(self, n, v):
        if v < 0: v += 1 << n
        self.ub(n, v)
    def bytes(self):
        b = self.bits + [0] * ((8 - len(self.bits) % 8) % 8)
        return bytes(int(''.join(map(str, b[i:i + 8])), 2) for i in range(0, len(b), 8))


def nbits_signed(*vals):
    n = 1
    for v in vals:
        while not (-(1 << (n - 1)) <= v < (1 << (n - 1))): n += 1
    return n


def rect(xmin, xmax, ymin, ymax):
    n = nbits_signed(xmin, xmax, ymin, ymax)
    b = Bits(); b.ub(5, n)
    for v in (xmin, xmax, ymin, ymax): b.sb(n, v)
    return b.bytes()


def matrix(tx=0, ty=0):
    b = Bits()
    b.ub(1, 0); b.ub(1, 0)
    n = nbits_signed(tx, ty); b.ub(5, n); b.sb(n, tx); b.sb(n, ty)
    return b.bytes()


def matrix_scale(sx, sy, tx=0, ty=0):
    b = Bits()
    b.ub(1, 1)
    sx_fx = int(round(sx * 65536))
    sy_fx = int(round(sy * 65536))
    ns = nbits_signed(sx_fx, sy_fx)
    b.ub(5, ns); b.sb(ns, sx_fx); b.sb(ns, sy_fx)
    b.ub(1, 0)
    nt = nbits_signed(tx, ty)
    b.ub(5, nt); b.sb(nt, tx); b.sb(nt, ty)
    return b.bytes()


def define_external_image2(cid, export_name, filename, w=64, h=64):
    raise NotImplementedError("unused; CWS loads DDS icons via MovieClipLoader.loadClip")


def tag(code, body):
    if len(body) < 0x3f: return u16((code << 6) | len(body)) + body
    return u16((code << 6) | 0x3f) + u32(len(body)) + body


def define_shape_rect(cid, w, h, rgba):
    """DefineShape3: solid rectangle w x h (twips) at (0, 0)."""
    fills = u8(1) + u8(0x00) + bytes(rgba)
    lines = u8(0)
    b = Bits()
    b.ub(4, 1); b.ub(4, 0)
    b.ub(1, 0); b.ub(5, 0b00011)
    b.ub(5, 1); b.sb(1, 0); b.sb(1, 0)
    b.ub(1, 1)
    def line(dx, dy):
        n = max(2, nbits_signed(dx, dy))
        assert n - 2 <= 15, f"SWF StraightEdgeRecord NumBits overflow: n={n}"
        b.ub(1, 1); b.ub(1, 1); b.ub(4, n - 2)
        if dx and dy: b.ub(1, 1); b.sb(n, dx); b.sb(n, dy)
        elif dx: b.ub(1, 0); b.ub(1, 0); b.sb(n, dx)
        else: b.ub(1, 0); b.ub(1, 1); b.sb(n, dy)
    line(w, 0); line(0, h); line(-w, 0); line(0, -h)
    b.ub(6, 0)
    return tag(32, u16(cid) + rect(0, w, 0, h) + fills + lines + b.bytes())


def import_font(url, fid, name):
    return tag(71, cstr(url) + u8(1) + u8(0) + u16(1) + u16(fid) + cstr(name))


def define_edit_text(cid, xmin, xmax, ymin, ymax, fid, height_twips, rgba, text='', align=0, leading=0):
    flags = 1 | 4 | 8 | 32 | 64 | 256 | 4096 | 8192
    if text: flags |= 128
    body = u16(cid) + rect(xmin, xmax, ymin, ymax) + u16(flags) + u16(fid) + u16(height_twips) + bytes(rgba)
    body += u8(align) + u16(0) + u16(0) + u16(0) + s16(leading)
    body += cstr('')
    if text: body += cstr(text)
    return tag(37, body)


def define_edit_text_html(cid, xmin, xmax, ymin, ymax, fid, height_twips, rgba, text='', align=1, leading=28):
    flags = 1 | 4 | 8 | 32 | 64 | 256 | 512 | 4096 | 8192
    if text: flags |= 128
    body = u16(cid) + rect(xmin, xmax, ymin, ymax) + u16(flags) + u16(fid) + u16(height_twips) + bytes(rgba)
    body += u8(align) + u16(0) + u16(0) + u16(0) + s16(leading)
    body += cstr('')
    if text: body += cstr(text)
    return tag(37, body)


def place(cid, depth, name=None, tx=0, ty=0):
    flags = 0x02 | 0x04
    if name: flags |= 0x20
    body = u8(flags) + u16(depth) + u16(cid) + matrix(tx, ty)
    if name: body += cstr(name)
    return tag(26, body)


def place_scaled(cid, depth, name=None, tx=0, ty=0, sx=1.0, sy=1.0):
    flags = 0x02 | 0x04
    if name: flags |= 0x20
    body = u8(flags) + u16(depth) + u16(cid) + matrix_scale(sx, sy, tx, ty)
    if name: body += cstr(name)
    return tag(26, body)


def place3_shadow(cid, depth, name, tx, ty):
    flags, flags2 = 0x02 | 0x04 | 0x20, 0x01
    body = u8(flags) + u8(flags2) + u16(depth) + u16(cid) + matrix(tx, ty) + cstr(name)
    shadow = (u8(0) + bytes([0, 0, 0, 235])
              + struct.pack('<ii', int(3.5 * 65536), int(3.0 * 65536))
              + struct.pack('<ii', int(0.79 * 65536), int(1.8 * 65536))
              + struct.pack('<h', int(1.6 * 256))
              + u8(0x23))
    return tag(70, body + u8(1) + shadow)


def sprite(sid, inner_tags):
    return tag(39, u16(sid) + u16(1) + b''.join(inner_tags) + tag(1, b'') + tag(0, b''))


def push_str(s): b = cstr(s); return u8(0x96) + u16(len(b) + 1) + u8(0) + b
def push_int(v): return u8(0x96) + u16(5) + u8(7) + s32(v)
def push_undef(): return u8(0x96) + u16(1) + u8(3)
GET_VARIABLE, SET_VARIABLE, GET_MEMBER, SET_MEMBER = u8(0x1C), u8(0x1D), u8(0x4E), u8(0x4F)
ADD, SUBTRACT, DIVIDE, MULTIPLY = u8(0x0A), u8(0x0B), u8(0x0D), u8(0x0C)
NOT, GET_TIME, CALL_FUNCTION, RETURN, POP = u8(0x12), u8(0x34), u8(0x3D), u8(0x3E), u8(0x17)
LESS2 = u8(0x48)
NEW_OBJECT, CALL_METHOD = u8(0x40), u8(0x52)


def set_var(name, val_code):
    return push_str(name) + val_code + SET_VARIABLE


def if_then(cond_code, then_code):
    return cond_code + NOT + u8(0x9D) + u16(2) + s16(len(then_code)) + then_code


def get_path(parts):
    code = push_str(parts[0]) + GET_VARIABLE
    for p in parts[1:]:
        code += push_str(p) + GET_MEMBER
    return code


def load_icon(icon_name, url):
    # AS2 CALL_METHOD stack: argN, ..., arg1, numArgs, object, methodName
    return (
        get_path(['mapBar', 'group', icon_name, 'holder', 'img'])
        + push_str(url)
        + push_int(2)
        + push_int(0) + push_str('MovieClipLoader') + NEW_OBJECT
        + push_str('loadClip')
        + CALL_METHOD + POP
    )


def set_member(obj, member, value_code):
    return push_str(obj) + GET_VARIABLE + push_str(member) + value_code + SET_MEMBER


def define_function(name, params, code):
    body = cstr(name) + u16(len(params)) + b''.join(cstr(p) for p in params) + u16(len(code))
    return u8(0x9B) + u16(len(body)) + body + code


def do_action_frame():
    stage = (push_str('Stage') + GET_VARIABLE + push_str('scaleMode') + push_str('noScale') + SET_MEMBER
             + push_str('Stage') + GET_VARIABLE + push_str('align') + push_str('TL') + SET_MEMBER)
    scale_expr = push_str('sh') + GET_VARIABLE + push_int(1080) + DIVIDE + push_int(100) + MULTIPLY
    # bar_x = sw / 2 + 80 * (sh / 1080)
    bar_x_expr = (
        push_str('sw') + GET_VARIABLE + push_int(2) + DIVIDE
        + push_int(80) + push_str('sh') + GET_VARIABLE + push_int(1080) + DIVIDE + MULTIPLY
        + ADD
    )
    toast_y_expr = push_int(238) + push_str('sh') + GET_VARIABLE + push_int(1080) + DIVIDE + MULTIPLY
    resize_body = (
        set_member('panel', '_x', push_str('sw') + GET_VARIABLE)
        + set_member('panel', '_y', push_str('sh') + GET_VARIABLE)
        + set_member('panel', '_xscale', scale_expr)
        + set_member('panel', '_yscale', scale_expr)
        + set_member('mapBar', '_x', bar_x_expr)
        + set_member('mapBar', '_y', push_str('sh') + GET_VARIABLE)
        + set_member('mapBar', '_xscale', scale_expr)
        + set_member('mapBar', '_yscale', scale_expr)
        + set_member('mapToast', '_x', push_str('sw') + GET_VARIABLE + push_int(2) + DIVIDE)
        + set_member('mapToast', '_y', toast_y_expr)
        + set_member('mapToast', '_xscale', scale_expr)
        + set_member('mapToast', '_yscale', scale_expr)
    )
    init_hide = (
        set_member('mapBar', '_visible', u8(0x96) + u16(2) + u8(5) + u8(0))
        + set_member('mapBar', '_alpha', push_int(0))
        + set_member('mapToast', '_visible', u8(0x96) + u16(2) + u8(5) + u8(0))
        + set_member('mapToast', '_alpha', push_int(0))
        + set_var('_bfOn', push_int(0))
        + set_var('_bfStart', push_int(0))
        + set_var('_bfDur', push_int(1))
        + set_var('_bfTarget', push_int(100))
        + set_var('_mtOn', push_int(0))
        + set_var('_mtStart', push_int(0))
        + set_var('_mtHold', push_int(2200))
    )
    icons_load = (
        load_icon('iconKb', 'img://Libs/UI/Textures/buttons/key.dds')
        + load_icon('iconXbox', 'img://Libs/UI/Textures/buttons/xi_a.dds')
        + load_icon('iconPs', 'img://Libs/UI/Textures/buttons/pad_cross.dds')
    )
    fn_start_fade = define_function(
        'cry_startBarFade',
        ['delayMs', 'durMs', 'targetAlpha'],
        set_member('mapBar', '_alpha', push_int(0))
        + set_var('_bfStart', GET_TIME + push_str('delayMs') + GET_VARIABLE + ADD)
        + set_var('_bfDur', push_str('durMs') + GET_VARIABLE)
        + if_then(push_str('_bfDur') + GET_VARIABLE + push_int(1) + LESS2, set_var('_bfDur', push_int(1)))
        + set_var('_bfTarget', push_str('targetAlpha') + GET_VARIABLE)
        + if_then(push_str('_bfTarget') + GET_VARIABLE + push_int(1) + LESS2, set_var('_bfTarget', push_int(100)))
        + set_var('_bfOn', push_int(1)),
    )
    fn_stop_fade = define_function(
        'cry_stopBarFade',
        [],
        set_var('_bfOn', push_int(0))
        + set_member('mapBar', '_alpha', push_int(0)),
    )
    fn_show_toast = define_function(
        'cry_showMapToast',
        ['holdMs'],
        set_member('mapToast', '_visible', u8(0x96) + u16(2) + u8(5) + u8(1))
        + set_member('mapToast', '_alpha', push_int(0))
        + set_var('_mtStart', GET_TIME)
        + set_var('_mtHold', push_str('holdMs') + GET_VARIABLE)
        + if_then(push_str('_mtHold') + GET_VARIABLE + push_int(200) + LESS2, set_var('_mtHold', push_int(2200)))
        + set_var('_mtOn', push_int(1)),
    )
    fn_hide_toast = define_function(
        'cry_hideMapToast',
        [],
        set_var('_mtOn', push_int(0))
        + set_member('mapToast', '_visible', u8(0x96) + u16(2) + u8(5) + u8(0))
        + set_member('mapToast', '_alpha', push_int(0)),
    )
    fn_toast_tick = define_function(
        'cry_toastTick',
        [],
        if_then(push_str('_mtOn') + GET_VARIABLE + push_int(1) + LESS2, push_undef() + RETURN)
        + set_var('_mtEl', GET_TIME + push_str('_mtStart') + GET_VARIABLE + SUBTRACT)
        + if_then(
            push_str('_mtEl') + GET_VARIABLE + push_int(180) + LESS2,
            set_member(
                'mapToast',
                '_alpha',
                push_str('_mtEl') + GET_VARIABLE + push_int(100) + MULTIPLY + push_int(180) + DIVIDE,
            ) + push_undef() + RETURN,
        )
        + set_var('_mtFadeAt', push_int(180) + push_str('_mtHold') + GET_VARIABLE + ADD)
        + if_then(
            push_str('_mtEl') + GET_VARIABLE + push_str('_mtFadeAt') + GET_VARIABLE + LESS2,
            set_member('mapToast', '_alpha', push_int(100)) + push_undef() + RETURN,
        )
        + set_var('_mtEnd', push_str('_mtFadeAt') + GET_VARIABLE + push_int(350) + ADD)
        + if_then(
            push_str('_mtEl') + GET_VARIABLE + push_str('_mtEnd') + GET_VARIABLE + LESS2,
            set_member(
                'mapToast',
                '_alpha',
                push_str('_mtEnd') + GET_VARIABLE + push_str('_mtEl') + GET_VARIABLE + SUBTRACT
                + push_int(100) + MULTIPLY + push_int(350) + DIVIDE,
            ) + push_undef() + RETURN,
        )
        + set_member('mapToast', '_alpha', push_int(0))
        + set_member('mapToast', '_visible', u8(0x96) + u16(2) + u8(5) + u8(0))
        + set_var('_mtOn', push_int(0)),
    )
    fn_bar_tick = define_function(
        'cry_barTick',
        [],
        push_int(0) + push_str('cry_toastTick') + CALL_FUNCTION + POP
        + if_then(push_str('_bfOn') + GET_VARIABLE + push_int(1) + LESS2, push_undef() + RETURN)
        + set_var('_bfEl', GET_TIME + push_str('_bfStart') + GET_VARIABLE + SUBTRACT)
        + if_then(
            push_str('_bfEl') + GET_VARIABLE + push_int(1) + LESS2,
            set_member('mapBar', '_alpha', push_int(0)) + push_undef() + RETURN,
        )
        + if_then(
            push_str('_bfEl') + GET_VARIABLE + push_str('_bfDur') + GET_VARIABLE + LESS2,
            set_member(
                'mapBar',
                '_alpha',
                push_str('_bfEl') + GET_VARIABLE + push_str('_bfTarget') + GET_VARIABLE + MULTIPLY
                + push_str('_bfDur') + GET_VARIABLE + DIVIDE,
            ) + push_undef() + RETURN,
        )
        + set_member('mapBar', '_alpha', push_str('_bfTarget') + GET_VARIABLE)
        + set_var('_bfOn', push_int(0)),
    )
    bind_tick = set_var('onEnterFrame', push_str('cry_barTick') + GET_VARIABLE)
    fn = define_function('cry_onResize', ['w', 'h', 'sw', 'sh'], resize_body)
    call = (push_str('Stage') + GET_VARIABLE + push_str('height') + GET_MEMBER
            + push_str('Stage') + GET_VARIABLE + push_str('width') + GET_MEMBER
            + push_int(0) + push_int(0) + push_int(4)
            + push_str('cry_onResize') + CALL_FUNCTION + POP)
    return tag(
        12,
        stage + init_hide + icons_load + fn_start_fade + fn_stop_fade
        + fn_show_toast + fn_hide_toast + fn_toast_tick + fn_bar_tick
        + bind_tick + fn + call + u8(0),
    )


def build():
    DARK_BG = (16, 13, 9, 205)
    GOLD_LINE = (232, 200, 128, 220)

    T = [
        tag(69, u32(0)),
        tag(9, bytes([0, 0, 0])),
        import_font('gfxfontlib.gfx', 1, 'DefaultFont'),

        # 2, 3, 4: Translucent dark card 560x100 with top-left at (0,0) so _yscale grows
        # downward cleanly from panel.bg._y, plus 4px gold edge bars that stay crisp at any _yscale.
        define_shape_rect(2, 560 * 20, 100 * 20, DARK_BG),
        define_shape_rect(3, 4 * 20, 100 * 20, GOLD_LINE),
        sprite(4, [
            place(2, 1, None, 0, 0),
            place(3, 2, None, 0, 0),
            place(3, 3, None, 556 * 20, 0),
        ]),

        # 5: Dynamic HTML text field (536 x 240 px, top-left anchored inside bg)
        define_edit_text_html(5, 0, 536 * 20, 0, 240 * 20, 1, 20 * 20, (245, 238, 218, 248), align=1, leading=26),

        # 7: Tiny hidden off-screen non-HTML EditText for Scaleform GFxTranslator lookup
        define_edit_text(7, 0, 10 * 20, 0, 10 * 20, 1, 12 * 20, (255, 255, 255, 0), align=0, leading=0),

        # 6: 'panel' container placed at screen bottom-right (1920, 1080)
        sprite(6, [
            place(4, 1, 'bg', -596 * 20, -275 * 20),
            place3_shadow(5, 2, 'body', -584 * 20, -269 * 20),
            place(7, 3, 'loc', -10000 * 20, -10000 * 20),
        ]),

        # 8, 9, 13..21: Map bottom-bar hint matching native "Remove checkpoint" / "Center player"
        # (DefaultFont 21px #FFFFFF, 24x24px native DDS button icons loaded via MovieClipLoader.loadClip)
        import_font('gfxfontlib.gfx', 13, 'DefaultFontBold'),
        sprite(14, []),
        sprite(15, [
            place(14, 1, 'img', 0, 0),
        ]),
        define_edit_text(17, 0, 29 * 20, -10 * 20, 12 * 20, 13, 15 * 20, (0, 0, 0, 255), text='E', align=2, leading=0),
        sprite(18, [
            place_scaled(15, 1, 'holder', 0, -290, 0.455, 0.455),
            place(17, 2, 'keyLabel', 0, 0),
        ]),
        sprite(19, [
            place_scaled(15, 1, 'holder', 0, -290, 0.455, 0.455),
        ]),
        sprite(20, [
            place_scaled(15, 1, 'holder', 0, -290, 0.455, 0.455),
        ]),
        define_edit_text_html(8, 0, 480 * 20, -32 * 20, 6 * 20, 1, 20 * 20, (255, 255, 255, 255), align=0, leading=0),
        sprite(21, [
            place(18, 1, 'iconKb', 0, -17 * 20),
            place(19, 2, 'iconXbox', 0, -17 * 20),
            place(20, 3, 'iconPs', 0, -17 * 20),
            place3_shadow(8, 4, 'text', 38 * 20, 5 * 20),
        ]),
        sprite(9, [
            place(21, 1, 'group', -64 * 20, 0),
        ]),

        # 22..25: Centered refusal toast banner over the Map ("You can't start walking from ...")
        define_shape_rect(22, 680 * 20, 52 * 20, (14, 11, 8, 210)),
        define_shape_rect(23, 680 * 20, 2 * 20, (210, 178, 112, 180)),
        define_edit_text_html(24, 0, 640 * 20, 0, 44 * 20, 1, 24 * 20, (255, 245, 220, 255), align=2, leading=0),
        sprite(25, [
            place(22, 1, None, -340 * 20, -26 * 20),
            place(23, 2, None, -340 * 20, -26 * 20),
            place(23, 3, None, -340 * 20, 24 * 20),
            place3_shadow(24, 4, 'text', -320 * 20, -18 * 20),
        ]),

        place(6, 1, 'panel', 1920 * 20, 1080 * 20),
        place(9, 2, 'mapBar', 960 * 20, 1080 * 20),
        place(25, 3, 'mapToast', 960 * 20, 238 * 20),
        do_action_frame(),
        tag(1, b''),
        tag(0, b''),
    ]
    body = rect(0, 1920 * 20, 0, 1080 * 20) + u16(30 << 8) + u16(1) + b''.join(T)
    return b'CWS' + u8(8) + u32(8 + len(body)) + zlib.compress(body, 9)


if __name__ == '__main__':
    out = sys.argv[1] if len(sys.argv) > 1 else os.path.join(
        os.path.dirname(os.path.dirname(os.path.abspath(__file__))),
        'mod', 'assets', 'pak', 'Libs', 'UI', 'MoonshineAutopilotHud.gfx',
    )
    os.makedirs(os.path.dirname(out), exist_ok=True)
    data = build()
    with open(out, 'wb') as f:
        f.write(data)
    print(out, len(data), 'bytes')
