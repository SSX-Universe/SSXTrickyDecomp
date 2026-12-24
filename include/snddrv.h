#ifndef SNDDRV_H
#define SNDDRV_H

// The PS2 driver of EA's sound library (snd/ps2/snddrv). Struct and field names are SSX 3's where the use is the
// same; the offsets are from the asm.
#include "dtsencoder.h"
#include "eeasm.h"
#include "eekernel.h"
#include "snd_internal.h"
#include "sndmix.h"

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

// The voice block of the packet buffer.
struct SNDVOICETABLE {
    /* 0x000 */ unsigned long Unknown000; // a bit per SPU voice: its effect send is on
    /* 0x008 */ unsigned char Unknown008; // the reverb mode
    /* 0x009 */ unsigned char Unknown009; // its delay
    /* 0x00A */ unsigned char Unknown00A; // its feedback
    /* 0x00B */ unsigned char Unknown00B; // the effect bus's level
    /* 0x00C */ unsigned char Unknown00C; // the IOP CPU resampling quality
    /* 0x00D */ char Unknown00D[3];
    /* 0x010 */ struct {
        int Unknown0;               // the sample's address and a tag; 0 when silent
        unsigned short Unknown4;    // the pitch
        signed char Unknown6;       // the left and right volumes
        signed char Unknown7;
    } Unknown010[48]; // per SPU voice; the second core's voices start at 24
    /* 0x190 */ struct {
        int Unknown0;
        unsigned short Unknown4;
        signed char Unknown6[5]; // a volume per output channel
        signed char UnknownB;    // the effect send level
    } Unknown190[16]; // per IOP CPU voice
};

