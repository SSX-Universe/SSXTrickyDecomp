# func_00145E08__13cCrowdBoxNode

- Address: 0x00145E08
- Unit: object/railmannode (w06)
- Without: 97.3%; with: match
- What it changes: The material's address is computed before the address of its slot, which moves one addiu before the loop.
- Why it is not on the branch: the local is used once and only affects when the slot's address is computed (as func_0024A188).
- Tried without it: an index local, pointer sums, one store after the if, a conditional expression.

```diff
@@ -2382,9 +2382,11 @@ void cCrowdBoxNode::func_00145E08()
     for (i = 0; i < StateUnknown08; i++) {
         for (int column = 0; column < StateUnknown0C; column++) {
             if (Unknown84[block] >= 0) {
-                Materials.Materials[block] = &D_0031D4B8[D_0031D378[UnknownC4[block]][(Unknown84[block] + block) & 0xF]];
+                tMaterialRecord* material = &D_0031D4B8[D_0031D378[UnknownC4[block]][(Unknown84[block] + block) & 0xF]];
+                Materials.Materials[block] = material;
             } else {
-                Materials.Materials[block] = &D_0031D4B8[D_0031D378[UnknownC4[block]][0]];
+                tMaterialRecord* material = &D_0031D4B8[D_0031D378[UnknownC4[block]][0]];
+                Materials.Materials[block] = material;
             }
             block++;
         }
```

SETTLED: w02's range 5 (fe99a928) matches it with the inline setter setMaterial (two uses, descriptive name).
