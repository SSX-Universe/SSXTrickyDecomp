#!/usr/bin/env python3
"""Check whether a partial does the same as retail, although its instructions differ.

objdiff says how much of a function's code is equal, not whether the rest matters. This runs both versions side by side with symbols
in place of values: from the entry, block by block, each register, stack slot and store is an expression over what the function was
given. At every branch, call and return the two must agree on
  - the condition, with its signedness and constant, and where each outcome leads;
  - the function called and every argument register that it reads;
  - the stores to memory so far: address, width, value, and their order where two could touch the same place;
  - what a load can see: its address, width and signedness, and the stores before it that could change it;
  - the constants, also those behind an address in .rodata; the jump tables, case by case;
  - $v0, $f0 and the saved registers at the end.
Which register holds what, the order of independent instructions, the place of a spilled value, a branch's form and the order of the
blocks don't matter. At a loop, only what was equal in both versions every time round is taken for equal.

    tools/partials_check.py                    every partial: SAME, or what differs, with both addresses
    tools/partials_check.py <unit> [symbol]    one unit or function (also one that matches)
                                               --all: matching ones too; --on: goes on where a condition differs
    tools/partials_check.py --selftest[=7]     changes single instructions of matching functions and checks that each is found;
                                               another number chooses others
    tools/partials_check.py --list [unit]      compares the run with doc/partials_behaviour.md and prints only what changed: partials
                                               that are new, gone or match now, another percentage, another place or kind of
                                               difference than the list says. Exits with 1 if a function differs in a way that
                                               isn't in the list
    tools/partials_check.py --list=write       the same, and then takes the percentages and places over into the list. The rows and
                                               their remarks stay hand work: read the new places first
Run after `./configure.py -c --objects && ninja`. JOBS=<n> sets how many processes share the work (default 2).

SAME is a proof, but for what it takes for granted, printed with it when it was needed:
  - `types`: a float access and an integer access through different pointers don't overlap (GCC orders them by this rule);
  - `places`: two addresses made from different pointers don't overlap; with a function's name, the pairs are listed;
  - `slots`: a local of ours at another place in the stack frame is the one that retail has at the place it is paired with.
Always taken for granted: the EE's compare has no NaN, so !(a < b) is b <= a; nothing divides by zero;
a pointer that the function was given or loaded doesn't lead into its own frame. A difference it reports isn't always one: it knows
few rules of arithmetic, pairs blocks strictly, and can't see which arguments a virtual call reads ("perhaps argument").
"""
import contextlib
import io
import json
import os
import re
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import check_strings
import match_rules
import processes
from check_jumptables import ASM_WORD, Object, code_part, jump_tables, retail_function, signed
from check_strings import ELF, ROOT, c_string, retail_bytes

GP = 0x003C38F0
RODATA = 0x35F700, 0x3BB790
M32, M64 = 0xFFFFFFFF, 0xFFFFFFFFFFFFFFFF
SP, RA = 29, 31
SAVED = [16, 17, 18, 19, 20, 21, 22, 23, 28, 30]
ARGS = ["r%d" % i for i in range(4, 12)] + ["f%d" % i for i in range(12, 20)]
CALLER_SAVED = ["r%d" % i for i in range(1, 32) if i not in SAVED + [SP, RA]] + ["f%d" % i for i in range(20)] + \
    ["hi", "lo", "hi1", "lo1", "acc", "fcc"]

# --- expressions: numbers that stand for tuples, so that equal expressions have equal numbers ---
NODES, INDEX, OWNERS = [], {}, []


def node(*t):
    n = INDEX.get(t)
    if n is None:
        n = INDEX[t] = len(NODES)
        NODES.append(t)
        owners = {t[1]} if t[0] == "phi" else set()
        for x in t[1:] if t[0] not in ("phi", "k", "sym") else ():
            owners |= under(x)
        OWNERS.append(frozenset(owners))
    return n


def forget(count):
    """Takes out all expressions but the first count: what compare prints then doesn't depend on the functions before."""
    for t in NODES[count:]:
        del INDEX[t]
    del NODES[count:], OWNERS[count:]


class N(int):
    """An expression inside another one, apart from the plain numbers."""


def under(x):
    if isinstance(x, N):
        return OWNERS[x]
    if isinstance(x, (tuple, frozenset)):
        out = set()
        for y in x:
            out |= under(y)
        return out
    return set()


def sext(v):
    v &= M32
    return (v | 0xFFFFFFFF00000000) if v & 0x80000000 else v


def k(v):
    return node("k", v & M64)


ZERO = k(0)


def const(n):
    return NODES[n][1] if NODES[n][0] == "k" else None


def poly(n):
    t = NODES[n]
    if t[0] == "k":
        return t[1] & M32, ()
    if t[0] == "sum":
        return t[1], t[2]
    return 0, ((N(n), 1),)


def make(c, terms):
    c &= M32
    terms = tuple(sorted((N(a), f & M32) for a, f in terms if f & M32))
    if not terms:
        return k(sext(c))
    if c == 0 and len(terms) == 1 and terms[0][1] == 1:
        return int(terms[0][0])
    return node("sum", c, terms)


def add(a, b, sign=1):
    if b == ZERO:
        return a
    if a == ZERO and sign == 1:
        return b
    (c, s), (d, t) = poly(a), poly(b)
    terms = dict(s)
    for x, f in t:
        terms[x] = terms.get(x, 0) + sign * f
    return make(c + sign * d, terms.items())


def scale(a, f):
    c, s = poly(a)
    return make(c * f, [(x, g * f) for x, g in s])


def op(name, *args):
    return node(name, *[N(a) if type(a) is int else a[0] if type(a) is tuple and a[:1] == (a[0],) and len(a) == 1 else a for a in args])


def commute(name, *args):
    return node(name, *[N(a) for a in sorted(args)])


def product(a, b):
    """The low half; by a constant it is the same whether by mult or by shifts and additions"""
    if const(a) is not None:
        return scale(b, const(a))
    return scale(a, const(b)) if const(b) is not None else commute("mul", a, b)


# A condition is (expression, whether it must be true).
def truth(cond, want=True):
    """The value 0 or 1 of a condition."""
    n, pol = cond
    pol = pol == want
    if const(n) is not None:
        return k(1 if bool(const(n)) == pol else 0)
    return node("bool", N(n), pol)


def equal(a, b):
    if a == b:
        return k(1), True
    if b == ZERO and NODES[a][0] == "bool":
        return int(NODES[a][1]), not NODES[a][2]
    if a == ZERO and NODES[b][0] == "bool":
        return equal(b, a)
    if b == ZERO and NODES[a][0] == "xor":
        return equal(int(NODES[a][1]), int(NODES[a][2]))
    if const(a) is not None and const(b) is not None:
        return k(0), True
    d, e = add(a, b, -1), add(b, a, -1)
    if const(d) is not None:
        return k(0), True
    return node("eq0", N(min(d, e))), True


def less(a, b, unsigned=False):
    ca, cb = const(a), const(b)
    if ca is not None and cb is not None:
        if not unsigned:
            ca, cb = (v - (1 << 64) if v >> 63 else v for v in (ca, cb))
        return k(1 if ca < cb else 0), True
    if unsigned and cb == 1:
        return equal(a, ZERO)
    if unsigned and ca == 0:
        n, p = equal(b, ZERO)
        return n, not p
    if ca is not None:                          # c < x is !(x < c + 1)
        return node("ltu" if unsigned else "lt", N(b), N(k(ca + 1))), False
    return node("ltu" if unsigned else "lt", N(a), N(b)), True


def show(n, depth=5):
    t = NODES[n]
    if t[0] == "k":
        v = t[1]
        if v <= M32 or v >= 0xFFFFFFFF80000000:
            v &= M32
            f = struct.unpack("<f", struct.pack("<I", v))[0]
            return hex(v) + (" (%g)" % f if 1e-6 < abs(f) < 1e9 else "") if v > 0xFFFF and not 0x100000 <= v < 0x410000 else hex(v)
        return hex(v)
    if t[0] == "sym":
        return t[1]
    if t[0] == "phi":
        return "<%s@%s>" % (t[2] if isinstance(t[2], str) else show_loc(t[2]), "/".join("%X" % p for p in t[1]))
    if depth == 0:
        return "..."
    if t[0] == "sum":
        parts = [(show(a, depth - 1) if f == 1 else "%s*%s" % (show(a, depth - 1), hex(f) if f < 1 << 31 else f - (1 << 32))) for a, f in t[2]]
        c = t[1] - (1 << 32) if t[1] >> 31 else t[1]
        return "(" + " + ".join(parts) + (" %s 0x%X" % ("+" if c > 0 else "-", abs(c)) if c else "") + ")"
    if t[0] == "load":
        return "%s[%s]%s" % (t[1], show(t[2], depth - 1), "'" * len(t[4]) if t[4] else "")
    return "%s(%s)" % (t[0], ", ".join(show(x, depth - 1) if isinstance(x, N) else str(x) for x in t[1:]))


def show_loc(loc):
    return str(loc)


class Differs(Exception):
    pass


FRAME = node("sym", "frame")
CALLER = node("sym", "caller's frame")
WIDTHS = {0x20: ("b", 1), 0x21: ("h", 2), 0x23: ("w", 4), 0x24: ("bu", 1), 0x25: ("hu", 2), 0x27: ("wu", 4), 0x31: ("w", 4),
          0x37: ("d", 8), 0x1E: ("q", 16), 0x36: ("q", 16),
          0x28: ("b", 1), 0x29: ("h", 2), 0x2B: ("w", 4), 0x39: ("w", 4), 0x3F: ("d", 8), 0x1F: ("q", 16), 0x3E: ("q", 16)}
LOADS = {0x20, 0x21, 0x23, 0x24, 0x25, 0x27, 0x31, 0x37, 0x1E, 0x36}
STORES = {0x28, 0x29, 0x2B, 0x39, 0x3F, 0x1F, 0x3E}
PARTS = {0x22: "lwl", 0x26: "lwr", 0x1A: "ldl", 0x1B: "ldr", 0x2A: "swl", 0x2E: "swr", 0x2C: "sdl", 0x2D: "sdr"}


