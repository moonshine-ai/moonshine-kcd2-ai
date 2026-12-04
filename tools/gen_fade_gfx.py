#!/usr/bin/env python3
"""Writes mod/assets/pak/Libs/UI/MoonshineFade.gfx: a fullscreen black fade curtain.

Driven from Lua via UIAction.ShowElement("MoonshineFade", 0) and
UIAction.SetVariable("MoonshineFade", 0, "alpha", 0..100). Completely immune to
CryEngine post-process/HDR/Time-of-Day/perk overrides (e.g. Night Crawler at midnight).
"""
import struct, sys, zlib

def u8(v): return struct.pack('<B', v)
def u16(v): return struct.pack('<H', v)
def u32(v): return struct.pack('<I', v)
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
    fills = u8(1) + u8(0x00) + bytes(rgba)
    lines = u8(0)
    b = Bits()
    b.ub(4, 1); b.ub(4, 0)
    b.ub(1, 0); b.ub(5, 0b00011)
    b.ub(5, 1); b.sb(1, 0); b.sb(1, 0)
    b.ub(1, 1)
    def line(dx, dy):
        n = max(2, nbits_signed(dx, dy))
        assert n - 2 <= 15, f"SWF StraightEdgeRecord 4-bit NumBits overflow: n={n} for ({dx},{dy})"
        b.ub(1, 1); b.ub(1, 1); b.ub(4, n - 2)
        if dx and dy: b.ub(1, 1); b.sb(n, dx); b.sb(n, dy)
        elif dx: b.ub(1, 0); b.ub(1, 0); b.sb(n, dx)
        else: b.ub(1, 0); b.ub(1, 1); b.sb(n, dy)
    line(w, 0); line(0, h); line(-w, 0); line(0, -h)
    b.ub(6, 0)
    return tag(32, u16(cid) + rect(0, w, 0, h) + fills + lines + b.bytes())

def place(cid, depth, name=None, tx=0, ty=0):
    flags = 0x02 | 0x04
    if name: flags |= 0x20
    body = u8(flags) + u16(depth) + u16(cid) + matrix(tx, ty)
    if name: body += cstr(name)
    return tag(26, body)

def sprite(sid, inner_tags):
    return tag(39, u16(sid) + u16(1) + b''.join(inner_tags) + tag(1, b'') + tag(0, b''))

def push_str(s): b = cstr(s); return u8(0x96) + u16(len(b) + 1) + u8(0) + b
def push_int(v): return u8(0x96) + u16(5) + u8(7) + struct.pack('<i', v)
GET_VARIABLE, SET_MEMBER = u8(0x1C), u8(0x4F)

def do_action_init():
    # Stage.scaleMode = "noScale"; Stage.align = "TL";
    # curtain._xscale = 300; curtain._yscale = 300; curtain._alpha = 0;
    code = (push_str('Stage') + GET_VARIABLE + push_str('scaleMode') + push_str('noScale') + SET_MEMBER
            + push_str('Stage') + GET_VARIABLE + push_str('align') + push_str('TL') + SET_MEMBER
            + push_str('curtain') + GET_VARIABLE + push_str('_xscale') + push_int(300) + SET_MEMBER
            + push_str('curtain') + GET_VARIABLE + push_str('_yscale') + push_int(300) + SET_MEMBER
            + push_str('curtain') + GET_VARIABLE + push_str('_alpha') + push_int(0) + SET_MEMBER
            + u8(0))
    return tag(12, code)

def build():
    T = [tag(69, u32(0)), tag(9, bytes([0, 0, 0]))]
    # 2000 x 2000 px = 40,000 twips (n=17, NumBits=15 — max valid 4-bit StraightEdgeRecord!),
    # scaled 300% by curtain._xscale/_yscale -> covers 6000 x 6000 px (all displays up to 6K).
    T.append(define_shape_rect(1, 2000 * 20, 2000 * 20, (0, 0, 0, 255)))
    T.append(sprite(2, [place(1, 1, None, -200 * 20, -200 * 20)]))
    T.append(place(2, 1, 'curtain', 0, 0))
    T.append(do_action_init())
    T += [tag(1, b''), tag(0, b'')]
    body = rect(0, 1920 * 20, 0, 1080 * 20) + u16(30 << 8) + u16(1) + b''.join(T)
    return b'CWS' + u8(8) + u32(8 + len(body)) + zlib.compress(body, 9)

if __name__ == '__main__':
    out = sys.argv[1] if len(sys.argv) > 1 else 'mod/assets/pak/Libs/UI/MoonshineFade.gfx'
    data = build()
    open(out, 'wb').write(data)
    print(out, len(data), 'bytes')
