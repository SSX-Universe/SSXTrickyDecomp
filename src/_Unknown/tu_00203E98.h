#ifndef _UNKNOWN_TU_00203E98_H
#define _UNKNOWN_TU_00203E98_H

struct SHAPE;

// A block of memory handed out from the front in 128-byte pieces ("MdfMemBank" is the name of its allocation; the
// class itself is unnamed). The rider keeps a pair of them at 0x79C.
class cAIUnknown79CTimer {
public:
    ~cAIUnknown79CTimer();
    void func_00203E98(int size);
    char* func_00203F60(int size);
    void func_00203FA0();

    /* 0x00 */ char* Block;
    /* 0x04 */ char* Current; // the next free piece, 128-byte aligned
    /* 0x08 */ int Used;
    /* 0x0C */ int Size;
};

// What a rider keeps at 0x4838 (unnamed, 0xF28 bytes up to the matrix at 0x5760): the four-letter names of its
// textures and the ids the graphics manager gave them.
class cAIUnknown4838 {
public:
    cAIUnknown4838();
    ~cAIUnknown4838();
    void func_00204048();
    void func_00204068();
    void func_002042A0(const char* path);
    void func_002042E8(void* shapes);
    void func_002043B0(const char* path);
    void func_002043F8(void* shapes);
    int func_002044C0(const char* name);
    int func_00204588(int index);
    int func_00204598(const char* name);

    /* 0x000 */ int NumTextures;
    /* 0x004 */ char Names[60][5];
    /* 0x130 */ int TextureIds[60]; // -1 when there is none
    /* 0x220 */ char Unknown220[0xD08];
};

#endif /* _UNKNOWN_TU_00203E98_H */
