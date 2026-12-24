# SNDI_validrendermode

- Address: 0x002DEF00
- Unit: snd/cmn/srender (w16)
- Without: 97.2%; with: 100%.
- What it takes: the first test written like the second one, with `result = 0` before `continue`. There the 0 is in result already.
- Why it is not on the branch: a same-value reassignment (brief). SSX 3 has a `goto` in this place.

```cpp
if (patch->rendermode & 0x71C) {
    int match = patch->rendermode & kind;
    result = match;
    if (match == 0) {
        result = 0;
        continue;
    }
} else {
    result = kind;
}
```

The same store laid out differently (w02, reverted on w02-r3), also 100%:

```cpp
    int match = patch->rendermode & kind;
    if (match != 0) {
        result = match;
    } else {
        result = 0;
        continue;
    }
```
result is 0 at the start of every pass, so this is a same-value store too. On the owner's list (coordinator).
