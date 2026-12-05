#!/usr/bin/env python3
"""Writes mod/assets/pak/Libs/UI/MoonshineStickHud.gfx: KCD2-styled bow-tension reticle
and bottom-right control prompt for Stick-Throwing Mode.

Driven from Lua via UIAction.ShowElement("MoonshineStickHud", 0) and UIAction.SetVariable(...):
  - reticleAlpha : center._alpha (0..100)
  - leftX        : center.leftTick._x  (e.g. -28 -> -10 as draw charges)
  - rightX       : center.rightTick._x (e.g. +28 -> +10 as draw charges)
  - leftAlpha    : center.leftTick._alpha
  - rightAlpha   : center.rightTick._alpha
  - barVisible   : center.bar._visible (boolean)
  - barScale     : center.bar.fill._xscale (0..100)
  - barAlpha     : center.bar._alpha (0..100)
  - hintHtml     : corner.hint.htmlText
  - hintVisible  : corner._visible (boolean)
"""
import struct, sys, zlib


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


def define_edit_text_html(cid, xmin, xmax, ymin, ymax, fid, height_twips, rgba, text='', align=1, leading=30):
    # align=1 -> right-aligned for bottom-right HUD prompt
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


# --- AS2 responsive layout ---------------------------------------------------------------
def push_str(s): b = cstr(s); return u8(0x96) + u16(len(b) + 1) + u8(0) + b
def push_int(v): return u8(0x96) + u16(5) + u8(7) + s32(v)
GET_VARIABLE, GET_MEMBER, SET_MEMBER = u8(0x1C), u8(0x4E), u8(0x4F)
DIVIDE, MULTIPLY, CALL_FUNCTION, POP = u8(0x0D), u8(0x0C), u8(0x3D), u8(0x17)


def set_member(obj, member, value_code):
    return push_str(obj) + GET_VARIABLE + push_str(member) + value_code + SET_MEMBER


def define_function(name, params, code):
    body = cstr(name) + u16(len(params)) + b''.join(cstr(p) for p in params) + u16(len(code))
    return u8(0x9B) + u16(len(body)) + body + code


def do_action_frame():
    """Stage.scaleMode = 'noScale'; Stage.align = 'TL';
    function cry_onResize(w, h, sw, sh) {
        var sc = sh / 1080 * 100;
        center._x = sw / 2; center._y = sh / 2;
        center._xscale = sc; center._yscale = sc;
        corner._x = sw; corner._y = sh;
        corner._xscale = sc; corner._yscale = sc;
    }
    cry_onResize(0, 0, Stage.width, Stage.height);
    """
    stage = (push_str('Stage') + GET_VARIABLE + push_str('scaleMode') + push_str('noScale') + SET_MEMBER
             + push_str('Stage') + GET_VARIABLE + push_str('align') + push_str('TL') + SET_MEMBER)
    scale_expr = push_str('sh') + GET_VARIABLE + push_int(1080) + DIVIDE + push_int(100) + MULTIPLY
    resize_body = (
        set_member('center', '_x', push_str('sw') + GET_VARIABLE + push_int(2) + DIVIDE)
        + set_member('center', '_y', push_str('sh') + GET_VARIABLE + push_int(2) + DIVIDE)
        + set_member('center', '_xscale', scale_expr)
        + set_member('center', '_yscale', scale_expr)
        + set_member('corner', '_x', push_str('sw') + GET_VARIABLE)
        + set_member('corner', '_y', push_str('sh') + GET_VARIABLE)
        + set_member('corner', '_xscale', scale_expr)
        + set_member('corner', '_yscale', scale_expr)
    )
    fn = define_function('cry_onResize', ['w', 'h', 'sw', 'sh'], resize_body)
    call = (push_str('Stage') + GET_VARIABLE + push_str('height') + GET_MEMBER
            + push_str('Stage') + GET_VARIABLE + push_str('width') + GET_MEMBER
            + push_int(0) + push_int(0) + push_int(4)
            + push_str('cry_onResize') + CALL_FUNCTION + POP)
    return tag(12, stage + fn + call + u8(0))


def build():
    GOLD = (255, 236, 165, 235)     # KCD2 warm parchment-gold (#FFECA5)
    DARK = (15, 12, 8, 175)         # Subtle dark backing for day/sky contrast
    TRACK = (20, 16, 10, 165)       # Draw-bar dark track

    T = [
        tag(69, u32(0)),
        tag(9, bytes([0, 0, 0])),
        import_font('gfxfontlib.gfx', 1, 'DefaultFont'),

        # 2, 3: Center pip (6x6 dark backing + 4x4 gold core, centered around origin)
        define_shape_rect(2, 6 * 20, 6 * 20, DARK),
        define_shape_rect(3, 4 * 20, 4 * 20, GOLD),
        sprite(4, [
            place(2, 1, None, -3 * 20, -3 * 20),
            place(3, 2, None, -2 * 20, -2 * 20),
        ]),

        # 5, 6, 7: Vertical bow-tension tick (4x14 dark backing + 2x12 gold core)
        define_shape_rect(5, 4 * 20, 14 * 20, DARK),
        define_shape_rect(6, 2 * 20, 12 * 20, GOLD),
        sprite(7, [
            place(5, 1, None, -2 * 20, -7 * 20),
            place(6, 2, None, -1 * 20, -6 * 20),
        ]),

        # 8, 9, 10, 11: Thin horizontal draw-tension bar below reticle (64x5 track + 60x3 gold fill)
        define_shape_rect(8, 64 * 20, 5 * 20, TRACK),
        define_shape_rect(9, 60 * 20, 3 * 20, GOLD),
        sprite(10, [place(9, 1, None, 0, 0)]),   # fill clip (origin at left so _xscale grows L->R!)
        sprite(11, [
            place(8, 1, 'track', -32 * 20, 0),
            place(10, 2, 'fill', -30 * 20, 1 * 20),
        ]),

        # 12: 'center' container at screen midpoint
        sprite(12, [
            place(4, 1, 'pip', 0, 0),
            place(7, 2, 'leftTick', -26 * 20, 0),
            place(7, 3, 'rightTick', 26 * 20, 0),
            place(11, 4, 'bar', 0, 22 * 20),
        ]),

        # 13, 14: Bottom-right control prompt text (22 px DefaultFont, right-aligned)
        define_edit_text_html(13, -760 * 20, 0, 0, 72 * 20, 1, 22 * 20, (245, 238, 218, 245)),
        sprite(14, [
            place3_shadow(13, 1, 'hint', -48 * 20, -96 * 20),
        ]),

        place(12, 1, 'center', 960 * 20, 540 * 20),
        place(14, 2, 'corner', 1920 * 20, 1080 * 20),
        do_action_frame(),
        tag(1, b''),
        tag(0, b''),
    ]
    body = rect(0, 1920 * 20, 0, 1080 * 20) + u16(30 << 8) + u16(1) + b''.join(T)
    return b'CWS' + u8(8) + u32(8 + len(body)) + zlib.compress(body, 9)


if __name__ == '__main__':
    out = sys.argv[1] if len(sys.argv) > 1 else 'mod/assets/pak/Libs/UI/MoonshineStickHud.gfx'
    data = build()
    with open(out, 'wb') as f:
        f.write(data)
    print(out, len(data), 'bytes')
