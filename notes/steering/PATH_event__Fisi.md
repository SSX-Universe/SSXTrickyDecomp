# PATH_event__Fisi

Settled 2026-12-24 (w12): it matches as C without any of this; the unit is src/_Unknown/tu_002BECA0.c now.

- Address: 0x002C15C8
- Unit: _Unknown/tu_002BECA0 (w13 and w06)
- Without: 97.2%; with: 99.3% (w13), 99.0% (w06)
- Why it is not on the branch: a local used once, or a second counter that only equals j - 1 (coordinator, 2026-12-23).

```diff
--- without (on the branch)
+++ with
w13 (0b169d63), with one counter k for this loop and the one before it:
-                for (int j = 15; j > slot; j--) {
-                    D_003495C8->Events[j] = D_003495C8->Events[j - 1];
+                for (k = 15; k > slot; k--) {
+                    int previous = k - 1;
+                    D_003495C8->Events[k] = D_003495C8->Events[previous];
                 }
w06 (ab70896b):
-                for (int j = 15; j > slot; j--) {
-                    D_003495C8->Events[j] = D_003495C8->Events[j - 1];
+                for (int from = 14, j = 15; j > slot; from--, j--) {
+                    D_003495C8->Events[j] = D_003495C8->Events[from];
                 }
```
