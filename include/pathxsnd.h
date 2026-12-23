#ifndef PATHXSND_H
#define PATHXSND_H

// The player functions EA PathFinder calls, on the game's side: they are linked in sound/musicsys (the allocation tags
// there name the file libs/pathxSND.c). Plain C names, because the library is C.

typedef struct SNDPLAYOPTS SNDPLAYOPTS;

#ifdef __cplusplus
extern "C" {
#endif

int func_00223158(void);                       // the time in ms
int func_002231A8(int requests, int priority); // the memory a stream needs
void func_00223450(int index);               // closes a player
int func_002234E0(int index);                // whether it can take a request
int func_002235A0(int index);                // the time left in its queue
void func_00223648(int (*timerCallback)(void), void (*callback)(void), void (*shutdown)(void));
void func_00223710(void);
void func_00223A90(int index, int hold);
int func_00223AC0(int index, int value, int time); // fades a player's volume
int func_00223B70(int index, int value);           // sets it
int func_00223B78(int index, signed char pause);
int func_00223C40(int index); // stops a player
int func_002231D8(const char* path, SNDPLAYOPTS* opts, int requests, int maxchunks, void* mem, int size); // opens a player
int func_00223780(int index, int* played, int* left);

#ifdef __cplusplus
}
#endif

#endif // PATHXSND_H
