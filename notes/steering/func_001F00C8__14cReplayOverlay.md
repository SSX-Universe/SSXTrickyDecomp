# func_001F00C8__14cReplayOverlay

> 2026-12-23, w08: getters (cPadCache::numPads, bulletin 114) do not replace this form: 86.0% at best, where the early 0 of the pad is missing.

- Address: 0x001F00C8
- Unit: ui/replayoverlay (w08)
- Without: 89.1% (a plain for with break: 53.6%); with: 100% (991111b)
- What it changes: the layout of the pad search loop.
- Why it is not on the branch: a `for` loop written as a `do` loop behind an `if` only to steer the compiler (bulletin 103).

```diff
--- without (on the branch)
+++ with
-    bool found = false;
-    for (int i = 0; i < D_00337C58->Pads->NumPads && !found; i++) {
-        if (D_00337C58->Pads->GetPad(i) == D_003381E0) {
-            pad = i;
-            found = true;
-        }
-    }
+    int i = 0;
+    if (i < D_00337C58->Pads->NumPads) {
+        do {
+            if (D_00337C58->Pads->GetPad(i) == D_003381E0) {
+                pad = i;
+                break;
+            }
+            i++;
+        } while (i < D_00337C58->Pads->NumPads);
+    }
```

## 2026-12-24, w08-r3: a plain for with break also matches, with three helpers that have no source

The break stays in the loop, and its body goes out of line as in retail, when enough inlined calls come before it.
cPadCache::numPads is the PSP map's name and is on the branch. getApplication, getPadCache and isInputPad have no source: SSX 3 uses a
global PadCache, the PSP debug types have no cApplication, and isInputPad wraps one comparison. With numPads alone the plain break doesn't
match. The coordinator ruled the three helpers out (bulletin 121): for the user to decide.

```cpp
// Descriptive names for the next three. Retail's search loop has the shape of a longer one than its code shows: the
// compiler leaves a break inside the loop only when more than 30 instructions come before it, and inlined calls count.
// Written in place, the function drops to 53.6%.
inline cApplication* getApplication()
{
    return D_00337C58;
}

inline cPadCache* getPadCache()
{
    return getApplication()->Pads;
}

inline bool isInputPad(cPadDevice* pad)
{
    return pad == D_003381E0;
}

void cReplayOverlay::func_001F00C8()
{
    int pad = 0;
    for (int i = 0; i < getPadCache()->numPads(); i++) {
        if (isInputPad(getPadCache()->GetPad(i))) {
            pad = i;
            break;
        }
    }
    int answer = func_001AAC08(pad);
    if (answer == 1) {
        func_001EF990(5);
    } else if (answer == 2) {
        func_001EF990(2);
    }
}
```
