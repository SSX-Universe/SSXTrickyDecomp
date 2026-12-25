#ifndef SNDDRV_H
#define SNDDRV_H

// The PS2 driver of EA's sound library (snd/ps2/snddrv). Struct and field names are SSX 3's where the use is the
// same; the offsets are from the asm.
#include "dtsencoder.h"
#include "eeasm.h"
#include "eekernel.h"
#include "snd_internal.h"
#include "sndmix.h"

// The constants' names are descriptive.
#define SPU_COREVOICES 24    // the voices of one of the SPU's two cores
#define SPU_FIRSTUNIT 0x141  // where the SPU memory that can be allocated starts, in 64-byte units
#define SPU_UNITS 0x8000     // and where it ends
#define SPU_MEMSIZE 0x200000
#define PACKETBUFSIZE 0x2C00
#define THREADSTACKSIZE 0x2000
#define MAXTRANSFERS 28      // the queue's length
#define TRANSFERSIZE 0x1000  // the most that one transfer takes
#define SPRDMA_WAIT 0x10000  // SNDDRV_dmatospr, SNDDRV_dmafromspr: wait for the end
#define DMACHCR_START 0x100  // set while a DMA channel is running
#define DTS_INPUTSIZE 0x400  // a channel's 512 samples of a frame
#define DTS_OUTPUTSIZE 0x800 // the encoded frame
#define SNDDRV_RPCID 0x534E44 // "SND"
#define UNCACHED 0x20000000  // added to an address: go around the data cache

// The blocks of the packet buffer.
#define PACKET_HEADER 0
#define PACKET_PCM 1        // each output channel's samples
#define PACKET_FXSEND 2     // the mixer's effect send, when the IOP runs its effect
#define PACKET_VOICES 3     // SNDVOICETABLE
#define PACKET_FXSETTINGS 4 // SNDFXCONFIG
#define PACKET_DTS 5        // the encoded samples
#define PACKET_TAIL 6
#define PACKET_END 7

// SNDDRV_iopcall's functions
#define IOPCALL_START 0 // SNDDRVINITCMD
#define IOPCALL_STOP 1

// SNDDRVSIFCMD::type
#define SIFCMD_PACKETADDR 0   // the value is where the IOP wants the next packet buffer
#define SIFCMD_TRANSFERDONE 2 // the value is the transfer's id

// An RPC client (the SDK's sceSifClientData).
struct sceSifClientData {
    /* 0x00 */ void* paddr; // the SDK's sceSifRpcData header (0x10 bytes)
    /* 0x04 */ unsigned int pid;
    /* 0x08 */ int tid;
    /* 0x0C */ unsigned int mode;
    /* 0x10 */ unsigned int command;
    /* 0x14 */ void* buff;
    /* 0x18 */ void* cbuff;
    /* 0x1C */ void (*func)(void* arg);
    /* 0x20 */ void* para;
    /* 0x24 */ void* serve; // nonzero once the server is bound
};

// A SIF DMA transfer to the IOP (the SDK's sceSifDmaData).
struct sceSifDmaData {
    /* 0x0 */ unsigned int data;
    /* 0x4 */ unsigned int addr;
    /* 0x8 */ unsigned int size;
    /* 0xC */ unsigned int mode;
};

// The voice block of the packet buffer. The members' names are descriptive.
struct SNDVOICETABLE {
    /* 0x000 */ unsigned long fxsends; // a bit per SPU voice: its effect send is on
    /* 0x008 */ unsigned char reverbmode;
    /* 0x009 */ unsigned char reverbdelay;
    /* 0x00A */ unsigned char reverbfeedback;
    /* 0x00B */ unsigned char fxbuslevel;
    /* 0x00C */ unsigned char resamplequality; // of the IOP CPU's voices
    /* 0x010 */ struct {
        int addr;             // the sample's address and a tag that changes with each sound; 0 when silent
        unsigned short pitch; // 4.12 fixed point
        signed char volleft;
        signed char volright;
    } spuvoice[2 * SPU_COREVOICES];
    /* 0x190 */ struct {
        int addr;
        unsigned short pitch;
        signed char vol[5]; // per output channel
        signed char fxlevel;
    } iopcpuvoice[16];
};

