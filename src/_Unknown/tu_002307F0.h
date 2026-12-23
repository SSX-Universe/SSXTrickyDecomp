#ifndef UNKNOWN_TU_002307F0_H
#define UNKNOWN_TU_002307F0_H

// The announcer's side of the audio front end: each function here turns a game event into a sentence of the speech
// library. The class's header declares only some of these as methods, so the rest take the audio object as an argument.

#include "common.h"
#include "_Unknown/tu_00167208.h"
#include "_Unknown/tu_0022E6A8.h"
#include "sound/bxaudio.h"
#include "main/gamedata.h"

// A line that is spoken as several sentences: its number, then the numbers of the sentences (-1 queues a pause), ended
// by a zero. Size 0x7C.
struct tAudioUnknown7C {
    /* 0x00 */ int Unknown00;
    /* 0x04 */ int Unknown04[30];
};

// SSX 3's inlines of cCircBuffer (src/sound/asyncsys.h there; PSP names).
inline bool Empty(const cCircBuffer* buffer)
{
    return buffer->Head == buffer->Tail;
}
inline void Push(cCircBuffer* buffer, int value)
{
    if ((buffer->Head + 1) % buffer->ArraySize != buffer->Tail) {
        buffer->Array[buffer->Head] = value;
        if (++buffer->Head >= buffer->ArraySize) {
            buffer->Head = 0;
        }
    }
}
inline int Peek(const cCircBuffer* buffer)
{
    if (buffer->Head == buffer->Tail) {
        return -1;
    }
    return buffer->Array[buffer->Tail];
}
inline int Pop(cCircBuffer* buffer) // removes and returns the oldest entry, or -1 when empty
{
    if (buffer->Head == buffer->Tail) {
        return -1;
    }
    int value = buffer->Array[buffer->Tail];
    if (++buffer->Tail >= buffer->ArraySize) {
        buffer->Tail = 0;
    }
    return value;
}

// The dot product of a direction and the first three components of a t4vect.
// Descriptive name: Dot.
inline float Dot(const t3vect& a, const t4vect& b)
{
    return a.Vector.X * b.Vector.X + a.Vector.Y * b.Vector.Y + a.Vector.Z * b.Vector.Z;
}

void func_00235530(int handle); // called when a line ends
void func_0022FD00(int line);
void func_00235BA8(cBXAudio* audio, cBoarder* rider, int line, int queue);

extern "C" {
// The speech system's functions that are still plain assembly.
void func_00228BD8(cBXAudio* audio, int channel, const t4vect* position, void (*callback)(int), int speaker,
                   float value);
void func_00228BB0(cBXAudio* audio, int channel, int value);
int func_00228E10(cBXAudio* audio, int channel);
int func_0022A0C8(cBXAudio* audio, int handle);
int func_0022A278(cBXAudio* audio, int handle);
int func_0022A048(cBXAudio* audio, int handle, int time);
void func_0022A1E0(cBXAudio* audio, int handle, int request);

}

int func_0016BAA8(int a, int b);
void func_00250C10(float angle, float* sine, float* cosine);

extern int D_0032DE88; // the current track number
extern float D_00343998; // how near a camera must be for a rider to be heard
extern const int D_003A2750[10];
extern const int D_003A38E8[3]; // the points a trick needs for each kind of remark
extern const char* D_0034399C; // the narrator's script file

// Whether a line of kind `kind` may be spoken now: random, with chances that depend on how talkative the announcer is.
int func_00235D58(cBXAudio* audio, int kind);

// Tell the sound system about a rider (unnamed; the script commands 17 and 18 call them).
void func_002340B8(cBXAudio* audio, cBoarder* rider);
void func_00234308(cBXAudio* audio, cBoarder* rider);

#endif /* UNKNOWN_TU_002307F0_H */
