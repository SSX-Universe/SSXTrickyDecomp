#ifndef FE3D_CHAR_CALLEES_H
#define FE3D_CHAR_CALLEES_H

// Unnamed functions of other units that the character-select screens (`_Unknown/tu_00276C70`) call under their
// plain (unmangled) names. The prototypes are guesses that fit the calls: the first parameter is the scene's
// object or the game data record, `char` results are read through.
#ifdef __cplusplus
extern "C" {
#endif

char* func_00164318(void* game, int index);
void func_0026BB38(void* object, int value);
void func_0026BCB8(void* object, int value);
void func_002622C8(void* object);
void func_00267C20(void* widget, int value);
void func_00267C48(void* widget, int value);
int func_001F9D28(void* application);
void func_00262C20(void* object);
void func_00262B78(void* object);
char* func_00164330(void* game, int value);
void func_001637D0(void* game, int value);
void func_001635B8(void* game, int a, int b, void* c);
void func_00266190(void* widget, int value);

#ifdef __cplusplus
}
#endif

#endif /* FE3D_CHAR_CALLEES_H */