class Side:
    """One version of the function: its words, with the addresses that relocations give."""

    def __init__(self, name, words, base, high={}, low={}, calls={}, tables=()):
        self.name, self.words, self.base = name, words, base
        self.high, self.low, self.calls = high, low, calls      # index -> address (or, for calls, a target)
        self.tables = {t.at // 4: t for t in tables}
        self.frame, self.saves, self.escaped = 0, set(), set()
        stored, loaded, written, touched = set(), set(), set(), {}
        for i, w in enumerate(words):
            o, rs, rt, rd, imm = w >> 26, w >> 21 & 31, w >> 16 & 31, w >> 11 & 31, signed(w & 0xFFFF)
            if o == 9 and rs == SP and rt == SP and imm < 0 and not self.frame:
                self.frame = -imm
            elif o in (9, 0x19) and rs == SP and rt != SP:
                self.escaped.add(imm)
            elif o == 0 and w & 63 in (0x21, 0x2D, 0x25) and SP in (rs, rt) and rd != SP:
                self.escaped.add(0)
            if rs == SP and (o in LOADS or o in STORES):
                touched.setdefault(imm, set()).add(WIDTHS[o][1])
            elif rs == SP and o in PARTS:
                touched.setdefault(imm, set()).add(1)
                touched.setdefault(imm - 7, set()).add(15)
            if rs == SP and o in STORES:
                first = o in (0x3F, 0x1F) and (rt in SAVED or rt == RA) or o == 0x39 and rt >= 20
                key = (o == 0x39, rt)
                if first and key not in written and i < 60:
                    self.saves.add(imm)
                    written.add(key)
                stored.add(imm)
            elif rs == SP and o in LOADS:
                loaded.add(imm)

        def clean(c):
            """Whether the slot is always taken as a whole"""
            return len(touched[c]) == 1 and not any(d != c and d < c + max(touched[c]) and c < d + max(touched[d]) for d in touched)
        first = min(self.escaped, default=1 << 20)
        # Slots that only this function's own code reaches, by their offset: the rest is memory like any other.
        self.offsets = set(touched) | self.escaped
        self.private = self.saves | {c for c in stored & loaded if c < first and clean(c)}
        self.pointer = lambda address: None
        self.gp = {}                                            # index -> the address of an operand relative to $gp
        self.slots = {}                                         # offset -> distance to retail's place, up to the next one

    def place(self, c):
        """The expression for the address c($sp)."""
        if c >= self.frame:
            return make(c - self.frame, [(CALLER, 1)])
        if c not in self.private:
            start = max((x for x in self.slots if x <= c), default=None)
            if start is not None:
                c += self.slots[start]
        return make(c, [(FRAME, 1)])

    def at(self, i):
        return self.base + i * 4


class State:
    __slots__ = ("regs", "cells", "base", "stores", "facts")

    def __init__(self, regs, cells, base, stores, facts=()):
        self.regs, self.cells, self.base, self.stores = regs, cells, base, stores
        self.facts = dict(facts)                                # condition -> whether it is true on this path

    def copy(self):
        return State(dict(self.regs), dict(self.cells), self.base, list(self.stores), self.facts)

    def memory(self):
        return node("mem", N(self.base), frozenset(N(s[-1]) for s in self.stores))


class Checker:
    def __init__(self, ours, theirs, types="strict"):
        self.sides = {"R": theirs, "O": ours}
        self.types, self.used_types = types, False
        self.results = "r2", "f0"
        self.problems = {}
        self.notes = set()
        self.pairs_of_slots = {}
        self.may, self.assumed = set(), set()

    # --- memory ---
    def overlap(self, a, wa, ca, b, wb, cb):
        """Whether two accesses could touch the same byte. ca, cb: float, integer or anything"""
        (x, s), (y, t) = poly(a), poly(b)
        hard = lambda c, terms: not terms and (0x10000000 <= c < 0x14000000 or c >= 0x70000000 and c < 0x70004000 and False)
        if hard(x, s) or hard(y, t):
            return True
        if s == t:
            d = (y - x) & M32
            return d < wa or (M32 + 1 - d) < wb
        if not s or not t:                                      # a global against something else
            other = t if not s else s
            if any(x[0] in (FRAME, CALLER) for x in other):
                return False
        fs, ft = (any(x[0] == FRAME for x in terms) for terms in (s, t))
        if fs != ft:
            other = t if fs else s
            if all(NODES[x[0]][0] in ("sym", "load") for x in other):
                return False
        if self.types != "strict" and {ca, cb} == {"f", "i"}:
            self.used_types = True
            return False
        if self.types == "places":
            pair = frozenset((N(a), N(b)))
            if pair not in self.may:
                self.used_types = True
                self.assumed.add(pair)
                return False
        return True

    def load(self, st, kind, width, addr, cls):
        c = const(addr)
        if c is not None and RODATA[0] <= c & M32 and (c & M32) + width <= RODATA[1]:
            raw = retail_bytes(self.retail, c & M32, width)
            v = int.from_bytes(raw, "little")
            if kind == "q":
                return node("quad", v)
            if kind in ("b", "h", "w") and v >> (width * 8 - 1):
                v |= M64 ^ ((1 << width * 8) - 1)
            return k(v)
        near = [s for s in st.stores if self.overlap(s[1], s[0], s[3], addr, width, cls)]
        if near and near[-1][0] == width and near[-1][1] == addr and near[-1][4]:
            v = near[-1][2]
            if width >= 4 and kind != "wu":
                return v
        if c is not None and 0x10000000 <= c & M32 < 0x14000000:
            self.store(st, 0, addr, ZERO, "x", "read")
        return node("load", kind, N(addr), N(st.base), frozenset(N(s[-1]) for s in near))

    def store(self, st, width, addr, value, cls, what="write"):
        before = frozenset(N(s[-1]) for s in st.stores if self.overlap(s[1], s[0] or 4, s[3], addr, width or 4, cls))
        if width == 1 or width == 2:                            # only the low bits count
            value = low_bits(value, width * 8)
        n = node("store", what, width, N(addr), N(value), before)
        st.stores.append((width or 4, addr, value, cls, what == "write", n))

    # --- one instruction ---
    def step(self, side, st, i):
        w = side.words[i]
        regs = st.regs
        o, rs, rt, rd, sa, fn = w >> 26, w >> 21 & 31, w >> 16 & 31, w >> 11 & 31, w >> 6 & 31, w & 63
        imm = signed(w & 0xFFFF)

        def r(n):
            return ZERO if n == 0 else regs.get("r%d" % n, node("sym", "?r%d%s" % (n, side.name)))

        def f(n):
            return regs.get("f%d" % n, node("sym", "?f%d%s" % (n, side.name)))

        def setr(n, v):
            if n:
                regs["r%d" % n] = v
        if w == 0:
            return
        if o == 0 or o == 0x1C and fn in (0x18, 0x19, 0x1A, 0x1B, 0x10, 0x12, 0x11, 0x13, 0, 1, 0x20, 0x21):
            a, b = r(rs), r(rt)
            ca, cb = const(a), const(b)
            if o == 0x1C:
                bank = "" if fn < 2 else "1"
                fn = {0x20: 0x100, 0x21: 0x101, 0: 0x100, 1: 0x101}.get(fn, fn)
            else:
                bank = ""
            if fn == 0:                                         # sll
                if sa == 0:
                    setr(rd, b)
                else:
                    setr(rd, scale(b, 1 << sa))
            elif fn in (2, 3):
                if cb is not None:
                    v = cb & M32
                    setr(rd, k(sext(v >> sa if fn == 2 else (v - (1 << 32) if v >> 31 else v) >> sa)))
                else:
                    setr(rd, node("srl" if fn == 2 else "sra", N(b), sa) if sa else b)
            elif fn in (4, 6, 7, 0x14, 0x16, 0x17):
                name = {4: "sllv", 6: "srlv", 7: "srav", 0x14: "dsllv", 0x16: "dsrlv", 0x17: "dsrav"}[fn]
                if fn == 4 and ca is not None:
                    setr(rd, scale(b, 1 << (ca & 31)))
                else:
                    setr(rd, node(name, N(b), N(a)))
            elif fn in (0x0A, 0x0B):                            # movz, movn
                n, p = equal(b, ZERO)
                setr(rd, choose((n, p == (fn == 0x0A)), a, r(rd)))
            elif fn in (0x10, 0x12):
                setr(rd, regs.get(("hi" if fn == 0x10 else "lo") + bank, ZERO))
            elif fn in (0x11, 0x13):
                regs[("hi" if fn == 0x11 else "lo") + bank] = a
            elif fn in (0x18, 0x19):
                if ca is not None or cb is not None:
                    low = scale(b, ca) if ca is not None else scale(a, cb)
                else:
                    low = product(a, b)
                regs["lo" + bank] = low
                regs["hi" + bank] = commute("mulhi" if fn == 0x18 else "mulhiu", a, b)
                setr(rd, low)
            elif fn in (0x1A, 0x1B):
                u = "" if fn == 0x1A else "u"
                regs["lo" + bank], regs["hi" + bank] = node("div" + u, N(a), N(b)), node("rem" + u, N(a), N(b))
            elif fn in (0x100, 0x101):
                low = add(regs["lo" + bank], product(a, b))
                regs["hi" + bank] = node("maddhi", fn, N(regs["hi" + bank]), N(regs["lo" + bank]), N(min(a, b)), N(max(a, b)))
                regs["lo" + bank] = low
                setr(rd, low)
            elif fn in (0x20, 0x21, 0x22, 0x23):
                setr(rd, add(a, b, 1 if fn < 0x22 else -1))
            elif fn in (0x24, 0x25, 0x26, 0x27):
                name = {0x24: "and", 0x25: "or", 0x26: "xor", 0x27: "nor"}[fn]
                setr(rd, logic(name, a, b))
            elif fn in (0x2A, 0x2B):
                setr(rd, truth(less(a, b, fn == 0x2B)))
            elif fn in (0x2C, 0x2D, 0x2E, 0x2F):
                if fn < 0x2E and (a == ZERO or b == ZERO):
                    setr(rd, a if b == ZERO else b)
                elif ca is not None and cb is not None:
                    setr(rd, k(ca + cb if fn < 0x2E else ca - cb))
                elif fn < 0x2E:
                    setr(rd, commute("dadd", a, b))
                else:
                    setr(rd, node("dsub", N(a), N(b)))
            elif fn in (0x38, 0x3A, 0x3B, 0x3C, 0x3E, 0x3F):
                shift = sa + (32 if fn >= 0x3C else 0)
                kind = fn & 3
                if cb is not None:
                    v = cb - (1 << 64) if kind == 3 and cb >> 63 else cb
                    setr(rd, k(v << shift if kind == 0 else v >> shift))
                else:
                    t = NODES[b]
                    if kind == 2 and t[0] == "dsll" and t[2] == shift:
                        setr(rd, logic("and", int(t[1]), k(M64 >> shift)))
                    elif kind == 3 and t[0] == "dsll" and t[2] == shift == 32:      # a 32-bit value extended: it is already
                        setr(rd, int(t[1]))
                    else:
                        setr(rd, node({0: "dsll", 2: "dsrl", 3: "dsra"}[kind], N(b), shift))
            elif fn == 0x0D:
                if w >> 6 != 7 and (w >> 16) != 7:
                    self.store(st, 0, ZERO, k(w), "x", "break")
            elif fn == 0x0F:
                self.store(st, 0, k(0x10000000), ZERO, "x", "sync")
            elif fn in (0x28, 0x29):
                if fn == 0x28:
                    setr(rd, regs.get("sa", ZERO))
                else:
                    regs["sa"] = a
            elif fn == 0x0C:
                self.store(st, 0, k(0x10000000), node("syscall", N(r(3)), N(r(4)), N(r(5)), N(r(6)), N(r(7))), "x", "syscall")
                st.regs["r2"] = node("syscallret", N(st.stores[-1][-1]))
            elif 0x30 <= fn <= 0x36:
                pass                                            # traps
            else:
                raise Differs("unknown instruction %08X" % w)
        elif o == 1 and rs is not None and rt in (0x18, 0x19):
            regs["sa"] = node("mtsa", rt, N(r(rs)), imm)
        elif o in (8, 9):
            if i in side.gp:
                setr(rt, k(side.gp[i]))
            elif i in side.low:
                low = side.low[i]
                setr(rt, add(r(rs), k(sext(signed(low & 0xFFFF)))))
            elif rs == SP and rt != SP:
                setr(rt, side.place(imm))
            else:
                setr(rt, add(r(rs), k(sext(imm))))
        elif o in (0x18, 0x19):
            a = r(rs)
            setr(rt, k(const(a) + imm) if const(a) is not None else side.place(imm) if rs == SP else
                 a if imm == 0 else node("dadd", N(a), N(k(sext(imm)))))
        elif o in (0x0A, 0x0B):
            setr(rt, truth(less(r(rs), k(sext(imm)), o == 0x0B)))
        elif o in (0x0C, 0x0D, 0x0E):
            v = w & 0xFFFF
            if i in side.low:
                v = side.low[i] & 0xFFFF
            setr(rt, logic({0x0C: "and", 0x0D: "or", 0x0E: "xor"}[o], r(rs), k(v)))
        elif o == 0x0F:
            if i in side.high:
                setr(rt, k(sext((side.high[i] + 0x8000) & 0xFFFF0000)))
            else:
                setr(rt, k(sext((w & 0xFFFF) << 16)))
        elif o in LOADS or o in STORES:
            kind, width = WIDTHS[o]
            if rs == SP and imm in side.private:
                if o in STORES:
                    st.cells[imm] = (width, f(rt) if o == 0x39 else r(rt) if o != 0x3E else self.vector(regs, rt))
                else:
                    have = st.cells.get(imm)
                    v = have[1] if have and have[0] == width else node("sym", "slot %x of %s" % (imm, side.name))
                    if have and have[0] != width:
                        v = node("cut", kind, N(have[1]))
                    if o == 0x31:
                        regs["f%d" % rt] = v
                    else:
                        setr(rt, v)
                return
            if i in side.gp:
                addr = k(side.gp[i])
            elif rs == SP:
                addr = side.place(imm)
            else:
                addr = add(r(rs), k(sext(signed(side.low[i] & 0xFFFF) if i in side.low else imm)))
            cls = "f" if o in (0x31, 0x39) else "x" if width != 4 or o == 0x2B and rt == 0 else "i"
            if o in STORES:
                v = f(rt) if o == 0x39 else self.vector(regs, rt) if o == 0x3E else r(rt)
                self.store(st, width, addr, v, cls)
            else:
                v = self.load(st, kind, width, addr, cls)
                if o == 0x31:
                    regs["f%d" % rt] = v
                elif o == 0x36:
                    regs["v%d" % rt] = v
                else:
                    setr(rt, v)
        elif o in PARTS:
            name = PARTS[o]
            addr = add(r(rs), k(sext(signed(side.low[i] & 0xFFFF) if i in side.low else imm))) if rs != SP else side.place(imm)
            size = 8 if "d" in name else 4
            start = add(addr, k(sext(-(size - 1)))) if name.endswith("l") else addr
            if o in (0x22, 0x26, 0x1A, 0x1B):
                near = frozenset(N(s[-1]) for s in st.stores if self.overlap(s[1], s[0], s[3], start, size, "x"))
                part = node("load", name, N(start), N(st.base), near)
                old = NODES[r(rt)]
                pair = {"lwl": "lwr", "lwr": "lwl", "ldl": "ldr", "ldr": "ldl"}[name]
                if old[0] == "half" and NODES[old[1]][1] == pair and NODES[old[1]][2:] == NODES[part][2:]:
                    setr(rt, node("load", "ud" if size == 8 else "uw", N(start), N(st.base), near))
                else:
                    setr(rt, node("half", N(part), N(r(rt))))
            else:
                pair = {"swl": "swr", "swr": "swl", "sdl": "sdr", "sdr": "sdl"}[name]
                for q, old in enumerate(st.stores):
                    if NODES[old[-1]][1] == pair and old[1] == start and old[2] == r(rt) and \
                            not any(self.overlap(s[1], s[0], s[3], start, size, "x") for s in st.stores[q + 1:]):
                        del st.stores[q]                        # both halves: one unaligned store
                        name = "write"
                        break
                self.store(st, size, start, r(rt), "x", name)
        elif o == 0x11:
            self.float(side, st, w, rs, rt, rd, sa, fn, r, f, setr)
        elif o == 0x12:
            self.vu(st, w, rs, rt, rd, fn, r, setr)
        elif o == 0x1C:
            if fn in (0x30, 0x31):
                raise Differs("pmfhl")
            args = [N(r(rs)), N(r(rt))]
            if fn == 9 and sa in (8, 9):
                args += [N(regs.get("hi" if sa == 8 else "lo", ZERO)), N(regs.get("hi1" if sa == 8 else "lo1", ZERO))]
            if fn == 0x29 and sa == 0x12 and rs == 0 or fn == 0x29 and sa == 0x12 and rt == 0:      # por with 0: a move
                setr(rd, r(rt) if rs == 0 else r(rs))
            else:
                setr(rd, node("mmi", fn, sa, *args))
        elif o == 0x2F:
            self.store(st, 0, k(0x10000000), node("cache", rt, N(add(r(rs), k(sext(imm))))), "x", "cache")
        elif o == 0x33:
            pass
        elif o == 0x10:
            if rs == 0:
                setr(rt, node("mfc0", rd, N(st.memory())))
            else:
                self.store(st, 0, k(0x10000000), node("cop0", w & ~(31 << 16), N(r(rt))), "x", "cop0")
        else:
            raise Differs("unknown instruction %08X" % w)

    def vector(self, regs, n):
        return regs.get("v%d" % n, node("sym", "vf%d" % n)) if n else node("sym", "vf0")

    def float(self, side, st, w, fmt, ft, fs, fd, fn, r, f, setr):
        regs = st.regs
        if fmt == 0:
            setr(ft, f(fs))
        elif fmt == 4:
            regs["f%d" % fs] = r(ft)
        elif fmt in (2, 6):
            if fmt == 2:
                setr(ft, node("cfc1", fs, N(regs.get("fcc", ZERO))))
        elif fmt == 0x14:                                       # cvt.s.w
            regs["f%d" % fd] = node("int2float", N(f(fs)))
        elif fmt == 0x10:
            a, b, acc = f(fs), f(ft), regs.get("acc", ZERO)
            c = lambda n: node("fmul", N(min(a, b)), N(max(a, b)))
            put = lambda v: regs.__setitem__("f%d" % fd, v)
            if fn == 0:
                put(commute("fadd", a, b))
            elif fn == 1:
                put(node("fsub", N(a), N(b)))
            elif fn == 2:
                put(c(0))
            elif fn == 3:
                put(node("fdiv", N(a), N(b)))
            elif fn == 4:
                put(node("fsqrt", N(b)))
            elif fn == 0x16:
                put(node("frsqrt", N(a), N(b)))
            elif fn == 5:
                put(node("fabs", N(a)) if const(a) is None else k(sext(const(a) & 0x7FFFFFFF)))
            elif fn == 6:
                put(a)
            elif fn == 7:
                t = NODES[a]
                put(k(sext(const(a) ^ 0x80000000)) if const(a) is not None else int(t[1]) if t[0] == "fneg" else node("fneg", N(a)))
            elif fn == 0x24:
                put(node("float2int", N(a)))
            elif fn == 0x18:
                regs["acc"] = commute("fadd", a, b)
            elif fn == 0x19:
                regs["acc"] = node("fsub", N(a), N(b))
            elif fn == 0x1A:
                regs["acc"] = c(0)
            elif fn in (0x1C, 0x1E):
                v = node("fmadd", N(acc), N(c(0)))
                if fn == 0x1C:
                    put(v)
                else:
                    regs["acc"] = v
            elif fn in (0x1D, 0x1F):
                v = node("fmsub", N(acc), N(c(0)))
                if fn == 0x1D:
                    put(v)
                else:
                    regs["acc"] = v
            elif fn in (0x28, 0x29):
                put(commute("fmax" if fn == 0x28 else "fmin", a, b))
            elif fn == 0x32:
                regs["fcc"] = truth((commute("feq", a, b), True))
            elif fn == 0x34:
                regs["fcc"] = truth((node("flt", N(a), N(b)), True))
            elif fn == 0x36:
                regs["fcc"] = truth((node("flt", N(b), N(a)), False))
            elif fn == 0x30:
                regs["fcc"] = ZERO
            else:
                raise Differs("unknown float instruction %08X" % w)
        else:
            raise Differs("unknown float instruction %08X" % w)

    def vu(self, st, w, rs, rt, rd, fn, r, setr):
        """VU0 in macro mode, by its registers (vf by whole registers)"""
        regs = st.regs
        ft, fs, fd, dest = w >> 16 & 31, w >> 11 & 31, w >> 6 & 31, w >> 21 & 15
        v = lambda n: N(self.vector(regs, n))
        other = N(regs.get("vother", ZERO))                     # ACC, Q, I, the integer registers and flags as one
        if rs == 1:
            setr(rt, int(v(rd)))
        elif rs == 5:
            if rd:
                regs["v%d" % rd] = r(rt)
        elif rs == 2:
            setr(rt, node("cfc2", rd, other))
        elif rs == 6:
            regs["vother"] = node("ctc2", rd, N(r(rt)), other)
        elif rs >= 16 and fn < 0x30:
            # fd = fs op ft (or a part of ft, Q or I)
            flags = (w & ~((31 << 16) | (31 << 11) | (31 << 6)))
            uses = fn in (0x1C, 0x1D, 0x1E, 0x1F) or fn >= 0x20 and fn < 0x28 or fn in (0x29, 0x2D, 0x2E) or \
                8 <= fn <= 0x0F                                 # Q, I or ACC
            args = [v(fs)] + ([] if fn in (0x1C, 0x1E, 0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27, 0x1D, 0x1F) else [v(ft)])
            if uses:
                args.append(other)
            if dest != 15:
                args.append(v(fd))
            if fd:
                regs["v%d" % fd] = node("vu", flags, *args)
        elif rs >= 16 and fn >= 0x3C and ((w & 3) | (w >> 4 & 0x7C)) in (0x30, 0x31, 0x1D):       # vmove, vmr32, vabs
            flags = (w & ~((31 << 16) | (31 << 11)))
            args = [v(fs)] + ([v(ft)] if dest != 15 else [])
            if ft:
                regs["v%d" % ft] = node("vu", flags, *args)
        elif rs >= 16 and fn >= 0x3C and ((w & 3) | (w >> 4 & 0x7C)) in (0x2F, 0x3B):              # vnop, vwaitq
            pass
        elif rs >= 16 and fn >= 0x3C:
            code = (w & 3) | (w >> 4 & 0x7C)
            flags = (w & ~((31 << 16) | (31 << 11)))
            if code in range(0x30) or code in (0x38, 0x39, 0x3A):       # ACC or Q from fs, ft
                regs["vother"] = node("vuo", flags, v(fs), v(ft), other)
            else:
                regs["vother"] = node("vuo", w, *([other] + [v(n) for n in range(32)]))
        else:
            raise Differs("unknown VU0 instruction %08X" % w)

    # --- up to the next event ---
    def run(self, side, st, i):
        """Runs from instruction i to the next branch whose condition isn't known, call or return."""
        steps = 0
        while True:
            steps += 1
            if steps > 20000:
                raise Differs("endless")
            if not 0 <= i < len(side.words):
                return ("leave", i, st, i)
            w = side.words[i]
            o, rs, rt, fn = w >> 26, w >> 21 & 31, w >> 16 & 31, w & 63
            branch = None
            r = lambda n: ZERO if n == 0 else st.regs.get("r%d" % n, node("sym", "?r%d%s" % (n, side.name)))
            to = i + 1 + signed(w & 0xFFFF)
            likely = False
            if o in (4, 5, 0x14, 0x15):
                n, p = equal(r(rs), r(rt))
                branch, likely = (n, p == (o in (4, 0x14))), o >= 0x14
            elif o in (6, 7, 0x16, 0x17):
                n, p = less(r(rs), k(1))
                branch, likely = (n, p == (o in (6, 0x16))), o >= 0x14
            elif o == 1 and rt in (0, 1, 2, 3):
                n, p = less(r(rs), ZERO)
                branch, likely = (n, p == (rt in (0, 2))), rt >= 2
            elif o == 0x11 and rs == 8:
                n, p = equal(st.regs.get("fcc", ZERO), ZERO)
                branch, likely = (n, p == (rt in (0, 2))), rt >= 2
            elif o == 0x12 and rs == 8:
                raise Differs("bc2")
            if branch:
                n, p = branch
                c = const(n)
                if c is None:
                    c = st.facts.get(n)
                if c is not None:
                    taken = bool(c) == p
                    if taken or not likely:
                        self.step(side, st, i + 1)
                    i = to if taken else i + 2
                    continue
                yes, no = st.copy(), st
                self.step(side, yes, i + 1)
                if not likely:
                    self.step(side, no, i + 1)
                a, b = (to, yes), (i + 2, no)
                return ("branch", i, n, a if p else b, b if p else a)
            if o in (2, 3):
                target = side.calls.get(i, (w & 0x3FFFFFF) << 2)
                self.step(side, st, i + 1)
                if o == 2:
                    inside = target - side.base if isinstance(target, int) else -1
                    if 0 <= inside < len(side.words) * 4:
                        i = inside // 4
                        continue
                    return ("call", i, target, st, None)
                return ("call", i, target, st, i + 2)
            if o == 0 and fn == 9:
                target = r(rs)
                self.step(side, st, i + 1)
                return ("jalr", i, target, st, i + 2)
            if o == 0 and fn == 8:
                target = r(rs)
                self.step(side, st, i + 1)
                if rs == RA:
                    return ("return", i, st)
                return ("switch", i, target, st)
            self.step(side, st, i)
            i += 1

    # --- both ---
    def note(self, key, i, j, text):
        self.problems.setdefault(key, []).append((self.sides["R"].at(i), self.sides["O"].at(j), text))

    def memories(self, key, i, j, a, b):
        x, y = {s[-1]: s for s in a.stores}, {s[-1]: s for s in b.stores}
        if a.base != b.base:
            self.note(key, i, j, "stores before this point differed already")
            return False
        if x.keys() == y.keys():
            return True
        text = lambda s: "%s%d [%s] = %s%s" % ("" if s[4] else "(other) ", s[0] * 8, show(s[1]), show(s[2]),
                                                " after %d" % len(NODES[s[-1]][5]) if NODES[s[-1]][5] else "")
        self.pair_stores(x, y)
        self.note(key, i, j, "stores differ: retail " + "; ".join(text(x[s]) for s in x if s not in y) + " | ours " +
                  "; ".join(text(y[s]) for s in y if s not in x))
        return False

    def pair_stores(self, x, y):
        """Stores of the same value at two places in the frame"""
        for m in x.values():
            for n in y.values():
                if m[-1] not in y and n[-1] not in x and m[2] == n[2] and m[0] == n[0]:
                    self.suggest(m[1], n[1])

    def suggest(self, x, y):
        """Two places in the frame that seem to be the same local"""
        s, t = NODES[x], NODES[y]
        if x != y and {s[0], t[0]} <= {"sum"} and s[2] == t[2] == ((N(FRAME), 1),) or x != y and FRAME in (x, y) and \
                {FRAME} >= {int(a) for a, _ in poly(x)[1]} | {int(a) for a, _ in poly(y)[1]} and poly(x)[1] and poly(y)[1]:
            self.pairs_of_slots.setdefault(poly(y)[0], poly(x)[0])

    def apart(self, x, y):
        """The innermost place where two expressions differ, for the message; looks for slots on the way"""
        while x != y:
            self.suggest(x, y)
            s, t = NODES[x], NODES[y]
            if s[0] != t[0] or len(s) != len(t) or s[0] in ("k", "sym", "phi"):
                break
            if s[0] == "sum":
                (c, a), (d, b) = s[1:], t[1:]
                a, b = [i for i in a if i not in b], [i for i in b if i not in a]
                if c != d or len(a) != 1 or len(b) != 1 or a[0][1] != b[0][1]:
                    break
                x, y = int(a[0][0]), int(b[0][0])
                continue
            differ = [(a, b) for a, b in zip(s[1:], t[1:]) if a != b]
            plain = [(a, b) for a, b in differ if isinstance(a, N)]
            if plain:
                x, y = map(int, plain[0])
            elif differ and isinstance(differ[0][0], frozenset):
                a, b = differ[0]
                text = lambda q: ", ".join("[%s]=%s" % (show(NODES[n][3], 4), show(NODES[n][4], 3)) for n in list(q)[:4]) or "nothing"
                return "%s read after the store of %s | ours after %s" % (show(x, 4), text(a - b), text(b - a))
            else:
                break
        return "%s | ours %s" % (show(x, 6), show(y, 6))

    def arguments(self, key, i, j, target, a, b):
        hard, soft = reads(self.retail, target) if isinstance(target, int) else (set(), set(ARGS))
        for reg in ARGS:
            x, y = a.regs.get(reg), b.regs.get(reg)
            if x == y or not known(x) and not known(y):
                continue
            if reg in hard:
                self.note(key, i, j, "argument %s: retail %s" % (reg, self.apart(x, y)))
            elif reg in soft and known(x):
                self.note(key, i, j, "perhaps argument %s: retail %s" % (reg, self.apart(x, y)))

    def check(self):
        R, O = self.sides["R"], self.sides["O"]
        states, todo = {}, []

        def start(side):
            regs = {"r%d" % i: node("sym", "r%d" % i) for i in range(1, 32)}
            regs.update({"f%d" % i: node("sym", "f%d" % i) for i in range(32)})
            regs.update({x: node("sym", x) for x in ("hi", "lo", "hi1", "lo1", "acc", "fcc", "sa", "vother")})
            regs["r29"] = make(side.frame, [(FRAME, 1)])
            regs["r28"] = k(GP)
            return State(regs, {}, node("sym", "memory"), [])

        def enter(p, a, b):
            """Joins the states that reach the pair of places p; queues it if it knows less than before."""
            new = {}
            for name, st in (("R", a), ("O", b)):
                for loc, v in st.regs.items():
                    new[name, loc] = v
                for loc, (width, v) in st.cells.items():
                    new[name, "cell", loc, width] = v
                new[name, "mem"] = st.memory()
            if a.stores and b.stores and new["R", "mem"] != new["O", "mem"]:
                self.pair_stores({q[-1]: q for q in a.stores}, {q[-1]: q for q in b.stores})
            known_facts = {f: v for f, v in a.facts.items() if b.facts.get(f) == v and p not in OWNERS[f]}
            old = states.get(p)
            if old is None:
                final = {}
                groups = {}
                for loc, v in new.items():
                    if p in OWNERS[v]:
                        v = groups.setdefault(v, node("phi", p, name_of(v, loc)))
                    final[loc] = v
            else:
                known_facts = {f: v for f, v in old[2].items() if known_facts.get(f) == v}
                facts_before = old[2]
                old = old[0]
                groups, final, related = {}, {}, []
                for loc in old:
                    if loc not in new:
                        continue
                    x, y = old[loc], new[loc]
                    own = NODES[x][0] == "phi" and NODES[x][1] == p
                    if NODES[x][0] == "sum" and p in OWNERS[x]:
                        related.append((loc, x, y))
                    elif x == y and (own or p not in OWNERS[y]):
                        final[loc] = x
                    else:
                        groups.setdefault((x, y), []).append(loc)
                taken = set(final.values())
                # What was a sum with symbols of this place, like 4 * i + a: is it still, with the new i?
                fresh = {}
                for (x, y), locs in groups.items():
                    if NODES[x][0] == "phi" and NODES[x][1] == p:
                        fresh.setdefault(x, set()).add(y)
                for loc, x in list(final.items()):
                    fresh.setdefault(x, set()).add(x)
                kept = []
                for loc, x, y in related:
                    c, terms = poly(x)
                    total, good = make(c, [(t, f) for t, f in terms if p not in OWNERS[t]]), True
                    for t, f in terms:
                        if p in OWNERS[t]:
                            if len(fresh.get(int(t), ())) == 1:
                                total = add(total, scale(next(iter(fresh[int(t)])), f))
                            else:
                                good = False
                    if good and total == y:
                        final[loc] = x
                        kept.append(x)
                    else:
                        groups.setdefault((x, y), []).append(loc)
                bases = []
                def step_of(pair):
                    d = const(add(pair[1], pair[0], -1))
                    d = None if d is None else (d & M32) - (1 << 32) if d >> 31 & 1 else d & M32
                    return (abs(d), d) if d else (1 << 33, 0)
                for (x, y), locs in sorted(groups.items(), key=lambda g: (step_of(g[0]), g[0])):
                    size, step = step_of((x, y))
                    if step and not (NODES[x][0] == "phi" and NODES[x][1] == p):
                        base = next((b for b in bases if step % b[3] == 0), None)
                        if base:
                            factor = step // base[3]
                            rest = add(x, scale(base[0], factor), -1)
                            if rest == add(y, scale(base[1], factor), -1) and p not in OWNERS[rest]:
                                for loc in locs:
                                    final[loc] = add(rest, scale(base[2], factor))
                                continue
                    if NODES[x][0] == "phi" and NODES[x][1] == p and x not in taken:
                        v = x
                    else:
                        n = 0
                        while True:
                            v = node("phi", p, (name_of(y, locs[0]) if not known(x) else "~".join(map(str, locs[0]))) + "'" * n)
                            if v not in taken:
                                break
                            n += 1
                    taken.add(v)
                    if step:
                        bases.append((x, y, v, step))
                    for loc in locs:
                        final[loc] = v
                if final == old and known_facts == facts_before:
                    return
            pair = []
            for name, st in (("R", a), ("O", b)):
                regs = {loc[1]: v for loc, v in final.items() if loc[0] == name and len(loc) == 2 and loc[1] != "mem"}
                cells = {loc[2]: (loc[3], v) for loc, v in final.items() if loc[0] == name and len(loc) == 4}
                m = final[name, "mem"]
                if NODES[m][0] == "phi":
                    pair.append(State(regs, cells, m, [], known_facts))
                else:
                    pair.append(State(regs, cells, st.base, list(st.stores), known_facts))
            states[p] = final, pair, known_facts
            if p not in todo:
                todo.append(p)

        enter((0, 0), start(R), start(O))
        rounds = 0
        while todo:
            rounds += 1
            if rounds > 30000:
                self.note("rounds", 0, 0, "no end")
                break
            p = todo.pop()
            a, b = (s.copy() for s in states[p][1])
            self.problems.pop(p, None)
            try:
                x, y = self.run(R, a, p[0]), self.run(O, b, p[1])
            except Differs as e:
                self.note(p, p[0], p[1], str(e))
                continue
            i, j = x[1], y[1]
            if x[0] != y[0]:
                what = lambda e: e[0] + (" on " + show(e[2]) if e[0] == "branch" else " " + label(e[2]) if e[0] in ("call", "jalr") else "")
                self.note(p, i, j, "retail has a %s, ours a %s" % (what(x), what(y)))
                continue
            if x[0] == "branch":
                if x[2] != y[2]:
                    self.note(p, i, j, "condition: retail %s" % self.apart(x[2], y[2]))
                    if "--on" not in sys.argv:                  # what follows is only compared when asked for
                        continue
                for ((to, s), (at, t)), fact in (((x[3], y[3]), True), ((x[4], y[4]), False)):
                    s.facts[x[2]] = t.facts[x[2]] = fact
                    enter((to, at), s, t)
            elif x[0] in ("call", "jalr"):
                a, b = x[3], y[3]
                self.memories(p, i, j, a, b)
                if not same_target(x[2], y[2], R, O):
                    self.note(p, i, j, "calls %s, ours %s" % (label(x[2]), label(y[2])))
                self.arguments(p, i, j, x[2] if x[0] == "call" else None, a, b)
                if (x[4] is None) != (y[4] is None):
                    if self.epilogue(p, i, j, x, y):
                        continue
                    self.note(p, i, j, "only one leaves the function with this call")
                    continue
                if x[4] is None:
                    continue
                q = x[4], y[4]
                base = node("phi", q, "mem")
                for name, st in (("R", a), ("O", b)):
                    for reg in CALLER_SAVED:
                        st.regs[reg] = node("phi", q, reg if reg in ("r2", "r3", "f0", "f1") else "junk %s %s" % (name, reg))
                    for v in [v for v in st.regs if v.startswith("v")]:
                        st.regs[v] = node("phi", q, v)
                    st.base, st.stores = base, []
                enter_after_call(states, enter, q, a, b)
            elif x[0] == "return":
                a, b = x[2], y[2]
                for st in (a, b):                               # the frame is gone after this
                    st.stores = [q for q in st.stores if poly(q[1])[1] != ((N(FRAME), 1),) or poly(q[1])[0] >= R.frame]
                self.memories(p, i, j, a, b)
                for reg in self.results:
                    if a.regs[reg] != b.regs[reg] and (known(a.regs[reg]) or known(b.regs[reg])):
                        self.note(p, i, j, "%s at the end: retail %s" % (reg, self.apart(a.regs[reg], b.regs[reg])))
                for name, st in (("retail", a), ("ours", b)):
                    for reg in ["r%d" % n for n in SAVED] + ["f%d" % n for n in range(20, 32)]:
                        if st.regs[reg] != node("sym", reg) and reg != "r28":
                            self.note(p, i, j, "%s doesn't restore %s" % (name, reg))
            elif x[0] == "switch":
                a, b = x[3], y[3]
                if const(x[2]) is not None and NODES[y[2]][0] == "load" and const(NODES[y[2]][2]) is not None:
                    place = O.pointer(const(NODES[y[2]][2]))    # the case is known on this path
                    if place is not None:
                        enter(((const(x[2]) - R.base) // 4, place), a, b)
                        continue
                t, u = R.tables.get(i), O.tables.get(j)
                if t is None or u is None:
                    self.note(p, i, j, "a jump table that couldn't be read")
                    continue
                if t.low != u.low or len(t.targets) != len(u.targets):
                    self.note(p, i, j, "tables from %d with %d cases, ours from %d with %d" % (t.low, len(t.targets), u.low, len(u.targets)))
                if index(x[2]) != index(y[2]):
                    self.note(p, i, j, "switch on %s, ours on %s" % (show(x[2]), show(y[2])))
                elif not self.same_entry(R, O, t, u, x[2], y[2]):
                    self.note(p, i, j, "the entry is read from %s, ours from %s" % (show(x[2]), show(y[2])))
                for m, n in sorted(set(zip(t.targets, u.targets)), key=str):
                    if m is None or n is None:
                        self.note(p, i, j, "a case that leads nowhere")
                    else:
                        enter((m // 4, n // 4), a.copy(), b.copy())
            elif x[0] == "leave":
                self.note(p, i, j, "runs out of the function")
        self.pairs = len(states)
        self.reached = {side: set() for side in "RO"}
        return [q for key in sorted(self.problems, key=str) for q in self.problems[key]]

    def same_entry(self, R, O, t, u, x, y):
        """Whether two jumps read a whole word, and in both tables the word for the same case"""
        a, b = NODES[x], NODES[y]
        if a[:2] != ("load", "w") or b[:2] != ("load", "w"):
            return False
        first = (poly(a[2])[0] & M32) + t.low * 4
        if not RODATA[0] <= first < RODATA[1]:
            return False
        there = int.from_bytes(retail_bytes(self.retail, first, 4), "little") - R.base
        here = O.pointer((poly(b[2])[0] & M32) + u.low * 4)
        return here is not None and (there, here * 4) in set(zip(t.targets, u.targets))

    def epilogue(self, key, i, j, x, y):
        """One version jumps to the function, the other calls it and returns: the rest must do nothing more."""
        name, side, to, st = ("retail", self.sides["R"], x[4], x[3]) if x[4] is not None else ("ours", self.sides["O"], y[4], y[3])
        other = y[3] if name == "retail" else x[3]
        st = st.copy()
        before = {r: v for r, v in st.regs.items()}
        for reg in CALLER_SAVED:
            st.regs[reg] = node("sym", "after the call " + reg)
        st.stores = []
        e = self.run(side, st, to)
        if e[0] != "return" or st.stores:
            self.note(key, i, j, "%s does more after this call, the other version leaves with it" % name)
            return True
        for reg in self.results:
            if st.regs[reg] != node("sym", "after the call " + reg):
                self.note(key, i, j, "%s gives another result than that of this call" % name)
        for regs in (st.regs, other.regs):
            for reg in ["r%d" % n for n in SAVED] + ["f%d" % n for n in range(20, 32)]:
                if regs[reg] != node("sym", reg) and reg != "r28":
                    self.note(key, i, j, "%s isn't restored" % reg)
        return True


def enter_after_call(states, enter, q, a, b):
    """What a call leaves behind has the symbols of the place after it, so a second call there means new values."""
    enter(q, a, b)


def name_of(v, loc):
    """The name of a new symbol: what a call left behind stays recognisable"""
    return ("" if known(v) else "junk ") + "~".join(map(str, loc))


def index(n):
    """The case index of a jump through a table: what is left of the address without the table"""
    t = NODES[n]
    if t[0] != "load":
        return n
    return NODES[t[2]][2] if NODES[t[2]][0] == "sum" else n


def known(n):
    """Whether it is something the function made or was given, not what a call left in a register"""
    t = NODES[n]
    return not (t[0] == "phi" and t[2].startswith("junk") or t[0] == "sym")


def label(t):
    return "0x%08X" % t if isinstance(t, int) and t >= 0x100000 else str(t) if not isinstance(t, int) else show(t)


def same_target(a, b, R, O):
    if a == b or (a, b) == (R.base, O.base):
        return True
    if isinstance(a, int) and isinstance(b, int):
        group = match_rules._linkonce_group(a)
        return group is not None and b in group
    return False


def low_bits(n, bits):
    while True:
        t = NODES[n]
        if t[0] == "k":
            return k(t[1] & ((1 << bits) - 1))
        if t[0] == "and" and const(t[2]) is not None and const(t[2]) & ((1 << bits) - 1) == (1 << bits) - 1:
            n = int(t[1])
            continue
        if t[0] == "sum":
            m = (1 << bits) - 1
            return make(t[1] & m, [(a, f) for a, f in t[2]]) if t[1] & m != t[1] else n
        return n


def choose(cond, a, b):
    n, p = cond
    if const(n) is not None:
        return a if bool(const(n)) == p else b
    if a == b:
        return a
    if {const(a), const(b)} == {0, 1}:
        return truth(cond, const(a) == 1)
    return node("choose", N(n), N(a if p else b), N(b if p else a))


def logic(name, a, b):
    ca, cb = const(a), const(b)
    if ca is not None and cb is not None:
        return k({"and": ca & cb, "or": ca | cb, "xor": ca ^ cb, "nor": ~(ca | cb)}[name])
    if ca is not None:
        a, b, ca, cb = b, a, cb, ca
    if cb == 0 and name in ("or", "xor"):
        return a
    if cb == 0 and name == "and":
        return ZERO
    t = NODES[a]
    if name == "xor" and cb == 1 and t[0] == "bool":
        return node("bool", t[1], not t[2])
    if name == "and" and cb is not None and t[0] == "bool" and cb & 1:
        return a
    if a == b and name in ("and", "or"):
        return a
    if name == "or" and cb is not None and 0 < cb < 16 and poly(a)[1] == ((N(FRAME), 1),) and not poly(a)[0] & cb:
        return add(a, b)                                        # the frame is aligned to 16
    if cb is not None:                                          # the constant last, constants of one kind joined
        if t[0] == name and name in ("and", "or", "xor") and const(t[2]) is not None:
            return logic(name, int(t[1]), logic(name, int(t[2]), b))
        return node(name, N(a), N(b))
    if name in ("or", "and", "xor"):
        parts = set()
        for x in (a, b):
            t = NODES[x]
            parts |= set(t[1]) if t[0] == name + "s" else {N(x)}
        if name != "xor":
            return node(name + "s", frozenset(parts)) if len(parts) > 2 else node(name, *sorted(parts))
    return node(name, N(min(a, b)), N(max(a, b)))


# --- which argument registers a function of retail reads ---
READS = {}


def uses(w):
    """(registers read, registers written) of one instruction, of the general and float ones"""
    o, rs, rt, rd, fn = w >> 26, w >> 21 & 31, w >> 16 & 31, w >> 11 & 31, w & 63
    fs, fd = rd, w >> 6 & 31
    g = lambda *n: {"r%d" % x for x in n if x}
    if w == 0:
        return set(), set()
    if o == 0:
        return (g(rt) if fn < 4 or fn >= 0x38 else g(rs, rt)), (g(rd) if fn not in (8, 0x0C, 0x0D, 0x11, 0x13) else set())
    if o == 0x1C:
        return g(rs, rt), g(rd)
    if o in (4, 5, 0x14, 0x15):
        return g(rs, rt), set()
    if o in (1, 6, 7, 0x16, 0x17):
        return g(rs), set()
    if o in (2, 3):
        return set(), set()
    if 8 <= o <= 0x0F or o in (0x18, 0x19):
        return (g(rs) if o != 0x0F else set()), g(rt)
    if o in (0x22, 0x26, 0x1A, 0x1B):
        return g(rs, rt), g(rt)
    if o == 0x31:
        return g(rs), {"f%d" % rt}
    if o == 0x39:
        return g(rs) | {"f%d" % rt}, set()
    if o in (0x36, 0x3E, 0x2F, 0x33):
        return g(rs), set()
    if o in LOADS:
        return g(rs), g(rt)
    if o in STORES or o in (0x2A, 0x2E, 0x2C, 0x2D):
        return g(rs, rt), set()
    if o == 0x11:
        if rs == 0:
            return {"f%d" % fs}, g(rt)
        if rs == 4:
            return g(rt), {"f%d" % fs}
        if rs in (2, 6, 8):
            return set(), g(rt) if rs == 2 else set()
        if rs == 0x14 or fn in (5, 6, 7, 0x24):
            return {"f%d" % fs}, {"f%d" % fd}
        if fn == 4:
            return {"f%d" % rt}, {"f%d" % fd}
        return {"f%d" % fs, "f%d" % rt}, ({"f%d" % fd} if fn < 0x18 or fn in (0x1C, 0x1D, 0x28, 0x29) else set())
    if o == 0x12:
        return (g(rt), set()) if rs in (5, 6) else (set(), g(rt)) if rs in (1, 2) else (set(), set())
    return g(rs, rt), set()


def reads(retail, start, depth=0):
    """(argument registers the function reads for certain on some path, those that a call it makes through a pointer may read)"""
    if start in READS:
        return READS[start]
    READS[start] = set(), set()
    hard, soft, seen, todo = set(), set(), {}, [(start, frozenset(ARGS))]
    word = lambda a: struct.unpack_from("<I", retail, a - check_strings.FILE_DELTA)[0]
    count = 0
    while todo and count < 60000:
        at, live = todo.pop()
        while 0x100000 <= at < 0x31D000:
            count += 1
            if at in seen and live <= seen[at]:
                break
            seen[at] = seen.get(at, frozenset()) | live
            live = seen[at]
            w = word(at)
            o, fn = w >> 26, w & 63

            def one(w, live):
                use, put = uses(w)
                hard.update(use & live)
                return live - put
            jump = o in (1, 2, 3, 4, 5, 6, 7, 0x14, 0x15, 0x16, 0x17) and not (o == 1 and (w >> 16 & 31) > 3) or \
                o in (0x11, 0x12) and (w >> 21 & 31) == 8 or o == 0 and fn in (8, 9)
            if not jump:
                live = one(w, live)
                at += 4
                continue
            use, _ = uses(w)
            hard.update(use & live)
            slot = one(word(at + 4), live)
            if o in (2, 3):
                target = (w & 0x3FFFFFF) << 2
                if o == 2:
                    at, live = target, slot
                    continue
                h, s = reads(retail, target, depth + 1) if depth < 12 else (set(), set())
                hard.update(h & slot)
                soft.update(s & slot)
                live, at = frozenset(), at + 8
                break
            if o == 0:
                if fn == 9:
                    soft.update(slot)
                break
            to = at + 4 + (signed(w & 0xFFFF) << 2)
            todo.append((to, slot))
            likely = o >= 0x14 and o < 0x18 or o in (1, 0x11, 0x12) and (w >> 16 & 31) in (2, 3)
            always = o == 4 and w >> 16 & 0x3FF == 0
            if always:
                break
            live = live if likely else slot
            at += 8
    READS[start] = frozenset(hard), frozenset(soft - hard)
    return READS[start]


# --- the two versions ---
def ours_of(unit, obj, name, retail, refs):
    """Side of the compiled function. refs: the addresses retail's function refers to"""
    start, size, section = next((v, z, s) for n, v, z, kind, s in obj.symbols if n == name and kind == 2 and z and 0 < s < 0xFF00)
    high, low, calls, unknown, gp = {}, {}, {}, set(), {}
    pending = {}
    entries = []
    for _, kind, _, _, off, length, _, target, _, _ in obj.headers:
        if kind == 9 and target == section:
            for p in range(off, off + length, 8):
                entries.append(struct.unpack_from("<II", obj.data, p))
    resolve = {}

    def address(symbol, value, w):
        # lwl, ldl, swl and sdl refer to the last byte of what they load
        last = {0x22: 3, 0x2A: 3, 0x1A: 7, 0x2C: 7}.get(w >> 26, 0)
        width = WIDTHS[w >> 26][1] if w >> 26 in WIDTHS else 8 if last == 7 or w >> 26 in (0x1B, 0x2D) else 4 if last else 0
        return target_of(symbol, value - last, width) + last

    def target_of(symbol, value, width):
        n, base, size_, kind, where = obj.symbols[symbol]
        if where == 0 or where >= 0xFF00:
            a = match_rules._call_address(n)
            if a is None:
                m = re.fullmatch(r"(?:D|lit|jtbl)_([0-9A-Fa-f]{8})", n)
                a = int(m.group(1), 16) if m else None
            if a is None:
                unknown.add(n)
                a = 0x60000000 + 0x10000 * symbol
            return a + value
        place = base + value
        key = where, place
        if key not in resolve:
            resolve[key] = own(obj, where, place, retail, refs, unknown, width)
        return resolve[key]
    waiting = {}
    for offset, info in entries:
        kind, symbol = info & 0xFF, info >> 8
        if not start <= offset < start + size and kind not in (5, 6):
            continue
        i = (offset - start) // 4
        w = obj.word(section, offset)
        if kind == 5:
            waiting.setdefault(symbol, []).append((i, w & 0xFFFF))
            pending[symbol] = w & 0xFFFF
        elif kind == 6:
            value = (pending.get(symbol, 0) << 16) + signed(w & 0xFFFF)
            for j, h in waiting.pop(symbol, []):
                if 0 <= j < size // 4:
                    high[j] = address(symbol, (h << 16) + signed(w & 0xFFFF), w)
            if 0 <= i < size // 4:
                low[i] = address(symbol, value, w)
        elif kind in (7, 8) and 0 <= i < size // 4:             # relative to $gp
            place = obj.relocations[section].get(offset)
            if place:
                _, where, at = place
                if (where, at) not in resolve:
                    resolve[where, at] = own(obj, where, at, retail, refs, unknown, WIDTHS.get(w >> 26, ("", 0))[1])
                gp[i] = resolve[where, at]
            else:
                gp[i] = address(symbol, signed(w & 0xFFFF), w)
        elif kind == 4:
            n, base, _, _, where = obj.symbols[symbol]
            if where == section and not n or n.startswith("."):
                t = base + ((w & 0x3FFFFFF) << 2)
                if start <= t < start + size:
                    calls[i] = 0x01000000 + t - start
                    continue
                n = next((m for m, v, _, kd, s in obj.symbols if kd == 2 and s == section and v == t), "?")
            a = match_rules._call_address(n)
            calls[i] = a if a is not None else n
    words = [obj.word(section, start + p) for p in range(0, size, 4)]
    function = obj.functions()[name]
    side = Side("ours", words, 0x01000000, high, low, calls, jump_tables(function)[0])
    side.unknown = unknown
    side.gp = gp

    def pointer(address):
        """The instruction that our jump table at a made-up address leads to"""
        t = obj.relocations.get((address & 0xFFFFFFFF) - 0x60000000 >> 20, {}).get(address & 0xFFFFF)
        return (t[2] - start) // 4 if t and t[1] == section else None
    side.pointer = pointer
    return side


def own(obj, section, place, retail, refs, unknown, width):
    """Retail's address for a place in our own data: by its name, or by what is there"""
    for n, value, size, kind, where in obj.symbols:
        if where == section and n and kind != 3 and value <= place < value + max(size, 1):
            a = match_rules._call_address(n)
            if a is not None:
                return a + place - value
    _, kind, flags, _, start, size, *_ = obj.headers[section]
    fake = 0x60000000 + section * 0x100000 + place
    pointers = obj.pointers.get(section, {})
    if kind == 8:
        unknown.add("%d+0x%X in .bss" % (section, place))
        return fake
    content = obj.data[start + place:start + size]
    text = c_string(content, 0, 4096)
    if place in pointers and obj.relocations.get(section, {}).get(place, (0, 0))[1] and \
            obj.headers[obj.relocations[section][place][1]][2] & 4 and obj.data and not text:
        t = obj.relocations[section][place]
        if not any(n and kd == 2 and (sec, v) == t[1:] for n, v, _, kd, sec in obj.symbols):
            return fake                                         # a jump table

    def alike(there):
        """How many bytes are the same, with pointers compared by what they lead to"""
        n = 0
        while n + 4 <= min(len(content), len(there)):
            if place + n in pointers:
                word = int.from_bytes(there[n:n + 4], "little")
                name, addend = pointers[place + n]
                t = obj.relocations.get(section, {}).get(place + n)
                if t is None:
                    a = match_rules._call_address(name)
                    a = a + addend if a is not None else None
                elif obj.headers[t[1]][2] & 4:
                    f = next((m for m, v, _, kd, sec in obj.symbols if kd == 2 and (sec, v) == t[1:]), None)
                    a = match_rules._call_address(f) if f else None
                else:
                    a = own(obj, t[1], t[2], retail, {word}, set(), 4)
                if a != word:
                    break
            elif content[n:n + 4] != there[n:n + 4]:
                break
            n += 4
        while n < min(len(content), len(there)) and place + n // 4 * 4 not in pointers and content[n] == there[n]:
            n += 1
        return n
    found = []
    text = text or None                                         # an empty text is told by what follows it
    for a in sorted(refs):
        if (RODATA[0] <= a < RODATA[1]) == bool(flags & 1):     # SHF_WRITE
            continue
        there = retail_bytes(retail, a, min(4096, check_strings.DATA[2] - a)) if a < check_strings.DATA[2] else None
        if there is None:
            continue
        if text is not None:
            if there.startswith(text + b"\0"):
                return a
        else:
            n = alike(there)
            if n >= max(width, 1):
                found.append((n, -a))
    if found:
        return -max(found)[1]
    unknown.add("%s+0x%X %r" % (section, place, content[:16]))
    return fake


def results_of(unit, name):
    """The registers that the function gives a result in, by its definition in the source"""
    title, _, rest = name.partition("__")
    if name.startswith("__") or name.startswith("_$_"):         # constructors, destructors and operators
        return ("r2",) if name.startswith("__") else ()
    for end in (".cpp", ".c"):
        path = os.path.join(ROOT, "src", unit + end)
        if os.path.exists(path):
            text = open(path, encoding="utf-8", errors="replace").read()
            found = set(re.findall(r"^(?:static |inline |extern \"C\" )*([A-Za-z_][\w \t]*?[\s*&]+)(?:\w+::)?%s\s*\(" % re.escape(title), text, re.M))
            kinds = {" ".join(t.split()) for t in found if "return" not in t}
            if kinds == {"void"}:
                return ()
            if kinds == {"float"}:
                return ("f0",)
            if kinds and "float" not in kinds:
                return ("r2",)
    return "r2", "f0"


def theirs_of(unit, name, retail):
    path = os.path.join(ROOT, "asm", "nonmatchings", unit, name + ".s")
    if not os.path.exists(path):
        return None, set()
    text = code_part(open(path, encoding="utf-8", errors="replace").read())
    found = ASM_WORD.findall(text)
    words = [struct.unpack("<I", bytes.fromhex(w))[0] for _, w in found]
    refs = {a for a in (check_strings.retail_address(line) for line in text.split("\n")) if a}
    f = retail_function(unit, name, retail)
    f.words = words
    return Side("retail", words, int(found[0][0], 16), tables=jump_tables(f)[0]), refs


def compare(unit, obj, name, retail):
    """(problems, notes)"""
    theirs, refs = theirs_of(unit, name, retail)
    if theirs is None:
        return ["no split file for retail's code"], []
    ours = ours_of(unit, obj, name, retail, refs)
    best = None
    for level in [a[8:] for a in sys.argv if a.startswith("--level=")] or LEVELS:
        problems, checker, slots = with_slots(ours, theirs, unit, name, retail, level)
        if best is None or len(problems) < len(best[0]):
            best = problems, [level] if level != "strict" and checker.used_types else [], slots, checker
        if not problems:
            break
    if len(sys.argv) > 2 and best[3].assumed and not any(a.startswith("--list") for a in sys.argv):
        print("    taken to be different places:")
        for pair in sorted({" | ".join(sorted(show(int(q), 3) for q in pair)) for pair in best[3].assumed}):
            print("      " + pair[:200])
    notes = best[1] + (["slots: " + ", ".join("0x%X is 0x%X" % (c, c + d) for c, d in sorted(best[2].items()) if d)] if best[2] else [])
    return best[0], notes + (["unknown: " + ", ".join(sorted(ours.unknown))] if ours.unknown else []) + \
        (["frame: retail 0x%X, ours 0x%X" % (theirs.frame, ours.frame)] if theirs.frame != ours.frame else [])


LEVELS = "strict", "types", "places"


def with_slots(ours, theirs, unit, name, retail, level):
    """Checks, and again with each pair of locals that the last try suggests, as long as that helps"""
    ours.slots = {}
    best = None
    for _ in range(60):
        c = Checker(ours, theirs, level)
        c.retail = retail
        c.results = results_of(unit, name)
        problems = c.check()
        if best is None or not problems or len(problems) <= len(best[0]) + 40:
            if best is None or len(problems) <= len(best[0]):
                best = problems, c, dict(ours.slots)
        if not problems:
            break
        fresh = {y: x - y for y, x in c.pairs_of_slots.items()}
        added = False
        for at, there in sorted(c.pairs_of_slots.items()):
            # `at` is where ours came out with the slots so far: back to our own offset
            for own_place in ours.offsets:
                if poly(ours.place(own_place))[0] == at and own_place not in ours.slots:
                    ours.slots[own_place] = there - own_place
                    added = True
                    break
            if added:
                break
        if not added:
            break
    ours.slots = best[2]
    images = {}
    for c in ours.offsets - ours.private:
        images.setdefault(poly(ours.place(c))[0] if c < ours.frame else ("caller", c), set()).add(c)
    if best[2] and any(len(v) > 1 for v in images.values()):
        best[0].append("two locals of ours have the same place in retail: " + str(sorted(map(sorted, (v for v in images.values() if len(v) > 1)))))
    return best


def functions_of(unit):
    """[(unit, function, whether it matches, percent)] of every function that is in both"""
    diff = check_strings.diff_unit(unit["name"])
    right = {s["name"]: s for s in diff["right"]["symbols"] if s.get("kind") == "SYMBOL_FUNCTION"}
    pairs = ((left, right.get(left["name"])) for left in diff["left"]["symbols"] if left.get("kind") == "SYMBOL_FUNCTION")
    return [(unit, left["name"], match_rules.compare(left, r, diff["right"]["symbols"])[0], left.get("match_percent") or 0.0)
            for left, r in pairs if r is not None and r.get("instructions")]


def partials(units):
    """functions_of all of them, unit by unit"""
    return [f for found in processes.results(functions_of, units) for f in found]


def spoiled(side, i):
    """[(what, word)]: wrong versions of instruction i"""
    w = side.words[i]
    o, rs, rt, rd, fn = w >> 26, w >> 21 & 31, w >> 16 & 31, w >> 11 & 31, w & 63
    if i in side.high or i in side.low or i in side.gp or i in side.calls:
        return []
    code = lambda n: w & 0x03FFFFFF | n << 26
    out = []
    if (o in LOADS or o in STORES) and rs != SP:
        out.append(("offset", w & 0xFFFF0000 | (w + WIDTHS[o][1]) & 0xFFFF))
        if o in (0x20, 0x21, 0x24, 0x25):
            out.append(("sign", code(o ^ 4)))
        if o in (0x23, 0x2B):
            out.append(("width", code(o - 2)))
        if o in STORES:
            out.append(("store left out", 0))
    if o == 9 and rs != SP and rt != SP and rt:
        out.append(("constant", w & 0xFFFF0000 | (w + 1) & 0xFFFF))
    if o == 0x0F:
        out.append(("constant", w ^ 0x10))
    if o in (0x0C, 0x0D, 0x0A, 0x0B):
        out.append(("constant", w ^ 2))
    if o in (4, 5, 6, 7, 0x14, 0x15) and not (o == 4 and rs == rt):
        out.append(("condition", code(o ^ 1)))
    if o == 1 and rt < 4:
        out.append(("condition", w ^ 1 << 16))
    if o == 0 and fn in (0x2A, 0x2B):
        out.append(("signedness", w ^ 1))
    if o == 0 and fn in (0x21, 0x23) and rs and rt:
        out.append(("operator", w ^ 2))
    if o == 0 and fn in (2, 3) and rd:
        out.append(("signedness", w ^ 1))
    if o == 0x11 and rs == 0x10 and fn in (0, 1, 2, 3):
        out.append(("operator", w ^ 1))
        if fn in (1, 3) and rt != rd:
            out.append(("operands", w & ~(31 << 16 | 31 << 11) | rd << 16 | rt << 11))
    return out


def selftest(chosen, retail):
    """Matching functions with one wrong instruction each: which ones aren't noticed"""
    import random
    draw = random.Random(next((int(a[11:]) for a in sys.argv if a.startswith("--selftest=")), 1))
    functions = []
    for unit in draw.sample(chosen, min(60, len(chosen))):
        functions += [(u, n) for u, n, matched, _ in partials([unit]) if matched]
    tried = missed = used = 0
    for unit, name in draw.sample(functions, min(400, len(functions))):
        try:
            theirs, refs = theirs_of(unit["name"], name, retail)
            if theirs is None or not 10 < len(theirs.words) < 400:
                continue
            ours = ours_of(unit["name"], Object(unit["base_path"]), name, retail, refs)
            if with_slots(ours, theirs, unit["name"], name, retail, "places")[0]:
                continue
        except Exception:
            continue
        used += 1
        right = list(ours.words)
        choices = [(i, what, w) for i in range(len(right)) for what, w in spoiled(ours, i)]
        for i, what, w in draw.sample(choices, min(6, len(choices))):
            ours.words[i] = w
            try:
                found = bool(with_slots(ours, theirs, unit["name"], name, retail, "places")[0])
            except Exception:
                found = True
            ours.words[i] = right[i]
            tried += 1
            if not found:
                missed += 1
                print("not noticed: %s %s +%X, %s" % (unit["name"], name, i * 4, what))
    print("%d wrong instructions in %d functions, %d not noticed" % (tried, used, missed))


def stops(problems):
    """What the list keeps of a function's differences: {retail's address: [kind]}. Our offsets move with every change, these don't"""
    found = {}
    for q in problems:
        place, kind = (0, q) if isinstance(q, str) else (q[0], q[2])
        kind = re.sub(r"[:,(\[].*", "", kind, flags=re.S).strip()
        found.setdefault(place, set()).add(re.sub(r"^perhaps argument (\w+)$", r"\1?", kind))
    return {a: sorted(k) for a, k in sorted(found.items())}


def stops_text(found):
    return "; ".join("%08X %s" % (a, ", ".join(k)) for a, k in found.items())


class List:
    """doc/partials_behaviour.md"""
    ROW = re.compile(r"\| (\S+) \| `([^`]+)` \| 0x([0-9A-F]{8}) \| ([\d.]+)% \|")
    STOP = re.compile(r"- `([^`]+)`: (.*)")

    def __init__(self):
        self.lines = open(LIST).read().split("\n")
        self.rows, self.places = {}, {}
        for line in self.lines:
            m, n = self.ROW.match(line), self.STOP.match(line)
            if m:
                self.rows[m.group(1), m.group(2)] = m.group(4)
            elif n:
                self.places[n.group(1)] = n.group(2)
        self.now, self.unread = {}, 0

    def compare(self, unit, name, percent, problems):
        """Prints what is another way than in the list"""
        now, title = stops_text(stops(problems)), "%s %s: " % (unit, name)
        self.now[unit, name] = "%.2f" % percent, now
        before = self.places.get(name, "")
        if (unit, name) not in self.rows:
            print("NEW     " + title + "%.2f%%, %s" % (percent, now or "the same"))
            self.unread += bool(now)
        elif before != now:
            old, new = (dict((w[:8], w[9:]) for w in t.split("; ") if w) for t in (before, now))
            more = ["now %s %s" % (a, k) for a, k in new.items() if old.get(a) != k]
            less = ["no longer %s %s" % (a, k) for a, k in old.items() if a not in new]
            print(("READ    " if more else "FEWER   ") + title + "; ".join(more + less))
            self.unread += bool(more)
        listed = self.rows.get((unit, name))
        if listed and listed != "%.2f" % percent:
            print("PERCENT " + title + "%s%% -> %.2f%%" % (listed, percent))

    def finish(self, units):
        for unit, name in self.rows:
            if unit in units and (unit, name) not in self.now:
                print("GONE    %s %s: matches now, or has another name or unit" % (unit, name))
        print("%d in the list, %d compared, %d to read" % (len(self.rows), len(self.now), self.unread))

    def write(self):
        places = {**self.places, **{name: text for (_, name), (_, text) in self.now.items()}}
        out = []
        for line in self.lines:
            m = self.ROW.match(line)
            if m and m.groups()[:2] in self.now:
                line = line.replace("| %s%% |" % m.group(4), "| %s%% |" % self.now[m.groups()[:2]][0], 1)
            if not self.STOP.match(line):
                out.append(line)
            if line == PLACES:
                out += ["- `%s`: %s" % (name, places[name]) for _, name in {**self.rows, **self.now} if places.get(name)]
        with open(LIST, "w") as f:
            f.write("\n".join(out))


LIST = "doc/partials_behaviour.md"
PLACES = "<!-- written by tools/partials_check.py --list=write -->"


def main():
    os.chdir(ROOT)
    args = [a for a in sys.argv[1:] if not a.startswith("--")]
    units = {u["name"]: u for u in match_rules.buildable(json.load(open("objdiff.json"))["units"]) if "base_path" in u}
    retail = open(ELF, "rb").read()
    limit = 12 if len(args) < 2 else 200
    chosen = [units[args[0]]] if args else list(units.values())
    chosen = [u for u in chosen if os.path.exists(u["base_path"])]
    if any(a.startswith("--selftest") for a in sys.argv):
        return selftest(chosen, retail)
    total = same = 0
    known = List() if any(a.startswith("--list") for a in sys.argv) else None
    shared = len(NODES)     # the constants of this file

    def compared(function):
        """(what compare prints, problems, notes)"""
        unit, name, _, _ = function
        forget(shared)
        with contextlib.redirect_stdout(io.StringIO()) as printed:
            try:
                found = compare(unit["name"], Object(unit["base_path"]), name, retail)
            except Exception as e:
                if "--trace" in sys.argv:
                    raise
                found = ["%s: %s" % (type(e).__name__, e)], []
        return printed.getvalue(), *found

    wanted = [f for f in partials(chosen)
              if not (f[2] and "--all" not in sys.argv and len(args) < 2 or len(args) > 1 and f[1] != args[1])]
    if known and not wanted:
        sys.exit("no partials in obj/current: run ./configure.py -c --objects && ninja")
    for (unit, name, _, percent), (printed, problems, notes) in zip(wanted, processes.results(compared, wanted)):
        print(printed, end="")
        total += 1
        same += not problems
        if known:
            known.compare(unit["name"], name, percent, problems)
            sys.stdout.flush()
            continue
        print("%-6s %6.2f%%  %s %s%s" % ("SAME" if not problems else "DIFFER", percent, unit["name"], name, "  [%s]" % "; ".join(notes) if notes else ""))
        for q in problems[:limit]:
            print("    " + (q if isinstance(q, str) else "%08X / +%X: %s" % (q[0], q[1] - 0x01000000, q[2]))[:900 if len(args) < 2 else 20000])
        if len(problems) > limit:
            print("    and %d more" % (len(problems) - limit))
        sys.stdout.flush()
    if known:
        known.finish({u["name"] for u in chosen})
        if "--list=write" in sys.argv:
            known.write()
        return known.unread > 0
    print("%d function(s), %d the same" % (total, same))


if __name__ == "__main__":
    sys.exit(main())
