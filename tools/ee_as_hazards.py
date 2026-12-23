#!/usr/bin/env python3
"""Rewrites EE GCC's assembly so that our `as` gives what retail's assembler gave.

usage: tools/ee_as_hazards.py [--no-loop-padding] in.s out.s
(configure.py runs it between cc1 and `as` for some of the -DSKIP_ASM objects)

Used only for the units that 2.9-991111-01's `as` still assembles: EA's libraries that SN's compiler
builds (LIBRARY_GROUPS in configure.py) and any game unit written in C. lib/spch has a compiler and an `as` of its own,
2.9-990721. The game's C++ units go through 2.9-991111's `as`, which writes the move and cmp nops itself, and their
cc1plus writes no nops before `div.s`.

The `as` in tools/cc/ee-991111-01 leaves out nops that retail's assembler put between coprocessor 1 instructions, and
our compiler writes two nops of its own that retail doesn't have. No option of any assembler available to the project
changes either. The rules below model that assembler: they look only at the instructions, never at a unit or a function.
The counts are over the retail asm of every split unit except the Sony SDK and the unsplit bx/text_* gaps (2026-12-23).

move  A `nop` between `mtc1`/`mfc1`/`mfc0` (or `li.s`, whose last instruction is an `mtc1`) and the next instruction when
      that one reads the register just moved. Even and odd FPRs count as one register, as in GNU as (`mtc1 $1,$f1` then
      `add.s $f2,$f2,$f0` gets the nop). The nop goes right before the reading instruction: after an alignment, and
      before the label, so a loop's back edge skips it.
      Retail: 1,735 pairs have the nop, 35 don't, and all 35 are EA library code: the context save func_002CF7E0 (32
      `mfc1`/`sd` pairs), func_002E3A5C (2) and DTSENC_decimatelfe (1). No game function breaks the rule.
      `mfc0` (inline asm, the status register): 3 of 3 have it, all in EA's snd/ps2/snddrv. The only 4 pairs without it
      are in Sony's libkernel (_sceSDC and _sceIDC, reading $28), and Sony's libraries don't follow this rule for
      `mtc1`/`mfc1` either: in sce/libm 56 of 61 pairs have no nop.
cmp   A `nop` between `c.<cond>.s` and the `bc1t`/`bc1f` that follows it.
      Retail: 1,427 of 1,427 have exactly one. `as` adds it only when the branch is inside `.set noreorder`.
div   Drops the two nops cc1 writes before every `div.s`.
      Retail: 0 of 370 `div.s` have two. 34 have one, all of them right after an `mtc1`: the move rule.
      cc1 does the same for `sqrt.s` and `rsqrt.s`; retail has none outside the SDK, so those are left alone.

With --no-loop-padding, for the units of EA's sound library (LIBRARY_GROUPS in configure.py):

loops Points every backward branch at a second name for its label, defined at the end of the file. Our `as` fills loops
      of fewer than six instructions up with nops, and has no option against it that still accepts EE instructions; it
      doesn't do it when it can't tell yet that the branch goes backward. The branch itself assembles the same.
      This gives retail's instructions; it isn't how retail's assembler worked, which simply didn't pad these loops.
      The option is set per library, from the counts below, never per function.
      Retail loops of that size, padded / not padded: sound library 1 / 52 (the one is SFILTER_remove).
      The rest of EA's libraries that this script runs for were built with the padding (72 / 5).

An instruction in a `.set noreorder` block doesn't start a move or cmp hazard: assemblers leave such code alone.
"""
import re
import sys

MOVE = re.compile(r"(mtc1|mfc[01]|li\.s)\s+(\$\w+)\s*,\s*([^\s,]+)$")
COMPARE = re.compile(r"c\.\w+\.s\s")
DIV_NOPS = re.compile(r"\t\.set\tnoreorder\n\tnop\n\tnop\n(\tdiv\.s\t[^\n]*\n)\t\.set\treorder\n")
REG = re.compile(r"\$(?:f\d+|\d+|sp|fp|gp|ra|at)(?!\w)")
ALIAS = {"$sp": "$29", "$fp": "$30", "$gp": "$28", "$ra": "$31", "$at": "$1"}
LOAD_STORE = re.compile(r"(l[bhwdq]u?|lw[lr]|ld[lr]|lwc1|l\.s|lqc2|s[bhwdq]|sw[lr]|sd[lr]|swc1|s\.s|sqc2)$")
# Instructions that read their first operand; every other one writes it.
READS_FIRST = re.compile(r"(s[bhwdq]|sw[lr]|sd[lr]|swc1|s\.s|sqc2|b\w+|j|jr|jal|jalr|mt\w+|ctc\d|qmtc2|c\.\w+\.s|"
                         r"multu?1?|divu?1?|madd\w*|t(?:eq|ne|ge|lt)\w*)$")
