# iSPCH_ChooseSentence (partial)

- Group: matches with a named value that is used once. This one is a partial either way.
- Unit: lib/spch/spchpick (w16)
- Without: 92.3%; with: 94.9%.
- What it changes: which saved registers the locals get.
- Why it is not on the branch: the local is used once and is there only for the percentage (bulletin 104).
- With the local, 50 random orders of the declarations: at most 95.9%.

```cpp
if (i < n) {
    unsigned short* offsets = rec->index;

    while (true) {
        ...
        sentence = reinterpret_cast<VoxSentence*>(reinterpret_cast<char*>(rec) + offsets[index] * 4);
```
