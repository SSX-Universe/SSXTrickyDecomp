# Problematic functions

Every decompiled function that doesn't match yet has a row here: its best match, what still differs, and every
form tried, so the next attempt starts from there. Remove the row when the function matches.

| Function | Unit | Best | What differs | Tried |
| --- | --- | --- | --- | --- |
| `pushMenu__8cMenuSysP5cMenu` | `util/menu` | 78% | Retail keeps `&MenuStack[0]` in a saved register (s1) on both paths and uses a 0x40 frame with s0-s2. Ours indexes from `this`. | `if (MenuDepth) MenuStack[MenuDepth-1]->onLoseFocus(); MenuStack[MenuDepth++] = menu; menu->onGainFocus(this); activate(1);`; onGainFocus via `MenuStack[MenuDepth - 1]` (72%) |
| `nextFocus__5cMenu` | `util/menu` | 86% | Retail's first loop iteration reuses the saved old focus (`daddu v1, s2, zero`) and builds `this+0x14` only after the compare; ours reloads `FocusItem`, hoists `this+0x14` into s3 and uses a bigger frame. | SSX 3's `do { FocusItem = (FocusItem + 1) % NumItems; if (FocusItem == old) return; } while (!Items[FocusItem]->canHaveFocus());`; the same as a `for (;;)` with a break. |
| `prevFocus__5cMenu` | `util/menu` | 88% | Same shape as nextFocus. | SSX 3's do-while form. |
| `onGainFocus__5cMenuP8cMenuSys` | `util/menu` | 82% | Retail loads `NumItems` then `FocusItem`, branches over the clamp with `bnez`, and reuses the clamped value for the index (`daddu v1, v0, zero`); ours uses `bnezl` and reloads `FocusItem` from memory. | `if (FocusItem >= NumItems) FocusItem = NumItems - 1;`; `if (NumItems <= FocusItem)` (same code); `if (FocusItem > NumItems - 1)` (73%). |
| `input__8cMenuSys` | `util/menu` | 97% (with -G0) | One delay-slot order: retail puts `lw a0, D_00337C58` before `daddu a1, v0, zero` after the pad call; ours the reverse. At the current flags `D_00337C58` is addressed `$gp`-relative; retail uses `lui/%lo`, so `util/menu` (and probably most of the game's code) needs `-G0`. | `Key = ...->func_0017A840(0)`; a local `int key` holding the result. |
| `func_00189720__8cMenuSysi`, `func_00189760__8cMenuSysi` | `util/menu` | MATCH only with -G0 | Same `D_00337C58` addressing: they match byte for byte when the unit is compiled with `-G0`, and fall to about 80% without. | |
