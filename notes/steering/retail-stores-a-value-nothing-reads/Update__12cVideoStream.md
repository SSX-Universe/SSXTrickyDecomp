# Update__12cVideoStream

- Address: 0x001FFA88
- Unit: _Unknown/tu_001FF6F0 (w06)
- The store in retail: 0x001FFB14, sw v0, 0x0(sp) (the value is loaded from chunk[0] at 0x001FFB0C)
- Without: 94.8%; with: match
- What it changes: the first word of the chunk's 8-byte header is copied to a local that nothing reads.
- Evidence: retail loads chunk[0] and stores it at sp + 0 before the call of DecompressStreamChunk(chunk + 8), and never reads it back.
- Why it is not on the branch: a local that is written and never read, which the rules do not allow. A decision is needed, as for func_001783E8. The array's length of 2 is w06's inference from chunk + 8; retail shows only the first word.
- Tried without it / other types: int, float, int[1], a struct of one int, a bitfield, a union (all 94.8%, the store is dropped), memcpy and a pair of shorts (93.1%).

```diff
         Unknown100 = Unknown104;
+        int header[2];
+        header[0] = *reinterpret_cast<int*>(chunk);
         DecompressStreamChunk(chunk + 8);
```
