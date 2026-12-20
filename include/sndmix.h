#ifndef SNDMIX_H
#define SNDMIX_H

struct UNPACKINITPARAMS {
    /* 0x00 */ void* psample;
    /* 0x04 */ void* ploopstart;
    /* 0x08 */ int totalframes;
    /* 0x0C */ int sustainstart;
    /* 0x10 */ int sustainend;
    /* 0x14 */ int bits16;
    /* 0x18 */ int voice;
    /* 0x1C */ int Unknown1C;
    /* 0x20 */ int (*unpackgetframe)(void*);
};

struct UNPACKFSTATE {
    /* 0x00 */ int Unknown00;
    /* 0x04 */ int (*filterfn)(void*, int, void*, void*, int);
    /* 0x08 */ char Unknown08[8];
    /* 0x10 */ void* psample;
    /* 0x14 */ int curframe;
    /* 0x18 */ int totalframes;
    /* 0x1C */ int bits16;
};

struct UNPACKLFSTATE {
    /* 0x00 */ int Unknown00;
    /* 0x04 */ int (*filterfn)(void*, int, void*, void*, int);
    /* 0x08 */ char Unknown08[8];
    /* 0x10 */ void* psample;
    /* 0x14 */ int curframe;
    /* 0x18 */ int sustainstart;
    /* 0x1C */ int sustainend;
    /* 0x20 */ int bits16;
};

struct UnpackUTState {
    /* 0x000 */ char Unknown00[0xD68];
    /* 0xD68 */ int curframe;
};

typedef void (*UnpackInit)(void*, UNPACKINITPARAMS*);

struct MixerState {
    /* 0x000 */ char Unknown00[0xC];
    /* 0x00C */ short outputframeincr;
    /* 0x00E */ unsigned char resamplequality;
    /* 0x00F */ char Unknown0F[0x2C - 0xF];
    /* 0x02C */ UnpackInit filterunpackinit[9][3];
    /* 0x098 */ int filterunpacksize[9][3];
    /* 0x104 */ char Unknown104[0x1CC - 0x104];
    /* 0x1CC */ void (*mix)(int, float*, float*, float);
};

struct CLIPSTATE {
    /* 0x00 */ int Unknown00;
    /* 0x04 */ int (*filterfn)(void*, int, void*, void*, int);
    /* 0x08 */ char Unknown08[8];
    /* 0x10 */ short Min[8];
    /* 0x20 */ short Max[8];
    /* 0x30 */ short Gain[8];
};

extern MixerState D_00358CB8;

extern "C" {
void func_002E15C0(void);
int func_002E15F8(void*);
void func_002E1760(void*, UNPACKINITPARAMS*);
void func_002E1968(void*, UNPACKINITPARAMS*);
int func_002E19E0(void*);
int func_002E19E8(void*, int, void*, void*, int);
int func_002E1AE8(void*);
int func_002E1AF0(void*, int, void*, void*, int);
void func_002E4AF8(int, float*, float*, float);
void MIX_reset(void);
void MIX_setresamplequality(int quality);
int func_002E4300(void*, int, void*, void*, int);
void SFILTER_clipinit(CLIPSTATE* state);
void SFILTER_clipsetlevel(CLIPSTATE* state, int value);
void MIXI_initunpack16(void);
void MIXI_initunpackxa(void);
void func_002E1AB0(void*, UNPACKINITPARAMS*);
void func_002E1BA8(void*, UNPACKINITPARAMS*);
void func_002E1D08(void*, UNPACKINITPARAMS*);
void func_002E1FA8(void*, UNPACKINITPARAMS*);
void func_002E24B8(void*, UNPACKINITPARAMS*);
void func_002E27C0(void*, UNPACKINITPARAMS*);
}

#endif
