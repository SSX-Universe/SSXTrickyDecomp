#ifndef UNKNOWN_TU_002307F0_H
#define UNKNOWN_TU_002307F0_H

// The announcer's side of the audio front end: each function here turns a game event into a sentence of the speech
// library. The class's header declares only some of these as methods, so the rest take the audio object as an argument.

#include "common.h"
#include "_Unknown/tu_00167208.h"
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

// The generated sentence functions (0x0022E5A8 to 0x002307F0): each fills in a request from its parameters, bit masks
// of the choices for a word, and returns what the speech library makes of it.
int func_0022E6A8(const int& a, const int& b, const int& c, const int& d, const int& e, int lineA, int lineB,
                  const int& f);
int func_0022E778(int line);
int func_0022E8C0();
int func_0022E8F8(const int& a, const int& b, const int& c, const int& d);
int func_0022E9B8(const int& a, const int& b, const int& c);
int func_0022EA30(const int& a, const int& b, const int& c);
int func_0022EB30();
int func_0022EBB8(const int& a);
int func_0022EC40(const int& a);
int func_0022EC90(const int& a);
int func_0022ECE0(const int& a);
int func_0022ED30(const int& a, const int& b);
int func_0022EDC8();
int func_0022EE00();
int func_0022EE38(const int& a);
int func_0022EE88(const int& a);
int func_0022EED8(const int& a);
int func_0022EF28(const int& a, const int& b, const int& c);
int func_0022EFA0(const int& a, const int& b, const int& c);
int func_0022F068();
int func_0022F0A0();
int func_0022F0D8(const int& a);
int func_0022F128();
int func_0022F160(const int& a);
int func_0022F1B0(const int& a);
int func_0022F200();
int func_0022F238();
int func_0022F270(const int& a);
int func_0022F2F8();
int func_0022F330(const int& a, const int& b);
int func_0022F390(const int& a, const int& b);
int func_0022F3F0(const int& a, const int& b);
int func_0022F450(const int& a, const int& b);
int func_0022F4B0(const int& a, const int& b);
int func_0022F5D0(const int& a);
int func_0022F620(const int& a, const int& b);
int func_0022F680(const int& a, const int& b);
int func_0022F6E0(const int& a);
int func_0022F730(const int& a);
int func_0022F780(const int& a);
int func_0022F7D0(const int& a);
int func_0022F820(const int& a);
int func_0022FA30(const int& a, const int& b);
int func_0022FDA8(int line, const int& a);
int func_0022FE08(int line, const int& a);
int func_0022FE68(int line, const int& a);
int func_0022FEC8(int line, const int& a);
int func_0022FF28(const int& a, const int& b, const int& c, const int& d);
int func_0022FFB0(const int& a, const int& b, const int& c, const int& d, const int& e);
int func_002300C8(const int& a, const int& b, const int& c, const int& d, const int& e);
int func_00230168(const int& a, const int& b);
int func_002301C8(const int& a, const int& b, const int& c);
int func_00230240(const int& a, const int& b, const int& c, const int& d);
int func_002302C8(const int& a, const int& b);
int func_00230388(const int& a, const int& b, const int& c);
int func_00230400(const int& a, const int& b);
int func_00230500(const int& a, const int& b, const int& c, const int& d, const int& e, const int& f);
int func_00230610(const int& a);
int func_00230660(int line, const int& a);

int func_002306C0(const int& a, const int& b);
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
