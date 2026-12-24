# func_00157268__14cAIUnknown5820PC13tTrickNameDef (_Unknown/tu_001551C0), MATCH, w15

The tricks compared as two words, with the words in locals. Only `lastSecond` of the last pair is needed; without it 95.8%.
The plain comparison of all the members is in the repo (82.8%); GCC joins it to the same two word compares, but reads the key in the loop.

```cpp
// How many of the last tricks were this one. The trick takes the place of the oldest.
int cAIUnknown5820::func_00157268(const tTrickNameDef* trick)
{
    int count = 0;
    // Compared as two words; retail has both in registers before the loop.
    const int* key = reinterpret_cast<const int*>(trick);
    int first = key[0];
    int second = key[1];
    for (int i = 0; i < 5; i++) {
        const int* last = reinterpret_cast<const int*>(&Unknown130[i]);
        int lastFirst = last[0];
        int lastSecond = last[1];
        if (lastFirst == first && lastSecond == second && trick->lateGrab != 0x65 && trick->special != 0x2C) {
            count++;
        }
    }
    Unknown130[Unknown158] = *trick;
    Unknown158 = (Unknown158 + 1) % 5;
    return count;
}
```

Checked against bulletin 111 (w15): `first` and `second` are read before the loop and used on every pass, which is allowed, but `lastSecond` is a copy of `last[1]` and only
steers, and the word casts are only there for the order. So it stays a partial. Inline helpers in its place: by value 83.8, SSX 3's gIsSameTrick on words 36 to 77,
copies of the struct 62 to 64.