// One voice's speaker gains and sample address. The members' names are descriptive.
struct SNDDRVVOICE {
    /* 0x00 */ short balances[6]; // a gain per output channel
    /* 0x0C */ int addr;          // the sample's sound memory address
    /* 0x10 */ short lastleft;    // the last gains of a surround channel, which SNDDRV_mirrorgains picks the signs by
    /* 0x12 */ short lastright;
};

// One queued sound memory transfer.
struct SNDDRVTRANSFER {
    /* 0x0 */ unsigned int id; // 0 for a free slot
    /* 0x4 */ int src;
    /* 0x8 */ int dst;
    /* 0xC */ unsigned short size;
    /* 0xE */ unsigned char priority;
    /* 0xF */ char pad;
};

// One allocated block of SPU memory, in 64-byte units.
struct SNDDRVSEGMENT {
    /* 0x0 */ unsigned short start;
    /* 0x2 */ unsigned short size;
};

// The driver's state. mutex, mutexowner and mutexlocks are shared by the sound thread and the game: the SNDI_mutex
// functions read them through a volatile pointer. numtransfers and nexttransfer are shared with the SIF interrupt
// handler, which ends a transfer and picks the next one. The members' names are descriptive.
struct SNDPLATFORMSTATE {
    /* 0x000 */ int rpcbuf[5]; // the data SNDDRV_iopcall sends, and the reply
    /* 0x014 */ sceSifClientData sifclient;
    /* 0x03C */ char Unknown03C[4]; // nothing uses it
    /* 0x040 */ char iopstatus[0x10]; // the start of what the IOP writes each frame, up to 0x150
    /* 0x050 */ int spuplayaddr[2 * SPU_COREVOICES]; // where each SPU voice is, 0 once it has ended
    /* 0x110 */ int iopcpuframe[16]; // the frame each IOP CPU voice has reached, -1 once it has ended
    /* 0x150 */ char Unknown150[4]; // nothing uses it
    /* 0x154 */ SNDVOICETABLE* pvoicetable;
    /* 0x158 */ unsigned int* ppackethdr; // the packet buffer's header; [0] gets servertick
    /* 0x15C */ unsigned int* ppackettail; // the PACKET_TAIL block, which gets it as well
    // Volatile as retail loads it again right after storing it (0x2DE160); SSX 3 has it so too.
    /* 0x160 */ volatile int lasttransferid;
    /* 0x164 */ volatile unsigned char numtransfers;
    /* 0x165 */ volatile unsigned char nexttransfer; // the transfer SNDDRV_startnexttransfer picked
    // Volatile as the SIF interrupt and the game thread use it. Interrupt: SNDDRV_transferdone clears it
    // (SNDDRV_sifcmdhandler). Game: SNDDRV_kicktransfers reads it, SNDDRV_startnexttransfer sets it (SNDbankadd,
    // SNDPLATFORM_download, SNDDRV_queuedownload, SNDDRV_queuetransfer).
    /* 0x166 */ volatile unsigned char transferactive; // a transfer is on its way
    /* 0x168 */ SNDDRVTRANSFER transfers[MAXTRANSFERS];
    /* 0x328 */ struct {
        int Unknown0; // nothing uses it
        void* pbuf; // TRANSFERSIZE bytes of IOP heap that a transfer to the SPU goes through
        int Unknown8; // nothing uses it
        int UnknownC; // set to 0 with the buffer
    } staging[1];
    /* 0x338 */ SNDDRVVOICE voice[96];
    /* 0xAB8 */ unsigned short numsegments;
    /* 0xABA */ unsigned short memlimitlow; // the SPU memory limits, in 64-byte units
    /* 0xABC */ unsigned short memlimithigh;
    /* 0xABE */ unsigned short memlimitreverb; // where the reverb's memory starts
    /* 0xAC0 */ SNDDRVSEGMENT* psegments;  // in address order
    /* 0xAC4 */ void (*initfx)(int flags, int type); // SNDDRV_initfx, once an effect has been set
    /* 0xAC8 */ int threadsema;                     // the sound thread's semaphore
    /* 0xACC */ unsigned char fxflags[2];    // each effect bus's FXFLAG_... bits
    /* 0xACE */ unsigned short fastramsize; // the fast RAM work area's size
    /* 0xAD0 */ short framesamples;
    /* 0xAD2 */ unsigned short packetbufused; // bytes of the packet buffer in use
    /* 0xAD4 */ char* ppacketbuf;             // the packet buffer, uncached
    /* 0xAD8 */ int addrtag;                  // the tag of the last sample address
    /* 0xADC */ short* pmixout[6];            // each output channel's mix, in the packet buffer
    /* 0xAF4 */ char* pdtsinbuf;             // the DTS encoder's input buffers
    /* 0xAF8 */ char* pdtsin[6];             // and the one of each channel
    /* 0xB10 */ char* pdtsout;                // the DTS output, in the packet buffer
    /* 0xB14 */ char* pdtsstate;
    /* 0xB18 */ char* pdtswork;
    /* 0xB1C */ int* piopfx;             // the effect block of the packet buffer: a count, then the settings
    /* 0xB20 */ sceSifDmaData transfer;  // the packet buffer's transfer to the IOP
    /* 0xB30 */ int mutex;      // the sound library's mutex semaphore
    /* 0xB34 */ int mutexowner; // the thread holding it, -1 when free
    /* 0xB38 */ int mutexlocks; // how many times that thread has locked it
    /* 0xB3C */ int dmaregs[7];          // the DMA registers SNDDRV_sprsave saves
    /* 0xB58 */ void* pscratchsave;      // where the scratchpad is saved
};

