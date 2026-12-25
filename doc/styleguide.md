# Style and naming guide

How decompiled code in `src/` should look. This is the SSX 3 decomp's guide
([GlitcherOG/SSX3Decomp](https://github.com/GlitcherOG/SSX3Decomp), `docs/style_guide.md`), adapted for SSX
Tricky. SSX 3 was built on Tricky's codebase, and its rules were derived from that codebase's real symbols
(the SSX On Tour PSP debug map and DWARF types, and the SSX 3 prototype asserts), so they describe how this
code was written better than anything Tricky's stripped executable can show on its own.

**When a real name is known, always use it, even if it breaks these patterns.** For Tricky that means the
class names in the game's own RTTI first (`doc/name_sources.md`). The rules below are for choosing names that
aren't known yet, so that guesses look like the rest of the code.

## Files

- One `.cpp` per original translation unit, with the original lower-case file name and directory:
  `src/bx/core/hashname.cpp`, `src/ai/control/spincontrol.cpp`. File names come from evidence: the `.rodata`
  translation-unit markers, SSX 3's layout for code both games share, and the few paths in the executables
  (`gamesock/string_.cpp`, `cmn/hlafile.c`). Keep their spelling, including odd cases.
- A header with the same name holds the classes of that file: `src/util/menu.h`. Include guards are
  `DIR_FILE_H` (`UTIL_MENU_H`).
- Include project headers by path from `src` (`#include "util/menu.h"`). The standard C headers use angle
  brackets (`#include <string.h>`, `<stdio.h>`, `<stdarg.h>`); stand-ins for those go in `include/`.
- EA's own C libraries are declared in quoted stand-in headers in `include/`, each wrapping its prototypes in
  one `extern "C"` block. Add missing prototypes there, never as a loose `extern "C"` in a game source or
  header. A unit that is entirely C library code can become a `.c` file when it is split.
- `src/_Unknown/` holds code whose file isn't known. `tu_XXXXXXXX.cpp` is a file whose bounds the `.rodata`
  markers give but whose name no evidence gives yet (`doc/name_sources.md`, "The file split"). `unk_XXXXXXXX.cpp`
  is a run of decompiled functions that sits outside every bounded file. Both are named after their first
  function's address. Move the code into its real file once evidence places it. The asm between files is
  `bx/text_XXXXXXXX`.
- A `tu_` file whose contents are identified but whose real file name no evidence gives gets a descriptive
  file name, as the SSX 3 decomp does: lower case, in the directory and style of its real neighbours, named
  after its main class without the `c` (`ui/overlayman.cpp` for `cOverlayMan`, `ai/boarder.cpp` for
  `cBoarder`). Mark it so a later pass can check it against new evidence: the file's first line is
  `// Descriptive file name (the real one isn't known).`, and its line in `config/us/ssxdvd.yaml` ends with
  `# descriptive`. `doc/name_sources.md` lists each one with its evidence. A real name, when it turns up,
  replaces it and drops both marks. A file that matches an SSX 3 file (same classes, same job) takes SSX 3's
  path and is not descriptive.

## Second-party libraries (REAL, SND, SPCH, the file library)

These were written by other EA teams, mostly in C, and keep their own style: functions are
`<COMPONENT in upper case>_<name in lower case>`, such as `SND_initsys`, `FILE_load`, `FILE_loadpack`,
`MEM_fill`. SPCH is mostly C++ but exposes the same C-style interface. Don't restyle them to match game code.

## Type names

| Kind | Prefix | Examples |
|---|---|---|
| Class (has methods, often virtuals) | `c` | `cErrorMenu`, `cBoarder`, `cSpinControl` |
| Plain struct / record / value type | `t` | `tARGB`, `tPS2DrawState`, `tBigSwizzler` |
| Enum | `e` (newer code) or `t` (older code) | `eInputStates`, `tMenuKeys`, `tMIR` |
| Engine / platform library class | `cBX`, `cBx`, `bx`, `cPS2` | `cBXAudio`, `cBxCache`, `bxSphereTree`, `cPS2MemCard` |

- Types nested in a class keep the same prefixes.
- Plural or role nouns for managers: `...Man` (`cAppMan`, `cLightMan`, `cSnowFallMan`), `...Handler`,
  `...State`, `...Control`, `...Motion`, `...Overlay`, `...Load`, `...Node`.
- **Tricky calls the rider a boarder** (`cBoarder`, `cBoarderState`, `cBoarderHandler`, `cBoarderCache`) where
  SSX 3 has `cRider`. Use the Tricky name; don't carry `Rider` back.
- Platform classes carry the platform in their name: `cPS2GridMesh`, `cPS2MemCard` here, `cNGCGridMesh` on
  GameCube, `cXBoxGraphicsMan` on Xbox. A class name with direct evidence (RTTI) always wins over this rule.

## Members

- **Data members are PascalCase with no prefix:** `MenuDepth`, `FocusItem`, `Items`, `NumItems`,
  `CurrentToken`. This is by far the most common style in the real symbols.
- Counts are `NumX`, maxima `MaxX`, flags `IsX`/`HasX` or a plain adjective (`Active`, `Human`, `Local`,
  `Disabled`).
- Linked lists use `Next`/`Prev`, and a list owner uses `Head`/`Tail` or `List`.
- Some later code uses `m`/`m_`/`b` prefixes (`m_missionSet`, `mNextLocation`). Keep those where evidence
  gives them; don't invent new ones.
- Singletons are a static member called `instance`, or a global `TheX`.

## Functions

- **Methods are camelCase** in most systems: `getFocus`, `onGainFocus`, `addItem`, `removeHead`. About 80% of
  the methods in the successor codebase use this style.
- **Some subsystems use PascalCase methods.** Tricky's own strings show it in the engine layer:
  `cApplication::Purge`, `Cstring::Set`, `tBigSwizzler::PixMap`. In SSX 3 it is audio, the graphics managers and
  the script engines. Follow the style of the class you're in.
- Common verbs: `init`/`purge` (set up / free everything), `reset`, `update`, `render`/`preRender`, `input`,
  `load`/`unload`, `add`/`rem`, `find`, `lookup`, `create`/`destroy`, `read`/`write`.
- Accessors: `getX`/`setX`, `isX`/`hasX`. One-line accessors are inline in the header.
- Event handlers start with `on`: `onGainFocus`, `onLoseFocus`, `onCommand`, `onChange`.
- Free functions are camelCase or follow their library's style: C libraries keep their own (`memcpy`,
  `SND_initsys`), the BX engine layer uses `BX`/`bx` prefixes.

## Constants and enumerators

The original code uses several enumerator styles. Match the enum you're extending; for new guesses, prefer
`k` + PascalCase:

| Style | Examples |
|---|---|
| `k` + PascalCase | `kMenuKeyUp`, `kTokenSemicolon` |
| `k` + group + `_` + name | `kIS_MenuLeft`, `kButtonModifier_Held` |
| Upper-case group prefix | `MIR_PopMenu`, `MIGF_FromOutside`, `bxA_FALLRECOVER` |

Magic numbers that have a known meaning become named enumerators or are explained in a comment.

## Unknown names

- Keep `func_XXXXXXXX` / `D_XXXXXXXX` names until there is evidence for a real one. Don't invent names to make
  code look finished.
- A name carried back from SSX 3 is a candidate: adopt it only when the Tricky function does the same job, and
  say in the commit where it came from (`doc/name_sources.md` has the rules).
- When you must name something yourself (a local variable, a parameter, a member no source names), pick a
  plain descriptive name in the style above. For a member whose purpose is unknown, use its offset:
  `int Unknown94;` or `char Unknown04[0xA8];`, with a comment saying what is known.
- Classes, structs and functions without a real name may get a plain descriptive name once their purpose is
  clear, as in the SSX 3 decomp: in the style of the real names around them, without `Unknown` in it. Mark
  every one with a `// descriptive name` comment on its declaration (a comment heading a group covers the
  group), and add the bare word `descriptive` to its comment in `config/us/symbol_addrs.txt`
  (`getState__8cBoarder = 0x...; // type:func descriptive`). A real name replaces it and drops the marks.
- A wrapper doesn't take the name of the function it calls.
- Record unnamed functions and globals in `doc/unnamed_symbols.md`.

## Code layout

```cpp
// What the function does, when that isn't obvious from its name.
tMIR cBoolMenuItem::input()
{
    tMIR result = cMenuItem::input();

    if (isLocked() || result != MIR_Null) {
        return result;
    }

    if (getKey() == kMenuKeySelect) {
        *Flag = !*Flag;
        Menu->onChange(this);
    }
    return result;
}
```

- 4-space indents, no tabs. Function braces go on their own line; control-statement braces go on the same
  line, and they are always used, even for one statement.
- Use `0` for null pointers (pre-C++11; there's no `nullptr`) and `true`/`false` for `bool`.
- Float literals have an `f` suffix (`0.0f`, `1.0f`).
- Float constants usually come from folded math in the original source, so write the natural expression
  (`180.0f / kPi`, `kPi / 2.0f`) and check its bits against the retail constant. A hand-typed decimal can be
  one bit off, and objdiff doesn't compare float constants. Parenthesise the constant part:
  `x * 180.0f / kPi` doesn't fold. Use an exact long literal only when no natural expression gives the retail
  bits.
- String literals are byte-for-byte the retail string; objdiff doesn't compare them either. Write control
  characters as escapes (`"\n"`), never as a raw line break inside the literal.
- Inline asm is allowed **only in shared math headers**, for EE FPU and VU0 instructions the compiler can't
  generate, when retail shows that exact sequence inlined in compiled code. Each such helper needs a full
  rebuild with no lost matches and a note in `doc/problematic_functions.md`. No inline asm to force code
  generation in game code.
  - Allowed so far: `fTrunc` (`cvt.w.s`/`cvt.s.w` in place), `truncate` (descriptive name, the same
    with `mfc1` between them for the integer: `fSinCos`, `fSin` and `fCos`) and `floatToInt` (descriptive name), which converts through
    `$f4` (`cvt.w.s $f4` then `mfc1`), both in `src/math/eamath.h`. `floatToInt` is a user-approved
    exception for now (2026-12-23): use it only where retail has `cvt.w.s $f4` followed at once by `mfc1`, call it
    at every such site rather than at some of them, and never write the sequence as asm inside a function. It is
    marked for review in the final clean-up. `EA::Math::fSqrt` (`sqrt.s` alone) and
    `EA::Math::fAbs` (`abs.s` alone), SSX 3's helpers, are in the same header.
  - Also allowed: `src/math/vector.h`'s operators for `t4Vector` (`+`, `-`, `*`, `/`, their compound forms, the dot product
    and `~`, the length). EA hand-written VU0 code, user-approved on SSX 3's terms.
  - Also allowed: `src/math/matrix.h`'s operators for `t4Matrix` (`*`, `*=`, `translate` and matrix * vector). EA hand-written
    VU0 code, user-approved on SSX 3's terms.
  - Also allowed: `src/math/vu0micro.h`'s helpers (the box clip microprogram at 0x320, the point-in-triangle test at 0x570
    (`vu0Micro570`) and the graphics manager's projections).
    EA hand-written VU0 code, user-approved on SSX 3's terms.
  - Also allowed: `include/eeasm.h`'s macros for single EE instructions the compiler never generates (`sync`, `cache`, `ei`,
    `di`, `break`), where retail has them in the middle of compiled code. Its `ALIGN_TO_16` is an alignment, no instruction, and
    only for the hand-written functions of `snd/ps2/dtsencoder`.
  - EA library functions that were hand-written in the original are C functions with inline asm. Each is listed in
    `doc/evidence/handwritten_asm.tsv` with the signs that it was hand-written.
