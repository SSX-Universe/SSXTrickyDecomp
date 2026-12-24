# Init__12cApplicationiPPc

- Address: 0x0017BA50
- Unit: bx/appman (w04)
- Without: 92.7%; with: 97.7%
- What it changes: the order around sceDmaGetChan(0). With it, only one save in the prologue is two instructions later than retail's.
- Why it is not on the branch: a local that points at a global only to steer the registers (coordinator, 2026-12-23).
- Tried without it: a helper function gives 97.7% too, but none was found in SSX 3 or the PSP map.

```diff
--- without (on the branch)
+++ with
-    D_00346480.Channel = sceDmaGetChan(0);
-    D_00346480.func_002575B8();
+    cUnknown346480* dma = &D_00346480;
+    dma->Channel = sceDmaGetChan(0);
+    dma->func_002575B8();
```