// A SIF command from the IOP. The members' names are descriptive.
struct SNDDRVSIFCMD {
    /* 0x00 */ char Unknown00[0xC]; // nothing uses it
    /* 0x0C */ int value;
    /* 0x10 */ int type; // SIFCMD_...
};

// The transfer request sent to the IOP.
struct SNDDRVREQUEST { // descriptive name
    /* 0x00 */ unsigned char size;
    /* 0x01 */ char Unknown01[0xF]; // nothing uses it
    /* 0x10 */ int type; // always 1
    /* 0x14 */ int id;
    /* 0x18 */ void* staging;
    /* 0x1C */ int dst;
    /* 0x20 */ unsigned short length;
};

// The speaker direction and level of a sound's channel, for a way of laying them out.
struct SNDDRVSOURCE { // descriptive name
    /* 0x0 */ short azimuth;
    /* 0x2 */ short level;
};

// The command that starts the IOP driver.
struct SNDDRVINITCMD { // descriptive name
    /* 0x00 */ int version;
    /* 0x04 */ void* reply;  // the block the IOP writes
    /* 0x08 */ char* pdtsinbuf; // the DTS encoder's input buffers
    /* 0x0C */ unsigned short outputrate;
    /* 0x0E */ unsigned short outputrateiopcpu;
    /* 0x10 */ unsigned char dtschannels; // 0 without DTS
    /* 0x11 */ unsigned char outputlfe;
    /* 0x12 */ unsigned char voicesiopcpu;
};

// The names of the driver's globals are descriptive, but for sndlibauthor.
extern SNDPLATFORMSTATE SndDrvPs2;
extern int snddrvbound; // set once the IOP driver is running
extern char snddrvthreadstack[]; // the sound thread's stack
extern int snddrvthreadid; // the sound thread
extern char* snddrvmodulepath; // the IOP module path prefix
extern char snddrvvu0save[]; // where the sound thread saves VU0
extern char snddrvcmdbuffer[]; // the packet buffer
extern unsigned char snddrvdefaultfx[24]; // the settings (a SNDFXCONFIG with four delays) of every effect type but FXTYPE_CUSTOM
extern int sndreverbmemsize[10]; // the memory each reverb mode takes
extern int snddrvfxchanges; // counts the effect changes
extern SNDDRVSOURCE sndspkrlayout0[6]; // the usual layout
extern SNDDRVSOURCE sndspkrlayout3[6]; // six channels on two speakers
extern SNDDRVSOURCE sndspkrlayout3swapped[6]; // the same for RENDERMODE_SURROUND, with the rear channels swapped
extern SNDDRVSOURCE sndspkrlayout5[4]; // four channels on two speakers
extern SNDDRVSOURCE sndspkrlayout5swapped[4]; // the same for RENDERMODE_SURROUND, with the rear channels swapped
extern int snddrvlastdma; // the last SIF transfer
extern char* sndlibauthor; // the library's author string (SSX 3's sndlibauthor)

