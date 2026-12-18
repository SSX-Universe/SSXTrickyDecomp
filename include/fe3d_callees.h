#ifndef FE3D_CALLEES_H
#define FE3D_CALLEES_H

// Front-end functions that other units define and the asm calls under their plain (unmangled) names. Prototypes
// are added as decompiled code needs them.
#ifdef __cplusplus
extern "C" {
#endif

void* func_001F9E50(void* base, int index); // record 'index' (0x1C bytes each, from base + 8) of the application's member at 0x728 (unnamed); a negative index gives a fixed default record

#ifdef __cplusplus
}
#endif

#endif /* FE3D_CALLEES_H */
