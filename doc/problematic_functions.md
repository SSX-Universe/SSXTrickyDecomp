# Problematic functions

Every decompiled function that doesn't match yet has a row here: its best match, what still differs, and every
form tried, so the next attempt starts from there. Remove the row when the function matches.

| Function | Unit | Best | What differs | Tried |
| --- | --- | --- | --- | --- |
| `isActive__8cMenuSys` | `util/menu` | 38% | Retail computes both tests without a branch: `lw Active; lw MenuDepth; sltu; movz v0, zero, MenuDepth`. Ours branches on `MenuDepth` first. | `return MenuDepth != 0 && Active != 0;` |
| `pushMenu__8cMenuSysP5cMenu` | `util/menu` | 78% | Retail keeps `&MenuStack[0]` in a saved register (s1) on both paths and uses a 0x40 frame with s0-s2. Ours indexes from `this`. | `if (MenuDepth) MenuStack[MenuDepth-1]->onLoseFocus(); MenuStack[MenuDepth++] = menu; menu->onGainFocus(this); activate(1);` |