int SNDPLATFORM_init(void);
int SNDPLATFORM_outputcaps(void);
int SNDPLATFORM_outputset(void);
int SNDPLATFORM_restore(void);
void SNDPLATFORM_setvol(int key);
int SNDPLATFORM_timemult(int key, int timemult);
void SNDPLATFORM_lowpass(int key, int cutoff);
void SNDPLATFORM_set3dpos(int key);
int SNDPLATFORM_getcurframe(int key);
int SNDPLATFORM_memlimits(int low, int high);
void SNDI_mutexalloc(void);
void SNDI_mutexfree(void);
void SNDI_mutexlock(void);
void SNDI_mutexunlock(void);

void SNDSYSI_timerservice(int hz);  // the library's timer service

extern "C" {
void sceSifSetCmdBuffer(void* buffer, int count);
void sceSifAddCmdHandler(int command, void (*handler)(void* packet, void* data), void* data);
void sceSifInitRpc(int mode);
int sceSifBindRpc(sceSifClientData* client, unsigned int id, int mode);
void sceSifInitIopHeap(void);
int ps2sdk__sceSifLoadModule(const char* path, int argc, const char* argv);
int ChangeThreadPriority(int thread, int priority);
unsigned int sceSifSetDma(sceSifDmaData* transfer, int count);
unsigned int isceSifSetDma(sceSifDmaData* transfer, int count);
int sceSifDmaStat(unsigned int id);
int isceSifDmaStat(unsigned int id);
int iFlushCache(int mode);
int sceSifCallRpc(sceSifClientData* client, unsigned int number, unsigned int mode, void* send, int sendSize,
                  void* receive, int receiveSize, void (*endFunction)(void*), void* endParameter);
unsigned int sceSifSendCmd(int command, void* packet, int packetSize, void* src, void* dst, int size);
unsigned int isceSifSendCmd(int command, void* packet, int packetSize, void* src, void* dst, int size);
void* sceSifAllocIopHeap(int size);
int sceSifFreeSysMemory(void* mem);

void SNDSYS_entercritical(void);    // enters the library's critical section
void SNDSYS_leavecritical(void);    // leaves it
void SNDDRV_vu0setmacflags(int flags);
void SNDDRV_vu0save(void* buf);
void SNDDRV_vu0restore(void* buf);
void SNDDRV_sprsave(void);
void SNDDRV_sprrestore(void);
int SNDDRV_iopcall(int number, void* source, int size);
void SNDDRV_freegroupvoice(int voice);
void SNDDRV_freeendedvoices(void);
void SNDDRV_sifcmdhandler(void* packet, void* data);
void SNDDRV_strcat(unsigned char* dest, const unsigned char* src);
void SNDDRV_initpacketbuffer(void);
void SNDDRV_thread(void* arg);
void SNDDRV_setcliplevel(int key, int level);
void SNDPLATFORM_highpass(int key, int cutoff);
void SNDDRV_setupiopfx(int type);
void SNDDRV_reverbmode(unsigned int setting, int delay, int feedback);
void SNDDRV_initfx(int flags, int type);
int SNDDRV_resetfx(int flags);
int SNDDRV_setfxbuslevel(int bus, int level); // descriptive name
void SNDDRV_mirrorgains(int angle, short* x, short* y, int dx, int dy);
int SNDPLATFORM_download(int type, void* src, void* dst, int size);
int SNDPLATFORM_downloadcomplete(int id);
void SNDDRV_startnexttransfer(int inInterrupt);
void SNDDRV_kicktransfers(int inInterrupt);
int SNDDRV_queuetransfer(int type, int src, int dst, int size, int priority);
int SNDDRV_queuedownload(int type, int src, int dst, int size, int priority);
int SNDDRV_waittransfer(int id);
void SNDDRV_transferdone(int id);
void SNDDRV_sendblock(void* data, void* addr, int size, int inInterrupt);
void SNDDRV_dmatospr(int source, int dest, int count, int flags);
void SNDDRV_dmafromspr(int source, int dest, int count, int flags);
void SNDDRV_clipsegment(int* start, int* count);
void* SNDPLATFORM_memalloc(int type, int size);
int SNDPLATFORM_memfree(int type, void* mem);
int SNDDRV_memlargest(int* out);
int SNDPLATFORM_filteradd(int key, SNDFILTERDEF* filter);
int SNDPLATFORM_filterremove(int key, int order);
}

#endif