TWO_OPERAND = re.compile(r"(d?addu?|d?subu?|and|or|xor|nor|d?sll|d?sr[la]|slt\w*)$")     # `addu $2,$3` is `addu $2,$2,$3`
SYMBOL_ADDRESS = re.compile(r"(?!-?(?:0x)?[0-9a-fA-F]+(?:\(|$))[^%(]+(?:\(\$\w+\))?$")

BRANCH = re.compile(r"(\tb\w*\s[^#\n]*?)(\$L\w+)(\s*(?:#.*)?)$")


def canon(reg):
    return ALIAS.get(reg, reg)


def reads(ins, reg):
    """Does the first machine instruction that `ins` assembles to read `reg`?"""
    mnemonic, _, rest = ins.replace("\t", " ").partition(" ")
    ops = [op.strip() for op in rest.split(",")] if rest.strip() else []
    if not ops:
        return False
    if LOAD_STORE.match(mnemonic) and SYMBOL_ADDRESS.match(ops[-1]):
        return False                                # `sw $2,sym` starts with a `lui $1,%hi(sym)`
    if mnemonic == "mtc1":
        used = ops[:1]
    elif READS_FIRST.match(mnemonic) or (len(ops) == 2 and TWO_OPERAND.match(mnemonic)):
        used = ops
    else:
        used = ops[1:]
    regs = [canon(r) for op in used for r in REG.findall(op)]
    if reg.startswith("$f"):
        pair = int(reg[2:]) & ~1
        return any(r.startswith("$f") and int(r[2:]) & ~1 == pair for r in regs)
    return reg in regs


def hazard_after(ins):
    """What the instruction makes the next one wait for: a register, "cc" (the compare flag), or None."""
    if COMPARE.match(ins):
        return "cc"
    m = MOVE.match(ins)
    return canon(m[3] if m[1] == "mtc1" else m[2]) if m else None


def fix(text):
    text = DIV_NOPS.sub(r"\1", text.replace("\r\n", "\n"))
    out = []
    pending, at = None, 0              # the hazard the previous instruction left, and where its nop would go
    noreorder = False
    saved = []                         # what `.set push` saved
    for line in text.split("\n"):
        ins = line.split("#", 1)[0].strip()
        if not ins or re.match(r"[^\s\"]+:$", ins):
            pass                                                            # comment or label
        elif ins.startswith("."):
            if re.match(r"\.set\s+(no)?reorder$", ins):
                noreorder = ins.endswith("noreorder")
            elif re.match(r"\.set\s+push$", ins):
                saved.append(noreorder)
            elif re.match(r"\.set\s+pop$", ins):
                noreorder = saved.pop() if saved else False
            elif re.match(r"\.(p2)?align\b", ins):
                at = len(out) + 1
            elif re.match(r"\.(end|text|data|rdata|section)\b", ins):
                pending = None
        else:
            if pending and (ins.startswith("bc1") if pending == "cc" else reads(ins, pending)):
                out.insert(at, "\tnop\t\t# hazard")
            pending = None if noreorder else hazard_after(ins)
            at = len(out) + 1
        out.append(line)
    return "\n".join(out)


def unpad_loops(text):
    seen, used, out = set(), [], []
    for line in text.split("\n"):
        label = re.match(r"(\$L\w+):", line)
        if label:
            seen.add(label[1])
        m = BRANCH.match(line)
        if m and m[2] in seen:
            if m[2] not in used:
                used.append(m[2])
            line = f"{m[1]}$LB{m[2][2:]}{m[3]}"
        out.append(line)
    return "\n".join(out + [f"$LB{label[2:]}={label}" for label in used] + [""])


if __name__ == "__main__":
    args = [a for a in sys.argv[1:] if a != "--no-loop-padding"]
    if len(args) != 2:
        sys.exit(__doc__)
    with open(args[0], encoding="latin-1", newline="") as f:
        fixed = fix(f.read())
    if "--no-loop-padding" in sys.argv:
        fixed = unpad_loops(fixed)
    with open(args[1], "w", encoding="latin-1", newline="") as f:
        f.write(fixed)
