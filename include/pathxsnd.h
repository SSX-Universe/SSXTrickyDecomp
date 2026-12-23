#ifndef PATHXSND_H
#define PATHXSND_H

// The player functions EA PathFinder calls, on the game's side: they are linked in sound/musicsys (the allocation tags
// there name the file libs/pathxSND.c). Plain C names, because the library is C.

typedef struct SNDPLAYOPTS SNDPLAYOPTS;

#ifdef __cplusplus
extern "C" {
#endif

int PATH_milliseconds(void);                       // the time in ms
int func_002231A8(int requests, int priority); // the memory a stream needs
// Descriptive name: Closes a PATH sound slot's bank or stream.
void pathxSND_close(int index);               // closes a player
int func_002234E0(int index);                // whether it can take a request
// Descriptive name: Returns the time left in ms of a PATH sound slot, bank or stream, never below 0.
int GetPathTimeRemaining(int index);                // the time left in its queue
// Descriptive name: Clears the PATH sound slots and starts the timer client and the update task.
void pathxSND_create(int (*timerCallback)(void), void (*callback)(void), void (*shutdown)(void));
// Descriptive name: Removes the timer client and the update task of the PATH sound.
void pathxSND_destroy(void);
// Descriptive name: Releases the hold on a stream slot's request.
void pathxSND_releasehold(int index, int hold);
// Descriptive name: Fades a PATH sound slot to a volume.
int pathxSND_fade(int index, int value, int time); // fades a player's volume
int func_00223B70(int index, int value);           // sets it
// Descriptive name: Pauses or resumes a PATH sound slot through its pitch.
int pathxSND_pause(int index, signed char pause);
// Descriptive name: Stops a PATH sound slot.
int pathxSND_stop(int index); // stops a player
int func_002231D8(const char* path, SNDPLAYOPTS* opts, int requests, int maxchunks, void* mem, int size); // opens a player
int func_00223780(int index, int* played, int* left);

#ifdef __cplusplus
}
#endif

#endif // PATHXSND_H
