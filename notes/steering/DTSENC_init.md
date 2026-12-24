# DTSENC_init

- Unit: snd/ps2/dtsencoder (w16)
- Without: 90.8%; with: 95.4%.
- What it changes: a local `tDtsState* state = D_00403B00;` used in the loop over the channels, so the pointer isn't
  read again each time.
- Why it is not on the branch: a local pointer to a global that is there only for the percentage (bulletin 103).
