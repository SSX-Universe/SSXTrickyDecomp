# iSPCH_PickPhraseSample: kept, for the user to look at

- Unit: lib/spch/spchpick (w16)
- On the branch: 100%. One variable, `picked`, holds first the index into the queue and then the sample found there.
- With two variables: 99.30%. The only difference is which register is used.
- Why it stays: no local is added for the match (coordinator, 2026-12-23; the Tricky manager accepts it too).
- Also tried: one expression or an inline helper 99.30%, an `unsigned char` for the index 99.18%, reading it back
  through `pick->sel` 97.23%.

```cpp
int picked = pick->sel = pick->start + func_002BE908(pick->count, pick->id);
picked = q->buf[picked];
```