// One voice's speaker gains and sample address.
struct SNDDRVVOICE {
    /* 0x00 */ short balances[6]; // a gain per output channel
    /* 0x0C */ int Unknown0C;     // the sample's sound memory address
    /* 0x10 */ short Unknown10;   // the last direction of a 2-speaker panned channel
    /* 0x12 */ short Unknown12;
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
// handler, which ends a transfer and picks the next one.
struct SNDPLATFORMSTATE {
    /* 0x000 */ int Unknown000[5]; // the data SNDDRV_iopcall sends, and the reply
    /* 0x014 */ sceSifClientData sifclient;
    /* 0x03C */ char Unknown03C[4];
    /* 0x040 */ char Unknown040[0x10]; // the block the IOP writes, up to 0x150
    /* 0x050 */ int Unknown050[48];    // the play address of each SPU voice, 0 once it has ended
    /* 0x110 */ int Unknown110[16];    // the frame of each IOP CPU voice, -1 once it has ended
    /* 0x150 */ char Unknown150[4];
    /* 0x154 */ SNDVOICETABLE* pvoicetable;
    /* 0x158 */ unsigned int* ppackethdr;  // the packet buffer's header; [0] gets servertick
    /* 0x15C */ unsigned int* Unknown15C;  // another block that gets servertick
    /* 0x160 */ int lasttransferid;
    /* 0x164 */ volatile unsigned char numtransfers;
    /* 0x165 */ volatile unsigned char nexttransfer; // the transfer SNDDRV_startnexttransfer picked
    // Volatile as the SIF interrupt and the game thread use it. Interrupt: SNDDRV_transferdone clears it
    // (SNDDRV_sifcmdhandler). Game: SNDDRV_kicktransfers reads it, SNDDRV_startnexttransfer sets it (SNDbankadd,
    // SNDPLATFORM_download, SNDDRV_queuedownload, SNDDRV_queuetransfer).
    /* 0x166 */ volatile unsigned char transferactive; // a transfer is on its way
    /* 0x167 */ char Unknown167;
    /* 0x168 */ SNDDRVTRANSFER transfers[28];
    /* 0x328 */ struct {
        int Unknown0;
        void* Unknown4; // 0x1000 bytes of IOP heap, where transfers are staged
        int Unknown8;
        int UnknownC;
    } Unknown328[1];
    /* 0x338 */ SNDDRVVOICE Unknown338[96]; // per voice
    /* 0xAB8 */ unsigned short numsegments;
    /* 0xABA */ unsigned short memlimitlow; // the SPU memory limits, in 64-byte units
    /* 0xABC */ unsigned short memlimithigh;
    /* 0xABE */ unsigned short UnknownABE; // another upper limit: where the reverb's memory starts
    /* 0xAC0 */ SNDDRVSEGMENT* psegments;  // in address order
    /* 0xAC4 */ void (*UnknownAC4)(int flags, int type); // SNDDRV_initfx, once an effect has been set
    /* 0xAC8 */ int threadsema;                          // the sound thread's semaphore
    /* 0xACC */ unsigned char UnknownACC[2]; // the render mode bits of each effect bus
    /* 0xACE */ unsigned short fastramsize;  // the fast RAM work area's size
    /* 0xAD0 */ short framesamples;
    /* 0xAD2 */ unsigned short packetbufused; // bytes of the packet buffer in use
    /* 0xAD4 */ char* ppacketbuf;             // the packet buffer, uncached
    /* 0xAD8 */ int UnknownAD8;               // the tag of the last sample address
    /* 0xADC */ short* pmixout[6];            // each output channel's mix, in the packet buffer
    /* 0xAF4 */ char* UnknownAF4;             // the DTS encoder's input buffers
    /* 0xAF8 */ char* UnknownAF8[6];          // and the one of each channel
    /* 0xB10 */ char* pdtsout;                // the DTS output, in the packet buffer
    /* 0xB14 */ char* pdtsstate;
    /* 0xB18 */ char* pdtswork;
    /* 0xB1C */ int* UnknownB1C;         // the effect block of the packet buffer: a count, then the settings
    /* 0xB20 */ sceSifDmaData transfer;  // the packet buffer's transfer to the IOP
    /* 0xB30 */ int mutex;      // the sound library's mutex semaphore
    /* 0xB34 */ int mutexowner; // the thread holding it, -1 when free
    /* 0xB38 */ int mutexlocks; // how many times that thread has locked it
    /* 0xB3C */ int UnknownB3C[7];       // the DMA registers SNDDRV_sprsave saves
    /* 0xB58 */ void* pscratchsave;      // where the scratchpad is saved
};

// A SIF command from the IOP.
struct SNDDRVSIFCMD {
    /* 0x00 */ char Unknown00[0xC];
    /* 0x0C */ int Unknown0C; // the value
    /* 0x10 */ int Unknown10; // what it is: 0 the packet buffer's address, 2 a finished transfer's id
};

// The transfer request sent to the IOP.
struct SNDDRVREQUEST { // descriptive name
    /* 0x00 */ unsigned char size;
    /* 0x01 */ char Unknown01[0xF];
    /* 0x10 */ int Unknown10;
    /* 0x14 */ int id;
    /* 0x18 */ void* staging;
    /* 0x1C */ int dst;
    /* 0x20 */ unsigned short length;
    /* 0x22 */ char Unknown22[2];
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
    /* 0x08 */ char* Unknown08; // the DTS encoder's input buffers
    /* 0x0C */ unsigned short outputrate;
    /* 0x0E */ unsigned short outputrateiopcpu;
    /* 0x10 */ unsigned char Unknown10; // the number of output channels, 0 below 4
    /* 0x11 */ unsigned char outputlfe;
    /* 0x12 */ unsigned char voicesiopcpu;
};

// Descriptive name: SSX 3 (descriptive): SndDrvPs2 at 0x0050AD00.
extern SNDPLATFORMSTATE SndDrvPs2;
// Descriptive name: SSX 3 (descriptive): snddrvbound at 0x0044DD40.
extern int snddrvbound;               // set once the IOP driver is running
// Descriptive name: The sound thread's stack.
extern char snddrvthreadstack[];            // the sound thread's stack
// Descriptive name: The sound thread's id.
extern int snddrvthreadid;               // the sound thread
// Descriptive name: SSX 3 (descriptive): snddrvthreadparam at 0x0050AC80.
extern struct ThreadParam snddrvthreadparam; // its parameters
// Descriptive name: SSX 3 (descriptive): snddrvsemaparam at 0x0050ACB0.
extern struct SemaParam snddrvsemaparam;  // its semaphore's parameters
// Descriptive name: SSX 3 (descriptive): snddrvinitcmd at 0x0050ACC8.
extern SNDDRVINITCMD snddrvinitcmd;
// Descriptive name: The SIF command handler table.
extern char snddrvsifhandlers[];            // the SIF command handler table
// Descriptive name: The data given to the sound driver's SIF command handler.
extern char snddrvsifdata[];            // the data passed to our handler
extern char D_003B9138[];            // the IOP modules' names, for the module path and for the host
extern char D_003B9148[];
extern char D_003B9178[];
extern char D_003B9188[];
// Descriptive name: SSX 3 (descriptive): snddrvmodulepath at 0x0044DD3C.
extern char* snddrvmodulepath; // the IOP module path prefix
// Descriptive name: Where the sound thread saves VU0's registers.
extern char snddrvvu0save[];            // where the sound thread saves VU0
// Descriptive name: SSX 3 (descriptive): snddrvcmdbuffer at 0x00512B80.
extern char snddrvcmdbuffer[];            // the packet buffer
// Descriptive name: The effect settings used for every effect type but 1.
extern unsigned char snddrvdefaultfx[24]; // the settings (a SNDFXCONFIG with four delays) of any effect type but 1
// Descriptive name: SSX 3 (descriptive): sndreverbmemsize at 0x0044DD48.
extern int sndreverbmemsize[10];           // the memory each reverb mode takes
// Descriptive name: Counts the effect changes.
extern int snddrvfxchanges;               // counts the effect changes
// Descriptive name: SSX 3 (descriptive): sndspkrlayout0 at 0x0044E1C8.
extern SNDDRVSOURCE sndspkrlayout0[6];   // the usual layout
// Descriptive name: SSX 3 (descriptive): sndspkrlayout3 at 0x0044E210.
extern SNDDRVSOURCE sndspkrlayout3[6];   // six channels on two speakers
// Descriptive name: The six channel speaker layout with the two rear channels swapped.
extern SNDDRVSOURCE sndspkrlayout3swapped[6];   // the same with render mode bit 0x40
// Descriptive name: SSX 3 (descriptive): sndspkrlayout5 at 0x0044E240.
extern SNDDRVSOURCE sndspkrlayout5[4];   // four channels on two speakers
// Descriptive name: The four channel speaker layout with the two rear channels swapped.
extern SNDDRVSOURCE sndspkrlayout5swapped[4];   // the same with render mode bit 0x40
// Descriptive name: SSX 3 (descriptive): snddrvlastdma at 0x0044E178.
extern int snddrvlastdma;               // the last SIF transfer
extern char* sndlibauthor;             // the library's author string (SSX 3's sndlibauthor)
// Descriptive name: SSX 3 (descriptive): snddrvmutexparam at 0x0050ACE0.
extern struct SemaParam snddrvmutexparam;  // the mutex's parameters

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
void func_00308C70(void* buffer, int count);                              // sceSifSetCmdBuffer
void sceSifAddCmdHandler(int command, void (*handler)(void* packet, void* data), void* data);
void func_00309088(int mode);                                             // sceSifInitRpc
int func_003096F8(sceSifClientData* client, unsigned int id, int mode);   // sceSifBindRpc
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
int func_002DD3F0(int bus, int level);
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
void SNDDRV_dmatospr(int a, int b, int count, int flags);
void SNDDRV_dmafromspr(int a, int b, int count, int flags);
void SNDDRV_clipsegment(int* start, int* count);
void* SNDPLATFORM_memalloc(int type, int size);
int SNDPLATFORM_memfree(int type, void* mem);
int SNDDRV_memlargest(int* out);
int SNDPLATFORM_filteradd(int key, SNDFILTERDEF* filter);
int SNDPLATFORM_filterremove(int key, int order);
}

#endif
