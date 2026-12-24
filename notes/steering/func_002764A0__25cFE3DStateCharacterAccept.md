# func_002764A0__25cFE3DStateCharacterAccept

- Address: 0x00279E30
- Unit: fe/fe3dstates_character (w13)
- Without: 88.1%; with: match
- What it changes: the new state is copied to a second register (a1) after its constructor, and the three bytes are written through that.
- Why it is not on the branch: the first assignment is a dead store (coordinator, 2026-12-23). func_002764A0 of cFE3DStateCharacterModify, in the same file, begins with the same `next = 0`, but needs it.
- Tried without it: declaration and assignment apart, the state's own type, a static_cast, `new T()`, `this->` calls (all 88.1%).

```diff
--- without (on the branch)
+++ with
-    cFE3DState* next = new ("f3stusrname", 0) cFE3DStateCharacterModify;
+    cFE3DState* next = 0;
+    next = new ("f3stusrname", 0) cFE3DStateCharacterModify;
```