- Use C++ casts in new code: `static_cast` between related classes, `reinterpret_cast` for pointer/integer
  reinterpretation. Avoid C-style casts.
- Keep the statement order needed for a match, but otherwise write the most natural form. Split long
  conditions over lines at `&&`/`||`.
- Don't add locals that only steer the compiler. A value that is named and used only once may stay, also when the match
  depends on it, if its name says something true that a programmer would want named, and a reader would miss the name if
  the value were written in place (decided by the project owner, 2026-12-23). A short comment says that the match needs
  it:
  ```cpp
  float range = end - base; // named: the match needs it
  return base + range * part;
  ```
  - Not allowed: a copy of something that already has a name (a global, a member, a pointer to one), a plain constant in
    a local, a cast or type change that only steers, one sum split into two statements, unused values, dead stores.
  - A value worked out or read once before a loop, or read before a call that can change it, isn't covered by this:
    that's behaviour.
- Headers list members in offset order with offset comments (`/* 0x48 */ tMenuKeys Key;`) and mark where the
  vtable pointer sits (`/* 0x10 */ // vtable pointer`). Put the size of the class in its comment.
- Declare virtual functions in the order of the retail vtable (`doc/evidence/vtables_ntsc.tsv` lists every
  slot), and declare the bases the RTTI gives a class, even when only one member is used.
- Inline functions that retail also has as out-of-line copies keep their inline body in the header, emitted
  through `#pragma interface` in the header and `#pragma implementation` in the one unit that holds the
  copies. Don't re-declare such a function without its body and define it in the `.cpp`: other units would
  stop inlining it.
- A class derived from one with a virtual destructor declares its own destructor, even an empty one;
  otherwise the compiler emits an implicit destructor that shows up as a new partial.
- A function that doesn't fully match keeps a one-line comment above it with its match percentage and a
  pointer to its entry in `doc/problematic_functions.md`.
- Comments explain intent or something non-obvious. Don't narrate the code line by line, and don't leave
  decompiler leftovers (`param_1`, `uVar3`, `// WARNING`).
- Use C++ the way this compiler era did: classes with access specifiers, `virtual`, references, inline
  accessors, `new`/`delete`. No templates beyond what the original uses, no STL.
- **RTTI and exceptions.** Tricky was compiled with RTTI on (every polymorphic class has a type-info function),
  which SSX 3 was not. That is a compiler setting, not a licence to use it: write `typeid` or `dynamic_cast`
  only where the retail assembly calls the runtime for one. Whether game code was built with exceptions on is
  not settled; don't write `try`/`throw` unless the assembly shows it.
