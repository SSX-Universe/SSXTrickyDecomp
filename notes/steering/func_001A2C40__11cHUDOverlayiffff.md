# func_001A2C40__11cHUDOverlayiffff

- Address: 0x001A2C40, ui/hudoverlay (taken from w05 by w14), branch w14-hud
- Without: 99.4%; with: 99.5% (NOT a match; the loop over the 14 numbers is still wrong)
- What it changes: float registers in four places, all right with these forms.
- Why it is not on the branch: one expression split into two statements (bulletin 111).
- `float speed = 0.15f; speed *= 1.0f - rider->Unknown0AC / 40.0f;`
- `float entryY = y + first.Y + second.Y; entryY -= rider->Unknown0AC;`
- `float distance = rider->Unknown0C4[i]; distance /= 20000.0f;`
- `float distance = rider->MarkerDistances[i]; distance /= 20000.0f;` (the same loop further down in hudoverlay.cpp, from 34e03bb2, is already written like this)
