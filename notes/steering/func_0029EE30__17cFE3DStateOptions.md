# func_0029EE30__17cFE3DStateOptions

- Address: 0x0029EE30
- Unit: fe/fe3dstates_options (w13)
- Without: 96.4%; with: match
- What it changes: the last call is a jal with a normal return instead of a tail jump.
- Why it is not on the branch: the helper returns a value that nobody reads (coordinator, 2026-12-23). No source for it: retail's func_002B3950 jumps to func_002AE3C0, which doesn't set $f0 as a result, no caller reads $f0, and SSX 3's cUISlider::setValue returns void.
- Tried without it: the setter returning float, bool or int, a local for the bar, a block, an int function.

```diff
--- without (on the branch)
+++ with
+inline float setLevel(cFE3DWidget* bar, float value)
+{
+    static_cast<cFE3DProgressBar*>(bar)->func_002B3950(value);
+    return value;
+}
...
-    static_cast<cFE3DProgressBar*>(getItem(items, 5))->func_002B3950(settings->Levels[0]);
+    setLevel(getItem(items, 5), settings->Levels[0]);
```
