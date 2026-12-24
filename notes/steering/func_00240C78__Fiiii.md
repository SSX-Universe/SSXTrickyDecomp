# func_00240C78__Fiiii

- Address: 0x00240C78
- Unit: _Unknown/tu_002400F8 (w06)
- Without: 99.1%; with: match
- What it changes: dst is computed from src and not from buf (the same value): one operand of one addiu.
- Why it is not on the branch: SSX 3's matched PackChainCntBlocks has dst = buf + 0x10 in one statement; splitting it only picks the register.
- Tried without it: src or dst declared first, dst or hdr taken from src or hdr (88%), dst after done.

```diff
@@ -461,8 +461,9 @@ void func_00240C78(int chain, int addrA, int addrB, int addrC)
     char* buf = reinterpret_cast<char*>(chain);
     unsigned int programA = reinterpret_cast<unsigned int>(D_130) >> 3;
     unsigned int programB = reinterpret_cast<unsigned int>(D_1E0) >> 3;
-    char* dst = buf + 0x10;
     char* src = buf;
+    char* dst = src;
+    dst += 0x10;
     int count = 0;
     unsigned long* hdr = (unsigned long*)buf;
     int done = 0;
```

Update (w09, round 3): resolved. It matches in 509ce4fe with `hdr = dst; dst += 0x10;`, the way the later blocks are opened; the coordinator accepted that form.
