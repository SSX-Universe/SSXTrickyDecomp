#include "common.h"

#ifdef SKIP_ASM
#include "eeregs.h"
#include "snddrv.h"
#include "string.h"

// The voices count through the SPU's, the IOP CPU's and then the mixer's: this is the number of the mixer's first one.
#define VOICES_BEFORE_MIXER (sndgs.sso.set.voicesspu + sndgs.sso.set.voicesiopcpu)

// The names of these are descriptive.

static struct ThreadParam snddrvthreadparam; // the sound thread's parameters
static struct SemaParam snddrvsemaparam;     // its semaphore's parameters
static SNDDRVINITCMD snddrvinitcmd;
static struct SemaParam snddrvmutexparam; // the mutex's parameters
static char snddrvsifhandlers[0x80] __attribute__((aligned(16))); // the SIF command handler table
static char snddrvsifdata[0x30];                              // the data passed to our handler
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDDRV_vu0setmacflags);
#ifdef SKIP_ASM
// Hand-written asm in part in retail (see doc/evidence/handwritten_asm.tsv): inline asm.
// Recreates saved VU0 MAC flags with one vector multiply that sets them: each lane's operands are picked by its zero
// and overflow or underflow bits, and the second one is negated for the sign bit.
void SNDDRV_vu0setmacflags(int flags)
{
    float lhs[4] __attribute__((aligned(16)));
    float rhs[4] __attribute__((aligned(16)));
    int i;

    for (i = 0; i < 4; i++) {
        float value;
        if ((flags & 0x8800) == 0) {
            value = 0.0f;
            if (!(flags & 8)) {
                value = 1.0f;
            }
        } else {
            value = 1e-30f;
            if (!(flags & 8)) {
                value = 1e30f;
            }
        }
        lhs[i] = value;
        if (flags & 0x80) {
            value = -value;
        }
        rhs[i] = value;
        flags <<= 1;
    }
    __asm__ __volatile__("lqc2       $vf1, %0\n"
                         "lqc2       $vf2, %1\n"
                         "vmul.xyzw  $vf1, $vf1, $vf2\n"
                         "vnop\n"
                         "vnop\n"
                         "vnop\n"
                         :
                         : "m"(lhs[0]), "m"(rhs[0]));
}
#endif

// Hand-written asm in retail (see doc/evidence/handwritten_asm.tsv): inline asm.
INCLUDE_ASM("snd/ps2/snddrv", SNDDRV_vu0save);
#ifdef SKIP_ASM
// Saves the VU0 registers (vf1 to vf31, the accumulator and the MAC flags) before the sound thread uses VU0.
void SNDDRV_vu0save(void* buf)
{
    __asm__ volatile(".set push\n"
                     ".set noreorder\n"
                     "daddu      $8, %0, $0\n"
                     "cfc2.i     $9, $vi17\n"
                     "sqc2       $vf1, 0x0($8)\n"
                     "sqc2       $vf2, 0x10($8)\n"
                     "sw         $9, 0x200($8)\n"
                     "sqc2       $vf3, 0x20($8)\n"
                     "sqc2       $vf4, 0x30($8)\n"
                     "ctc2.ni    $9, $vi16\n"
                     "sqc2       $vf5, 0x40($8)\n"
                     "sqc2       $vf6, 0x50($8)\n"
                     "sw         $9, 0x204($8)\n"
                     "sqc2       $vf7, 0x60($8)\n"
                     "sqc2       $vf8, 0x70($8)\n"
                     "vmaddx.xyzw $vf1, $vf0, $vf0x\n"
                     "sqc2       $vf9, 0x80($8)\n"
                     "sqc2       $vf10, 0x90($8)\n"
                     "sqc2       $vf11, 0xA0($8)\n"
                     "sqc2       $vf12, 0xB0($8)\n"
                     "sqc2       $vf13, 0xC0($8)\n"
                     "sqc2       $vf14, 0xD0($8)\n"
                     "sqc2       $vf15, 0xE0($8)\n"
                     "sqc2       $vf16, 0xF0($8)\n"
                     "sqc2       $vf17, 0x100($8)\n"
                     "sqc2       $vf18, 0x110($8)\n"
                     "sqc2       $vf19, 0x120($8)\n"
                     "sqc2       $vf20, 0x130($8)\n"
                     "sqc2       $vf21, 0x140($8)\n"
                     "sqc2       $vf22, 0x150($8)\n"
                     "sqc2       $vf23, 0x160($8)\n"
                     "sqc2       $vf24, 0x170($8)\n"
                     "sqc2       $vf25, 0x180($8)\n"
                     "sqc2       $vf26, 0x190($8)\n"
                     "sqc2       $vf27, 0x1A0($8)\n"
                     "sqc2       $vf28, 0x1B0($8)\n"
                     "sqc2       $vf29, 0x1C0($8)\n"
                     "sqc2       $vf30, 0x1D0($8)\n"
                     "sqc2       $vf31, 0x1E0($8)\n"
                     "sqc2       $vf1, 0x1F0($8)\n"
                     ".set pop\n"
                     :
                     : "r"(buf)
                     : "$8", "$9", "memory");
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDDRV_vu0restore);
#ifdef SKIP_ASM
// Hand-written asm in part in retail (see doc/evidence/handwritten_asm.tsv): inline asm.
// Puts the VU0 registers SNDDRV_vu0save saved back.
void SNDDRV_vu0restore(void* buf)
{
    __asm__ __volatile__(".set push\n"
                         ".set noreorder\n"
                         "daddu      $8, %0, $0\n"
                         "lqc2       $vf1, 0x1F0($8)\n"
                         "vaddax.xyzw ACC, $vf1, $vf0x\n"
                         "lqc2       $vf1, 0x0($8)\n"
                         "lqc2       $vf2, 0x10($8)\n"
                         "lqc2       $vf3, 0x20($8)\n"
                         "lqc2       $vf4, 0x30($8)\n"
                         "lqc2       $vf5, 0x40($8)\n"
                         "lqc2       $vf6, 0x50($8)\n"
                         ".set pop\n"
                         :
                         : "r"(buf)
                         : "$8", "$9", "memory");
    SNDDRV_vu0setmacflags(static_cast<int*>(buf)[0x80]);
    __asm__ __volatile__(".set push\n"
                         ".set noreorder\n"
                         "daddu      $8, %0, $0\n"
                         "lqc2       $vf7, 0x60($8)\n"
                         "lqc2       $vf8, 0x70($8)\n"
                         "lqc2       $vf9, 0x80($8)\n"
                         "lqc2       $vf10, 0x90($8)\n"
                         "lqc2       $vf11, 0xA0($8)\n"
                         "lqc2       $vf12, 0xB0($8)\n"
                         "lw         $9, 0x204($8)\n"
                         "lqc2       $vf13, 0xC0($8)\n"
                         "lqc2       $vf14, 0xD0($8)\n"
                         "ctc2.ni    $9, $vi16\n"
                         "lqc2       $vf15, 0xE0($8)\n"
                         "lqc2       $vf16, 0xF0($8)\n"
                         "lqc2       $vf17, 0x100($8)\n"
                         "lqc2       $vf18, 0x110($8)\n"
                         "lqc2       $vf19, 0x120($8)\n"
                         "lqc2       $vf20, 0x130($8)\n"
                         "lqc2       $vf21, 0x140($8)\n"
                         "lqc2       $vf22, 0x150($8)\n"
                         "lqc2       $vf23, 0x160($8)\n"
                         "lqc2       $vf24, 0x170($8)\n"
                         "lqc2       $vf25, 0x180($8)\n"
                         "lqc2       $vf26, 0x190($8)\n"
                         "lqc2       $vf27, 0x1A0($8)\n"
                         "lqc2       $vf28, 0x1B0($8)\n"
                         "lqc2       $vf29, 0x1C0($8)\n"
                         "lqc2       $vf30, 0x1D0($8)\n"
                         "lqc2       $vf31, 0x1E0($8)\n"
                         ".set pop\n"
                         :
                         : "r"(buf)
                         : "$8", "$9", "memory");
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDDRV_sprsave);
#ifdef SKIP_ASM
// Saves the scratchpad's work area and the DMA channel registers.
void SNDDRV_sprsave(void)
{
    SndDrvPs2.dmaregs[0] = *D8_MADR;
    SndDrvPs2.dmaregs[1] = *D8_SADR;
    SndDrvPs2.dmaregs[2] = *D8_QWC;
    SndDrvPs2.dmaregs[3] = *D9_MADR;
    SndDrvPs2.dmaregs[4] = *D9_TADR;
    SndDrvPs2.dmaregs[5] = *D9_SADR;
    SndDrvPs2.dmaregs[6] = *D9_QWC;
    SNDDRV_dmafromspr(sndgs.sso.set.fastramaddr, reinterpret_cast<int>(SndDrvPs2.pscratchsave),
                      SndDrvPs2.fastramsize >> 4, SPRDMA_WAIT);
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDDRV_sprrestore);
#ifdef SKIP_ASM
// Puts back what SNDDRV_sprsave saved.
void SNDDRV_sprrestore(void)
{
    SNDDRV_dmatospr(reinterpret_cast<int>(SndDrvPs2.pscratchsave), sndgs.sso.set.fastramaddr,
                    SndDrvPs2.fastramsize >> 4, SPRDMA_WAIT);
    *D8_MADR = SndDrvPs2.dmaregs[0];
    *D8_SADR = SndDrvPs2.dmaregs[1];
    *D8_QWC = SndDrvPs2.dmaregs[2];
    *D9_MADR = SndDrvPs2.dmaregs[3];
    *D9_TADR = SndDrvPs2.dmaregs[4];
    *D9_SADR = SndDrvPs2.dmaregs[5];
    *D9_QWC = SndDrvPs2.dmaregs[6];
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDDRV_iopcall);
#ifdef SKIP_ASM
// Calls a function of the IOP driver with size bytes of data and returns its reply.
int SNDDRV_iopcall(int number, void* source, int size)
{
    if (size != 0) {
        SNDI_memcpy(SndDrvPs2.rpcbuf, source, size);
    }
    sceSifCallRpc(&SndDrvPs2.sifclient, number, 0, SndDrvPs2.rpcbuf, size, SndDrvPs2.rpcbuf, 4, 0, 0);
    return SndDrvPs2.rpcbuf[0];
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDDRV_freegroupvoice);
#ifdef SKIP_ASM
// Frees a software mixer voice, given by its mixer index (the mixer's voice-done callback).
void SNDDRV_freegroupvoice(int voice)
{
    voice += sndgs.sso.set.voicesspu;
    voice += sndgs.sso.set.voicesiopcpu;
    SNDVOICEI_free(voice);
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDPLATFORM_getvoicerange__FiPiT1);
#ifdef SKIP_ASM
// Gives the first voice, and the end, of the voices that play a kind of render mode.
void SNDPLATFORM_getvoicerange(int rendermode, int* first, int* end)
{
    if (rendermode & RENDERMODE_SPU) {
        *first = 0;
        *end = sndgs.sso.set.voicesspu;
    } else if (rendermode & RENDERMODE_IOPCPU) {
        *first = sndgs.sso.set.voicesspu;
        *end = sndgs.sso.set.voicesspu + sndgs.sso.set.voicesiopcpu;
    } else if (rendermode & RENDERMODE_MAINCPU) {
        *first = sndgs.sso.set.voicesspu + sndgs.sso.set.voicesiopcpu;
        *end = sndgs.voicestotal;
    }
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDPLATFORM_outputcaps__Fv);
#ifdef SKIP_ASM
// Fills in the output capabilities and the default settings. Returns 0.
int SNDPLATFORM_outputcaps()
{
    sndgs.sso.cap.Unknown0C = 0;
    sndgs.sso.cap.outputratemax = 48000;
    sndgs.sso.cap.voicesmaincpumax = 32;
    sndgs.sso.cap.voicesiopcpumax = 16;
    sndgs.sso.cap.voicesspumax = 48;
    sndgs.sso.cap.outputratemin = 24000;
    sndgs.sso.cap.outputchannelsmin = 1;
    sndgs.sso.cap.outputchannelsmax = 5;
    sndgs.sso.set.outputspdifmode = SPDIF_PCM;
    sndgs.sso.cap.numrendermodes = 6;
    sndgs.sso.cap.rendermode[0] = RENDERMODE_SPU | RENDERMODE_PAN;
    sndgs.sso.cap.rendermode[1] = RENDERMODE_MAINCPU | RENDERMODE_PAN;
    sndgs.sso.cap.rendermode[3] = RENDERMODE_SPU | RENDERMODE_SURROUND;
    sndgs.sso.cap.rendermode[4] = RENDERMODE_MAINCPU | RENDERMODE_SURROUND;
    sndgs.sso.set.Unknown14 = 0;
    sndgs.sso.cap.rendermode[2] = RENDERMODE_IOPCPU | RENDERMODE_PAN;
    sndgs.sso.set.Unknown12 = 0;
    sndgs.sso.set.voicesmaincpu = 8;
    sndgs.sso.cap.rendermode[5] = RENDERMODE_IOPCPU | RENDERMODE_SURROUND;
    sndgs.sso.set.voicesiopcpu = 8;
    sndgs.sso.set.numrendermodes = 3;
    sndgs.sso.set.maxstreams = 8;
    sndgs.sso.set.rendermode[0] = RENDERMODE_SPU | RENDERMODE_PAN;
    sndgs.sso.set.rendermode[1] = RENDERMODE_MAINCPU | RENDERMODE_PAN;
    sndgs.sso.set.rendermode[2] = RENDERMODE_IOPCPU | RENDERMODE_PAN;
    sndgs.sso.set.outputrate = 48000;
    sndgs.sso.set.outputrateiopcpu = 48000;
    sndgs.sso.set.voicesspu = 48;
    sndgs.sso.set.loadiopmodules = 1;
    sndgs.sso.set.outputchannels = 2;
    sndgs.sso.set.iopmodulepath = snddrvmodulepath;
    sndgs.sso.set.routemaincpufxtoiopcpu = 0;
    sndgs.sso.set.resamplequality = 25;
    sndgs.sso.set.virtualspkrcfg3d[0][0] = AZIMUTH(0);
    sndgs.sso.set.iopcpuresamplequality = 25;
    sndgs.sso.set.virtualspkrcfg3d[1][0] = AZIMUTH(90);
    sndgs.sso.set.virtualspkrcfg3d[1][1] = AZIMUTH(270);
    sndgs.sso.set.virtualspkrcfg3d[2][0] = AZIMUTH(60);
    sndgs.sso.set.virtualspkrcfg3d[2][1] = AZIMUTH(180);
    sndgs.sso.set.virtualspkrcfg3d[3][0] = AZIMUTH(45);
    sndgs.sso.set.virtualspkrcfg3d[3][1] = AZIMUTH(135);
    sndgs.sso.set.virtualspkrcfg3d[3][2] = AZIMUTH(225);
    sndgs.sso.set.virtualspkrcfg3d[2][2] = AZIMUTH(300);
    sndgs.sso.set.virtualspkrcfg3d[3][3] = AZIMUTH(315);
    sndgs.sso.set.virtualspkrcfg3d[4][1] = AZIMUTH(45);
    sndgs.sso.set.virtualspkrcfg3d[4][0] = AZIMUTH(0);
    sndgs.sso.set.virtualspkrcfg3d[4][2] = AZIMUTH(135);
    sndgs.sso.set.virtualspkrcfg3d[4][3] = AZIMUTH(225);
    sndgs.sso.set.virtualspkrcfg3d[4][4] = AZIMUTH(315);
    return 0;
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDPLATFORM_outputset__Fv);
#ifdef SKIP_ASM
// Applies the output settings: clamps them to what the hardware can do, then, once the library is running, takes over
// only the ones that may still change. Returns 0.
int SNDPLATFORM_outputset()
{
    SNDSYSSET set = getSndGlobals()->sso.set;
    int i;

    if (getSndGlobals()->installed) {
        getSndGlobals()->sso.set = getSndGlobals()->prevset;
        if (getSndGlobals()->prevset.outputspdifmode != set.outputspdifmode) {
            return 0;
        }
    }
    if (set.outputrate <= 24000) {
        set.outputrate = 24000;
    } else if (set.outputrate <= 36000) {
        set.outputrate = 36000;
    } else {
        set.outputrate = 48000;
    }
    if (set.outputrateiopcpu <= 24000) {
        set.outputrateiopcpu = 24000;
    } else if (set.outputrateiopcpu <= 36000) {
        set.outputrateiopcpu = 36000;
    } else {
        set.outputrateiopcpu = 48000;
    }
    if (set.outputspdifmode & SPDIF_DTS) {
        set.voicesspu = SPU_COREVOICES; // the second core plays the rear channels
        if (set.outputchannels < 4) {
            set.outputchannels = 4;
        }
    }
    if (set.outputspdifmode & SPDIF_PCM) {
        if (set.outputchannels >= 3) {
            set.outputchannels = 2;
        }
        set.outputlfe = 0;
    }
    if (set.dtsquality > 100) {
        set.dtsquality = 100;
    }
    if (set.outputchannels < getSndGlobals()->sso.cap.outputchannelsmin) {
        set.outputchannels = getSndGlobals()->sso.cap.outputchannelsmin;
    } else if (set.outputchannels > getSndGlobals()->sso.cap.outputchannelsmax) {
        set.outputchannels = getSndGlobals()->sso.cap.outputchannelsmax;
    }
    if (set.outputchannels == 5) {
        set.outputlfe = 1;
    } else {
        set.outputlfe = 0;
    }
    if (set.voicesmaincpu > getSndGlobals()->sso.cap.voicesmaincpumax) {
        set.voicesmaincpu = getSndGlobals()->sso.cap.voicesmaincpumax;
    }
    if (set.voicesiopcpu > getSndGlobals()->sso.cap.voicesiopcpumax) {
        set.voicesiopcpu = getSndGlobals()->sso.cap.voicesiopcpumax;
    }
    if (set.voicesspu > getSndGlobals()->sso.cap.voicesspumax) {
        set.voicesspu = getSndGlobals()->sso.cap.voicesspumax;
    }
    if (set.maxstreams > 32) {
        set.maxstreams = 32;
    }
    MIX_setresamplequality(set.resamplequality);
    if (getSndGlobals()->sso.set.fastramaddr != 0 && (set.fastramaddr & 15)) {
        set.fastramaddr = ((set.fastramaddr + 15) >> 4) << 4;
        set.fastramsize -= 16;
    }
    if (getSndGlobals()->installed) {
        getSndGlobals()->sso.set.resamplequality = set.resamplequality;
        getSndGlobals()->sso.set.iopcpuresamplequality = set.iopcpuresamplequality;
        SndDrvPs2.pvoicetable->resamplequality = set.iopcpuresamplequality;
        if (getSndGlobals()->prevset.outputchannels != set.outputchannels) {
            getSndGlobals()->sso.set.outputchannels = set.outputchannels;
            for (i = 0; i < getSndGlobals()->voicestotal; i++) {
                if (getSndGlobals()->chan[i].status == 1 && getSndGlobals()->chan[i].masterchan < 0) {
                    SNDPLATFORM_set3dpos(i);
                }
            }
        }
    } else {
        getSndGlobals()->voicestotal = set.voicesmaincpu + set.voicesiopcpu + set.voicesspu;
        getSndGlobals()->sso.set = set;
    }
    return 0;
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDDRV_freeendedvoices);
#ifdef SKIP_ASM
// Frees the hardware voices whose sound has ended on the IOP.
void SNDDRV_freeendedvoices(void)
{
    int i;
    int j;
    int voice;

    for (i = 0; i < sndgs.sso.set.voicesspu; i++) {
        if (SndDrvPs2.pvoicetable->spuvoice[i].addr != 0 && sndgs.chan[i].masterchan == -1 &&
            SndDrvPs2.spuplayaddr[i] == 0 && sndgs.chan[i].timestamp + 5 < sndgs.audiotick) {
            for (j = 0; j < sndgs.chan[i].numchan; j++) {
                voice = sndgs.chan[i].voices[j];
                SndDrvPs2.pvoicetable->spuvoice[voice].addr = 0;
                SNDVOICEI_free(voice);
                if (sndgs.sso.set.outputspdifmode == SPDIF_DTS) {
                    SndDrvPs2.pvoicetable->spuvoice[voice + SPU_COREVOICES].addr = 0;
                }
            }
        }
    }
    for (i = 0; i < sndgs.sso.set.voicesiopcpu; i++) {
        if (SndDrvPs2.pvoicetable->iopcpuvoice[i].addr != 0 &&
            sndgs.chan[i + sndgs.sso.set.voicesspu].masterchan == -1 && SndDrvPs2.iopcpuframe[i] == -1 &&
            sndgs.chan[i + sndgs.sso.set.voicesspu].timestamp + 5 < sndgs.audiotick) {
            for (j = 0; j < sndgs.chan[i + sndgs.sso.set.voicesspu].numchan; j++) {
                voice = sndgs.chan[i + sndgs.sso.set.voicesspu].voices[j];
                SndDrvPs2.pvoicetable->iopcpuvoice[voice - sndgs.sso.set.voicesspu].addr = 0;
                SNDVOICEI_free(voice);
            }
        }
    }
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDDRV_sifcmdhandler);
#ifdef SKIP_ASM
// The SIF command handler: a finished transfer frees its queue slot; the packet buffer's address is kept and wakes the
// sound thread.
void SNDDRV_sifcmdhandler(void* packet, void* data)
{
    SNDDRVSIFCMD* message = static_cast<SNDDRVSIFCMD*>(packet);

    switch (message->type) {
    case SIFCMD_TRANSFERDONE:
        SNDDRV_transferdone(message->value);
        break;
    case SIFCMD_PACKETADDR:
        SndDrvPs2.transfer.addr = message->value;
        iSignalSema(SndDrvPs2.threadsema);
        break;
    case 3:
        break;
    }
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDDRV_strcat);
#ifdef SKIP_ASM
// strcat without a return value.
void SNDDRV_strcat(unsigned char* dest, const unsigned char* src)
{
    while (*dest) {
        dest++;
    }
    while (*src) {
        *dest++ = *src++;
    }
    *dest = 0;
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDDRV_initpacketbuffer);
#ifdef SKIP_ASM
// Descriptive name: takes the next bytes of the packet buffer and returns where they start. The PCM block's header is
// taken with it and filled in; the effect and DTS blocks have one of the same size that stays empty. The match needs four
// other blocks written out.
static inline char* packetalloc(int size)
{
    char* block = SndDrvPs2.ppacketbuf + SndDrvPs2.packetbufused;
    SndDrvPs2.packetbufused += size;
    return block;
}

// Lays out the buffer the sound thread sends the IOP each frame. Each block in it starts with a PACKET_... number and is
// 16-byte aligned.
void SNDDRV_initpacketbuffer(void)
{
    int samples;
    int length;
    int* size;
    unsigned short* pcmSize;
    int channels;
    int i;

    SndDrvPs2.ppacketbuf = reinterpret_cast<char*>(reinterpret_cast<int>(snddrvcmdbuffer) | UNCACHED);
    memset(SndDrvPs2.ppacketbuf, 0, PACKETBUFSIZE);
    length = samples = (sndgs.sso.set.outputrate << 9) / 48000;
    SndDrvPs2.packetbufused = 0;
    // The header, with its size filled in at the end
    *reinterpret_cast<int*>(SndDrvPs2.ppacketbuf) = PACKET_HEADER;
    SndDrvPs2.packetbufused += 4;
    SndDrvPs2.ppackethdr = reinterpret_cast<unsigned int*>(SndDrvPs2.ppacketbuf + SndDrvPs2.packetbufused);
    SndDrvPs2.packetbufused += 0xC;
    // The commands to the SPU's voices, behind the size of the table
    *reinterpret_cast<int*>(SndDrvPs2.ppacketbuf + SndDrvPs2.packetbufused) = PACKET_VOICES;
    SndDrvPs2.packetbufused += 4;
    size = reinterpret_cast<int*>(packetalloc(4));
    SndDrvPs2.pvoicetable = reinterpret_cast<SNDVOICETABLE*>(SndDrvPs2.ppacketbuf + SndDrvPs2.packetbufused);
    *size = sizeof(SNDVOICETABLE);
    SndDrvPs2.packetbufused += sizeof(SNDVOICETABLE);
    while (SndDrvPs2.packetbufused & 0xF) {
        SndDrvPs2.packetbufused++;
        (*size)++;
    }
    // The mix that goes to the IOP's effects
    if (sndgs.sso.set.routemaincpufxtoiopcpu) {
        *reinterpret_cast<int*>(SndDrvPs2.ppacketbuf + SndDrvPs2.packetbufused) = PACKET_FXSEND;
        SndDrvPs2.packetbufused += 4;
        packetalloc(0xC);
        MIX_setfxdest(reinterpret_cast<int*>(SndDrvPs2.ppacketbuf + SndDrvPs2.packetbufused));
        SndDrvPs2.packetbufused += samples * 4;
    }
    // The mixed output, one channel after the other
    *reinterpret_cast<int*>(SndDrvPs2.ppacketbuf + SndDrvPs2.packetbufused) = PACKET_PCM;
    SndDrvPs2.packetbufused += 4;
    pcmSize = reinterpret_cast<unsigned short*>(packetalloc(0xC));
    channels = sndgs.sso.set.outputchannels + sndgs.sso.set.outputlfe;
    for (i = 0; i < channels; i++) {
        SndDrvPs2.pmixout[i] = reinterpret_cast<short*>(SndDrvPs2.ppacketbuf + (SndDrvPs2.packetbufused + i * length * 2));
    }
    *pcmSize = length * ((sndgs.sso.set.outputchannels + sndgs.sso.set.outputlfe) << 1);
    if (sndgs.sso.set.outputchannels == 1) {
        SndDrvPs2.pmixout[1] = reinterpret_cast<short*>(SndDrvPs2.ppacketbuf + (SndDrvPs2.packetbufused + samples * 2));
        *pcmSize += samples * 2;
    }
    SndDrvPs2.packetbufused += *pcmSize;
    *reinterpret_cast<int*>(SndDrvPs2.ppacketbuf + SndDrvPs2.packetbufused) = PACKET_FXSETTINGS;
    SndDrvPs2.packetbufused += 4;
    SndDrvPs2.piopfx = reinterpret_cast<int*>(SndDrvPs2.ppacketbuf + SndDrvPs2.packetbufused);
    SndDrvPs2.packetbufused += 0x2C;
    if (sndgs.sso.set.outputspdifmode & SPDIF_DTS) {
        *reinterpret_cast<int*>(SndDrvPs2.ppacketbuf + SndDrvPs2.packetbufused) = PACKET_DTS;
        SndDrvPs2.packetbufused += 4;
        packetalloc(0xC);
        SndDrvPs2.pdtsout = SndDrvPs2.ppacketbuf + SndDrvPs2.packetbufused;
        SndDrvPs2.packetbufused += DTS_OUTPUTSIZE;
    }
    // The tail, which holds the same tick as the header
    *reinterpret_cast<int*>(SndDrvPs2.ppacketbuf + SndDrvPs2.packetbufused) = PACKET_TAIL;
    SndDrvPs2.packetbufused += 4;
    SndDrvPs2.ppackettail = reinterpret_cast<unsigned int*>(SndDrvPs2.ppacketbuf + SndDrvPs2.packetbufused);
    SndDrvPs2.packetbufused += 0xC;
    *reinterpret_cast<int*>(SndDrvPs2.ppacketbuf + SndDrvPs2.packetbufused) = PACKET_END;
    SndDrvPs2.packetbufused += 0x10;
    SndDrvPs2.ppackethdr[1] = SndDrvPs2.packetbufused;
    SndDrvPs2.transfer.data = reinterpret_cast<unsigned int>(snddrvcmdbuffer);
    SndDrvPs2.transfer.mode = 0;
    SndDrvPs2.transfer.size = SndDrvPs2.packetbufused;
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDDRV_thread);
#ifdef SKIP_ASM
// The sound thread: mixes, encodes and sends one buffer to the IOP every time its semaphore is signalled.
void SNDDRV_thread(void* arg)
{
    for (;;) {
        WaitSema(SndDrvPs2.threadsema);
        if (sndgs.installed == 0) {
            continue;
        }
        SNDI_mutexlock();
        if (sndgs.profileenter != 0) {
            sndgs.profileenter();
        }
        SNDSYSI_timerservice(94); // 48000 / 512 times a second
        SNDDRV_freeendedvoices();
        MIX_audioslice(SndDrvPs2.pmixout, SndDrvPs2.framesamples);
        if (sndgs.sso.set.outputspdifmode & SPDIF_DTS) {
            if (SndDrvPs2.fastramsize != 0) {
                SNDDRV_sprsave();
            }
            SNDDRV_vu0save(snddrvvu0save);
            snddtsencode(SndDrvPs2.pdtsin, reinterpret_cast<int>(SndDrvPs2.pdtsout), SndDrvPs2.pdtswork);
            SNDDRV_vu0restore(snddrvvu0save);
            if (SndDrvPs2.fastramsize != 0) {
                SNDDRV_sprrestore();
            }
        } else if (sndgs.sso.set.outputchannels == 1) {
            SNDI_memcpy(SndDrvPs2.pmixout[1], SndDrvPs2.pmixout[0], SndDrvPs2.framesamples << 1);
        }
        *SndDrvPs2.ppackethdr = sndgs.servertick;
        *SndDrvPs2.ppackettail = sndgs.servertick;
        FlushCache(0);
        sceSifSetDma(&SndDrvPs2.transfer, 1);
        if (sndgs.profileleave != 0) {
            sndgs.profileleave();
        }
        SNDI_mutexunlock();
    }
}
#endif

char* snddrvmodulepath = "host0:";

INCLUDE_ASM("snd/ps2/snddrv", SNDPLATFORM_init__Fv);
#ifdef SKIP_ASM
// Starts the PS2 driver: the packet buffer, the DTS encoder (spdif mode bit 2), the IOP modules, the sound thread, the
// software mixer, then the driver on the IOP. Returns 0, or -1 when a module doesn't load.
int SNDPLATFORM_init()
{
    char path[0x80];
    MIXCONFIG mix;
    int stateSize;
    int workSize;
    int size;
    int status;
    unsigned char channels;
    int i;

    SndDrvPs2.fastramsize = 0;
    SNDSYS_entercritical();
    SndDrvPs2.psegments = static_cast<SNDDRVSEGMENT*>(SNDMEMI_allocz(sndgs.sso.set.maxbanks * sizeof(SNDDRVSEGMENT)));
    if (sndgs.sso.set.outputrate == 24000) {
        SndDrvPs2.framesamples = 256;
    } else if (sndgs.sso.set.outputrate == 36000) {
        SndDrvPs2.framesamples = 384;
    } else {
        SndDrvPs2.framesamples = 512;
    }
    SNDDRV_initpacketbuffer();
    if (sndgs.sso.set.outputspdifmode & SPDIF_DTS) {
        if (sndgs.sso.set.outputchannels == 5) {
            snddtsgetsizes(DTS_5_1, sndgs.sso.set.dtsquality, &stateSize, &workSize);
        } else {
            snddtsgetsizes(DTS_4_0, sndgs.sso.set.dtsquality, &stateSize, &workSize);
        }
        if (sndgs.sso.set.fastramaddr != 0 && workSize < sndgs.sso.set.fastramsize) {
            SndDrvPs2.pdtsstate = static_cast<char*>(SNDMEMI_allocz(stateSize));
            SndDrvPs2.pdtswork = reinterpret_cast<char*>(sndgs.sso.set.fastramaddr);
            SndDrvPs2.fastramsize = workSize;
        } else {
            SndDrvPs2.pdtsstate = static_cast<char*>(SNDMEMI_allocz(stateSize + workSize));
            SndDrvPs2.pdtswork = SndDrvPs2.pdtsstate + stateSize;
        }
        if (sndgs.sso.set.outputchannels == 5) {
            snddtsinit(DTS_5_1, sndgs.sso.set.dtsquality, SndDrvPs2.pdtsstate);
        } else {
            snddtsinit(DTS_4_0, sndgs.sso.set.dtsquality, SndDrvPs2.pdtsstate);
        }
        size = (sndgs.sso.set.outputchannels + sndgs.sso.set.outputlfe) * DTS_INPUTSIZE;
        SndDrvPs2.pdtsinbuf = static_cast<char*>(SNDMEMI_allocz(size));
        memset(SndDrvPs2.pdtsinbuf, 0, size);
        if (sndgs.sso.set.outputchannels == 4) {
            SndDrvPs2.pdtsin[1] = SndDrvPs2.pdtsinbuf;
            SndDrvPs2.pdtsin[0] = SndDrvPs2.pdtsinbuf + 3 * DTS_INPUTSIZE;
            SndDrvPs2.pdtsin[2] = SndDrvPs2.pdtsinbuf + 2 * DTS_INPUTSIZE;
            SndDrvPs2.pdtsin[3] = SndDrvPs2.pdtsinbuf + DTS_INPUTSIZE;
        } else {
            SndDrvPs2.pdtsin[0] = SndDrvPs2.pdtsinbuf;
            SndDrvPs2.pdtsin[1] = SndDrvPs2.pdtsinbuf + 4 * DTS_INPUTSIZE;
            SndDrvPs2.pdtsin[2] = SndDrvPs2.pdtsinbuf + DTS_INPUTSIZE;
            SndDrvPs2.pdtsin[3] = SndDrvPs2.pdtsinbuf + 3 * DTS_INPUTSIZE;
            SndDrvPs2.pdtsin[4] = SndDrvPs2.pdtsinbuf + 2 * DTS_INPUTSIZE;
            SndDrvPs2.pdtsin[5] = SndDrvPs2.pdtsinbuf + 5 * DTS_INPUTSIZE;
        }
    }
    SndDrvPs2.pvoicetable->fxbuslevel = sndgs.fxbus[0].spulevel;
    SndDrvPs2.pvoicetable->resamplequality = sndgs.sso.set.iopcpuresamplequality;
    SndDrvPs2.memlimitlow = SPU_FIRSTUNIT;
    SndDrvPs2.memlimithigh = SPU_UNITS;
    if (SndDrvPs2.fastramsize != 0) {
        SndDrvPs2.pscratchsave = SNDMEMI_allocz(SndDrvPs2.fastramsize + 16);
    }
    SNDSYS_leavecritical();
    if (snddrvbound == 0) {
        snddrvsemaparam.maxCount = 1;
        snddrvsemaparam.initCount = 0;
        SndDrvPs2.threadsema = CreateSema(&snddrvsemaparam);
        sceSifInitRpc(0);
        sceSifInitIopHeap();
    }
    if (sndgs.sso.set.loadiopmodules != 0 && snddrvbound == 0) {
        path[0] = 0;
        SNDDRV_strcat(reinterpret_cast<unsigned char*>(path),
                      reinterpret_cast<const unsigned char*>(sndgs.sso.set.iopmodulepath));
        SNDDRV_strcat(reinterpret_cast<unsigned char*>(path),
                      reinterpret_cast<const unsigned char*>("libsd.irx"));
        if (ps2sdk__sceSifLoadModule(path, 0, 0) < 0 &&
            ps2sdk__sceSifLoadModule("host0:/usr/local/sce/iop/modules/libsd.irx", 0, 0) < 0) {
            return -1;
        }
        path[0] = 0;
        SNDDRV_strcat(reinterpret_cast<unsigned char*>(path),
                      reinterpret_cast<const unsigned char*>(sndgs.sso.set.iopmodulepath));
        SNDDRV_strcat(reinterpret_cast<unsigned char*>(path),
                      reinterpret_cast<const unsigned char*>("snddrv.irx"));
        if (ps2sdk__sceSifLoadModule(path, 0, 0) < 0 &&
            ps2sdk__sceSifLoadModule("host0:snddrv.irx", 0, 0) < 0) {
            return -1;
        }
    }
    if (snddrvbound == 0) {
        for (i = 0; i < sizeof(SndDrvPs2.staging) / sizeof(SndDrvPs2.staging[0]); i++) {
            SndDrvPs2.staging[i].pbuf = sceSifAllocIopHeap(TRANSFERSIZE);
            SndDrvPs2.staging[i].UnknownC = 0;
        }
    }
    if (snddrvbound == 0) {
        snddrvthreadparam.entry = SNDDRV_thread;
        snddrvthreadparam.stack = snddrvthreadstack;
        snddrvthreadparam.stackSize = THREADSTACKSIZE;
        snddrvthreadparam.initPriority = 6;
        snddrvthreadparam.gpReg = &_gp;
        snddrvthreadparam.option = 0;
        snddrvthreadid = CreateThread(&snddrvthreadparam);
        StartThread(snddrvthreadid, 0);
        ChangeThreadPriority(GetThreadId(), 100);
    }
    SNDDRV_initfx((signed char)(SndDrvPs2.fxflags[0] | FXFLAG_SPU), sndgs.fxbus[0].type);
    for (i = 0; i < sndgs.sso.set.numrendermodes; i++) {
        if (sndgs.sso.set.rendermode[i] & RENDERMODE_MAINCPU) {
            mix.numoutputs = sndgs.sso.set.outputchannels + sndgs.sso.set.outputlfe;
            mix.numvoices = sndgs.sso.set.voicesmaincpu;
            mix.outputrate = sndgs.sso.set.outputrate;
            mix.voicestopped = SNDDRV_freegroupvoice;
            mix.Unknown6 = 0;
            MIX_create(&mix);
            break;
        }
    }
    if (snddrvbound == 0) {
        do {
            EE_DI();
            EE_SYNC_P();
            EE_READ_STATUS(status);
        } while (status & EE_STATUS_EIE);
        sceSifSetCmdBuffer(snddrvsifhandlers, 0x10);
        sceSifAddCmdHandler(1, SNDDRV_sifcmdhandler, snddrvsifdata);
        EE_EI();
        do {
            if (sceSifBindRpc(&SndDrvPs2.sifclient, SNDDRV_RPCID, 0) < 0) {
                return -1;
            }
        } while (SndDrvPs2.sifclient.serve == 0);
    }
    snddrvinitcmd.version = 0x72300; // 7.23.00
    snddrvinitcmd.reply = SndDrvPs2.iopstatus;
    snddrvinitcmd.pdtsinbuf = SndDrvPs2.pdtsinbuf;
    channels = 0;
    if (sndgs.sso.set.outputchannels >= 4) {
        channels = sndgs.sso.set.outputchannels;
    }
    snddrvinitcmd.dtschannels = channels;
    snddrvinitcmd.outputlfe = sndgs.sso.set.outputlfe;
    snddrvinitcmd.voicesiopcpu = sndgs.sso.set.voicesiopcpu;
    snddrvinitcmd.outputrate = sndgs.sso.set.outputrate;
    snddrvinitcmd.outputrateiopcpu = sndgs.sso.set.outputrateiopcpu;
    SNDDRV_iopcall(IOPCALL_START, &snddrvinitcmd, sizeof(SNDDRVINITCMD));
    snddrvbound = 1;
    return 0;
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDPLATFORM_restore__Fv);
#ifdef SKIP_ASM
// Shuts the driver down: leaves the critical section, turns the effect off, lets the server run 10 more ticks, stops
// the IOP driver, then frees what SNDPLATFORM_init allocated. Returns 0.
int SNDPLATFORM_restore()
{
    unsigned int end;

    while (sndgs.incritical) {
        SNDSYS_leavecritical();
    }
    if (SndDrvPs2.initfx != 0) {
        SndDrvPs2.initfx(FXFLAG_SPU | FXFLAG_MAINCPU, FXTYPE_NONE);
    }
    end = sndgs.audiotick + 10;
    while (sndgs.audiotick < end) {
        SNDSYS_service();
    }
    SNDDRV_iopcall(IOPCALL_STOP, 0, 0);
    MIX_setfxdest(0);
    sndgs.installed = 0;
    SNDSYS_entercritical();
    if (SndDrvPs2.pdtsinbuf != 0) {
        SNDMEMI_free(SndDrvPs2.pdtsinbuf);
        SndDrvPs2.pdtsinbuf = 0;
    }
    if (SndDrvPs2.pdtsstate != 0) {
        SNDMEMI_free(SndDrvPs2.pdtsstate);
        SndDrvPs2.pdtsstate = 0;
    }
    if (SndDrvPs2.pscratchsave != 0) {
        SNDMEMI_free(SndDrvPs2.pscratchsave);
        SndDrvPs2.pscratchsave = 0;
    }
    MIX_destroy();
    SNDMEMI_free(SndDrvPs2.psegments);
    SNDSYS_leavecritical();
    return 0;
}
#endif

void iSNDserve()
{
}

INCLUDE_ASM("snd/ps2/snddrv", SNDPLATFORM_stop__Fi);
#ifdef SKIP_ASM
// Stops and frees a channel's voices. Returns 0.
int SNDPLATFORM_stop(int key)
{
    CHANPUB* chan = &sndgs.chan[key];
    int i;

    if (chan->rendermode & RENDERMODE_SPU) {
        for (i = 0; i < chan->numchan; i++) {
            SndDrvPs2.pvoicetable->spuvoice[chan->voices[i]].addr = 0;
            SNDVOICEI_free(chan->voices[i]);
            if (sndgs.sso.set.outputspdifmode == SPDIF_DTS) {
                SndDrvPs2.pvoicetable->spuvoice[chan->voices[i] + SPU_COREVOICES].addr = 0;
            }
        }
    } else if (chan->rendermode & RENDERMODE_IOPCPU) {
        for (i = 0; i < chan->numchan; i++) {
            SndDrvPs2.pvoicetable->iopcpuvoice[chan->voices[i] - sndgs.sso.set.voicesspu].addr = 0;
            SNDVOICEI_free(chan->voices[i]);
        }
    } else {
        for (i = 0; i < chan->numchan; i++) {
            MIX_stop(chan->voices[i] - VOICES_BEFORE_MIXER);
            SNDVOICEI_free(chan->voices[i]);
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDPLATFORM_setpitch__Fi);
#ifdef SKIP_ASM
// Applies a channel's pitch to each of its voices: the sample rate over the output rate (4096 = 1.0, 65536 for the
// mixer) times finalpitch. Returns 0.
int SNDPLATFORM_setpitch(int key)
{
    CHANPUB* chan = &sndgs.chan[key];
    unsigned long pitch;
    int i;

    if (chan->rendermode & RENDERMODE_SPU) {
        pitch = (unsigned long)((chan->samplerate << 12) / 48000) * chan->finalpitch >> 12;
        if (pitch >= 0x4000) {
            pitch = 0x3FFF; // the most the SPU takes
        }
        for (i = 0; i < chan->numchan; i++) {
            SndDrvPs2.pvoicetable->spuvoice[chan->voices[i]].pitch = pitch;
            if (sndgs.sso.set.outputspdifmode == SPDIF_DTS) {
                SndDrvPs2.pvoicetable->spuvoice[chan->voices[i] + SPU_COREVOICES].pitch = pitch;
            }
        }
    } else if (chan->rendermode & RENDERMODE_IOPCPU) {
        pitch = (unsigned long)((chan->samplerate << 12) / sndgs.sso.set.outputrateiopcpu) *
                    chan->finalpitch >> 12;
        for (i = 0; i < chan->numchan; i++) {
            SndDrvPs2.pvoicetable->iopcpuvoice[chan->voices[i] - sndgs.sso.set.voicesspu].pitch = pitch;
        }
    } else {
        pitch = ((unsigned long)chan->samplerate << 16) / sndgs.sso.set.outputrate * chan->finalpitch >> 12;
        for (i = 0; i < chan->numchan; i++) {
            MIX_setpitch(chan->voices[i] - VOICES_BEFORE_MIXER, pitch);
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDPLATFORM_setfxlevel__Fii);
#ifdef SKIP_ASM
// Applies the levels SNDI_calcfxlevel worked out for the effect bus to each of a channel's voices; SPU voices only have
// the send switched on or off. Returns 0.
int SNDPLATFORM_setfxlevel(int key, int bus)
{
    CHANPUB* chan = &sndgs.chan[key];
    int i;

    if (chan->rendermode & RENDERMODE_SPU) {
        for (i = 0; i < chan->numchan; i++) {
            if (chan->spufxlevel[0] != 0) {
                SndDrvPs2.pvoicetable->fxsends |= 1UL << chan->voices[i];
            } else {
                SndDrvPs2.pvoicetable->fxsends &= ~(1UL << chan->voices[i]);
            }
            if (sndgs.sso.set.outputspdifmode == SPDIF_DTS) {
                if (chan->spufxlevel[0] != 0) {
                    SndDrvPs2.pvoicetable->fxsends |= 1UL << (chan->voices[i] + SPU_COREVOICES);
                } else {
                    SndDrvPs2.pvoicetable->fxsends &= ~(1UL << (chan->voices[i] + SPU_COREVOICES));
                }
            }
        }
    } else if (chan->rendermode & RENDERMODE_IOPCPU) {
        for (i = 0; i < chan->numchan; i++) {
            SndDrvPs2.pvoicetable->iopcpuvoice[chan->voices[i] - sndgs.sso.set.voicesspu].fxlevel =
                chan->iopcpufxlevel[0];
        }
    } else {
        for (i = 0; i < chan->numchan; i++) {
            MIX_setfxlevel(chan->voices[i] - VOICES_BEFORE_MIXER, chan->maincpufxlevel[0] << 8);
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDPLATFORM_setvol__Fi);
#ifdef SKIP_ASM
// Applies a channel's volume and speaker gains to each of its voices. The gains go round clockwise from the front: the centre
// (only with five speakers), right, rear right, rear left, left. For DTS the second core plays the rear ones.
void SNDPLATFORM_setvol(int key)
{
    CHANPUB* chan = &sndgs.chan[key];
    int i;
    int j;
    int outputs;

    if (chan->rendermode & RENDERMODE_SPU) {
        for (i = 0; i < chan->numchan; i++) {
            if (sndgs.sso.set.outputspdifmode != SPDIF_DTS) {
                SndDrvPs2.pvoicetable->spuvoice[chan->voices[i]].volleft =
                    SndDrvPs2.voice[chan->voices[i]].balances[1] * chan->finalvol >> 15;
                SndDrvPs2.pvoicetable->spuvoice[chan->voices[i]].volright =
                    SndDrvPs2.voice[chan->voices[i]].balances[0] * chan->finalvol >> 15;
            } else if (sndgs.sso.set.outputchannels == 4) {
                SndDrvPs2.pvoicetable->spuvoice[chan->voices[i]].volleft =
                    SndDrvPs2.voice[chan->voices[i]].balances[3] * chan->finalvol >> 15;
                SndDrvPs2.pvoicetable->spuvoice[chan->voices[i]].volright =
                    SndDrvPs2.voice[chan->voices[i]].balances[0] * chan->finalvol >> 15;
                SndDrvPs2.pvoicetable->spuvoice[chan->voices[i] + SPU_COREVOICES].volleft =
                    SndDrvPs2.voice[chan->voices[i]].balances[2] * chan->finalvol >> 15;
                SndDrvPs2.pvoicetable->spuvoice[chan->voices[i] + SPU_COREVOICES].volright =
                    SndDrvPs2.voice[chan->voices[i]].balances[1] * chan->finalvol >> 15;
            } else {
                SndDrvPs2.pvoicetable->spuvoice[chan->voices[i]].volleft =
                    SndDrvPs2.voice[chan->voices[i]].balances[4] * chan->finalvol >> 15;
                SndDrvPs2.pvoicetable->spuvoice[chan->voices[i]].volright =
                    SndDrvPs2.voice[chan->voices[i]].balances[1] * chan->finalvol >> 15;
                SndDrvPs2.pvoicetable->spuvoice[chan->voices[i] + SPU_COREVOICES].volleft =
                    SndDrvPs2.voice[chan->voices[i]].balances[3] * chan->finalvol >> 15;
                SndDrvPs2.pvoicetable->spuvoice[chan->voices[i] + SPU_COREVOICES].volright =
                    SndDrvPs2.voice[chan->voices[i]].balances[2] * chan->finalvol >> 15;
            }
        }
    } else if (chan->rendermode & RENDERMODE_IOPCPU) {
        if (sndgs.sso.set.outputchannels == 1) {
            outputs = 2;
        } else {
            outputs = sndgs.sso.set.outputchannels;
        }
        for (i = 0; i < chan->numchan; i++) {
            for (j = 0; j < outputs; j++) {
                SndDrvPs2.pvoicetable->iopcpuvoice[chan->voices[i] - sndgs.sso.set.voicesspu].vol[j] =
                    SndDrvPs2.voice[chan->voices[i]].balances[j] * chan->finalvol >> 15;
            }
        }
    } else {
        for (i = 0; i < chan->numchan; i++) {
            MIX_setvol(chan->voices[i] - VOICES_BEFORE_MIXER, chan->finalvol << 8,
                          SndDrvPs2.voice[chan->voices[i]].balances);
        }
    }
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDPLATFORM_timemult__Fii);
#ifdef SKIP_ASM
int SNDPLATFORM_timemult(int key, int timemult)
{
    CHANPUB* chan = &sndgs.chan[key];
    int i;

    if (chan->rendermode & RENDERMODE_MAINCPU) {
        for (i = 0; i < chan->numchan; i++) {
            MIX_settimemult(chan->voices[i] - VOICES_BEFORE_MIXER, timemult);
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDDRV_setcliplevel);
#ifdef SKIP_ASM
// Sets the clip level of a channel's software mixer voices.
void SNDDRV_setcliplevel(int key, int level)
{
    CHANPUB* chan = &sndgs.chan[key];
    int i;

    if (chan->rendermode & RENDERMODE_MAINCPU) {
        for (i = 0; i < chan->numchan; i++) {
            MIX_setclip(chan->voices[i] - VOICES_BEFORE_MIXER, level);
        }
    }
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDPLATFORM_lowpass__Fii);
#ifdef SKIP_ASM
// Sets the low-pass cutoff of a channel's software mixer voices, as a fraction of half the output rate.
void SNDPLATFORM_lowpass(int key, int cutoff)
{
    CHANPUB* chan = &sndgs.chan[key];
    int i;

    if (chan->rendermode & RENDERMODE_MAINCPU) {
        float ratio = cutoff * (1.0f / (sndgs.sso.set.outputrate * 0.5f));

        for (i = 0; i < chan->numchan; i++) {
            MIX_setlowpass(chan->voices[i] - VOICES_BEFORE_MIXER, ratio);
        }
    }
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDPLATFORM_highpass);
#ifdef SKIP_ASM
// Sets the high-pass cutoff of a channel's software mixer voices.
void SNDPLATFORM_highpass(int key, int cutoff)
{
    CHANPUB* chan = &sndgs.chan[key];
    int i;

    if (chan->rendermode & RENDERMODE_MAINCPU) {
        for (i = 0; i < chan->numchan; i++) {
            MIX_sethighpass(chan->voices[i] - VOICES_BEFORE_MIXER, cutoff);
        }
    }
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDI_mutexalloc__Fv);
#ifdef SKIP_ASM
// Creates the sound library's mutex, unowned.
void SNDI_mutexalloc()
{
    volatile SNDPLATFORMSTATE* state = &SndDrvPs2; // shared by the sound thread and the game

    snddrvmutexparam.maxCount = 20;
    state->mutexowner = -1;
    snddrvmutexparam.initCount = 1;
    state->mutexlocks = 0;
    state->mutex = CreateSema(&snddrvmutexparam);
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDI_mutexfree__Fv);
#ifdef SKIP_ASM
void SNDI_mutexfree()
{
    volatile SNDPLATFORMSTATE* state = &SndDrvPs2; // shared by the sound thread and the game

    DeleteSema(state->mutex);
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDI_mutexlock__Fv);
#ifdef SKIP_ASM
void SNDI_mutexlock()
{
    int thread = GetThreadId();
    volatile SNDPLATFORMSTATE* state = &SndDrvPs2; // shared by the sound thread and the game

    if (state->mutexowner == thread) {
        state->mutexlocks++;
    } else {
        WaitSema(state->mutex);
        state->mutexowner = thread;
        state->mutexlocks++;
    }
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDI_mutexunlock__Fv);
#ifdef SKIP_ASM
void SNDI_mutexunlock()
{
    int thread = GetThreadId();
    volatile SNDPLATFORMSTATE* state = &SndDrvPs2; // shared by the sound thread and the game

    if (state->mutexowner == thread) {
        state->mutexlocks--;
        if (state->mutexlocks == 0) {
            state->mutexowner = -1;
        }
    }
    volatile SNDPLATFORMSTATE* after = &SndDrvPs2;
    if (after->mutexlocks <= 0) {
        SignalSema(after->mutex);
    }
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDDRV_setupiopfx);
#ifdef SKIP_ASM
// Sends the mixer's effect to the IOP: hooks the mixer, counts the change in the packet buffer and copies the settings
// after it.
void SNDDRV_setupiopfx(int type)
{
    SNDFXBUS* bus = sndgs.fxbus;
    SNDFXCONFIG* config;

    sndmix.fxsend = MIXI_fxsend;
    sndmix.fxadd = MIXI_fxadd;
    snddrvfxchanges++;
    SndDrvPs2.piopfx[0] = snddrvfxchanges;
    if (type == FXTYPE_NONE) {
        SndDrvPs2.piopfx[1] = 0;
    } else {
        if (type == FXTYPE_CUSTOM) {
            config = reinterpret_cast<SNDFXCONFIG*>(bus->param1);
        } else {
            config = reinterpret_cast<SNDFXCONFIG*>(snddrvdefaultfx);
        }
        SNDI_memcpy(&SndDrvPs2.piopfx[1], config,
                      (config->numdelays[0] + config->numdelays[1] + config->numdelays[2]) * sizeof(SNDFXDELAYCONFIG) + 8);
    }
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDDRV_reverbmode);
#ifdef SKIP_ASM
// Maps a reverb type to the mode number of the SPU library, sets the SPU memory limit from that mode's size and fills
// in the reverb settings.
void SNDDRV_reverbmode(unsigned int setting, int delay, int feedback)
{
    if (setting <= FXTYPE_CUSTOM) {
        setting = 0;
    } else if (setting == FXTYPE_ROOM) {
        setting = 1;
    } else if (setting == FXTYPE_STUDIOA) {
        setting = 2;
    } else if (setting == FXTYPE_STUDIOB) {
        setting = 3;
    } else if (setting == FXTYPE_STUDIOC) {
        setting = 4;
    } else if (setting == FXTYPE_HALL) {
        setting = 5;
    } else if (setting == FXTYPE_SPACE) {
        setting = 6;
    } else if (setting == FXTYPE_PIPE) {
        setting = 9;
    } else if (setting == FXTYPE_DELAY) {
        setting = 8;
    } else if (setting == FXTYPE_ECHO) {
        setting = 7;
    }
    SndDrvPs2.memlimitreverb = (SPU_MEMSIZE - sndreverbmemsize[setting]) >> 6;
    SndDrvPs2.pvoicetable->reverbmode = setting;
    SndDrvPs2.pvoicetable->reverbdelay = delay;
    SndDrvPs2.pvoicetable->reverbfeedback = feedback;
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDDRV_initfx);
#ifdef SKIP_ASM
// Sets the effect type of the kinds of voices that the flags select.
void SNDDRV_initfx(int flags, int type)
{
    SNDFXBUS* bus = sndgs.fxbus;
    SNDFXCONFIG* config;

    SNDSYS_entercritical();
    if (flags & FXFLAG_SPU) {
        SNDDRV_reverbmode(type, bus->param1, bus->param2);
    }
    if (flags & FXFLAG_IOPCPU) {
        SNDDRV_setupiopfx(type);
    }
    if (flags & FXFLAG_MAINCPU) {
        if (type == FXTYPE_NONE || sndgs.sso.set.routemaincpufxtoiopcpu != 0) {
            if (sndgs.sso.set.routemaincpufxtoiopcpu == 0) {
                sndmix.fxclear = 0;
                sndmix.fxsend = 0;
                sndmix.fxadd = 0;
            }
            MIX_restorereverb();
        } else {
            if (type == FXTYPE_CUSTOM) {
                config = reinterpret_cast<SNDFXCONFIG*>(bus->param1);
            } else {
                config = reinterpret_cast<SNDFXCONFIG*>(snddrvdefaultfx);
            }
            MIX_initreverb(sndgs.sso.set.outputrate, config);
            sndmix.fxclear = MIXI_clearfx;
            sndmix.fxsend = MIXI_fxsend;
            sndmix.fxadd = MIXI_fxadd;
        }
    }
    SNDSYS_leavecritical();
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDDRV_resetfx);
#ifdef SKIP_ASM
// Sets an effect bus's flags (the bus number is in the low bits) and applies its settings once the library is
// running. Returns 0.
int SNDDRV_resetfx(int flags)
{
    int bus = flags & ~FXFLAG_ALL;

    SndDrvPs2.fxflags[bus] = flags;
    SndDrvPs2.initfx = SNDDRV_initfx;
    if (sndgs.installed) {
        SNDDRV_initfx(flags, sndgs.fxbus[bus].type);
    }
    return 0;
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDDRV_setfxbuslevel);
#ifdef SKIP_ASM
// Puts an effect bus level in the voice table. Returns 0.
int SNDDRV_setfxbuslevel(int bus, int level)
{
    if (SndDrvPs2.pvoicetable != 0) {
        SndDrvPs2.pvoicetable->fxbuslevel = level;
    }
    return 0;
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDDRV_mirrorgains);
#ifdef SKIP_ASM
// Mirrors a pair of speaker gains into the quadrant of a direction: classifies the direction (dx, dy) into one of four
// regions by its signs and larger component, and the gains into another by the azimuth's half and which gain is larger;
// negates x for a negative dx and y for a negative dy, then one more axis when the two regions disagree.
void SNDDRV_mirrorgains(int angle, short* x, short* y, int dx, int dy)
{
    int deltaRegion;
    int pointRegion;
    int flipAxis;

    if (dx < 0 && dy < 0) {
        deltaRegion = dx < dy ? 1 : 2;
    } else if (dx >= 0 && dy >= 0) {
        deltaRegion = dx < dy ? 2 : 1;
    } else {
        int ax = dx > -1 ? dx : -dx;
        if (dy < 0 ? -dy < ax : dy < ax) {
            deltaRegion = 4;
        } else {
            deltaRegion = 3;
        }
    }
    flipAxis = 0;
    if ((unsigned int)(angle - AZIMUTH(90)) < AZIMUTH(180)) {
        pointRegion = 4;
        if (*x < *y) {
            pointRegion = 3;
        }
        if (deltaRegion < 3) {
            flipAxis = (pointRegion == 3 && deltaRegion == 2) ? 1 : 2;
        }
    } else {
        pointRegion = 1;
        if (*x < *y) {
            pointRegion = 2;
        }
        if (deltaRegion >= 3) {
            flipAxis = (pointRegion == 2 && deltaRegion == 3) ? 1 : 2;
        }
    }
    if (dx < 0) {
        *x *= -1;
    }
    if (dy < 0) {
        *y *= -1;
    }
    if (flipAxis == 1) {
        *x *= -1;
    } else if (flipAxis == 2) {
        *y *= -1;
    }
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDPLATFORM_set3dpos__Fi);
#ifdef SKIP_ASM
// Works out the speaker gains of a channel's voices from its direction, then applies the volume.
void SNDPLATFORM_set3dpos(int key)
{
    short rear[6];
    CHANPUB* chan = &sndgs.chan[key];
    SNDDRVVOICE* gains = &SndDrvPs2.voice[key];
    SNDDRVSOURCE* layout = sndspkrlayout0;
    int i;
    int j;

    if (sndgs.sso.set.outputchannels == 1) {
        for (i = 0; i < chan->numchan; i++) {
            SndDrvPs2.voice[chan->voices[i]].balances[0] = 0x6000; // 0.75
            SndDrvPs2.voice[chan->voices[i]].balances[1] = 0x6000;
        }
        if (chan->numchan == 6) {
            SndDrvPs2.voice[chan->voices[5]].balances[0] = 0;
            SndDrvPs2.voice[chan->voices[5]].balances[1] = 0;
        }
        SNDPLATFORM_setvol(key);
        return;
    }

    if (chan->numchan == 1) {
        if (sndgs.sso.set.outputlfe) {
            gains->balances[sndgs.sso.set.outputchannels] = 0;
        }
        SNDI_aztospkrvol(chan->azimuth, gains->balances);
        if (chan->rendermode & RENDERMODE_SURROUND) {
            SNDDRV_mirrorgains(chan->azimuth, &gains->balances[1], gains->balances, gains->lastleft, gains->lastright);
            gains->lastleft = gains->balances[1];
            gains->lastright = gains->balances[0];
        } else if (sndgs.sso.set.outputchannels == 5 && (chan->rendermode & RENDERMODE_SPU)) {
            SNDI_aztospkrvol((unsigned short)(chan->azimuth - AZIMUTH(180)), rear);
            gains->balances[4] = rear[2];
            gains->balances[1] = rear[3];
        }
    } else {
        if (sndgs.sso.set.outputchannels == 2) {
            if (chan->rendermode & RENDERMODE_SURROUND) {
                if (chan->numchan == 6) {
                    layout = sndspkrlayout3swapped;
                } else if (chan->numchan == 4) {
                    layout = sndspkrlayout5swapped;
                }
            } else if (chan->numchan == 6) {
                layout = sndspkrlayout3;
            } else if (chan->numchan == 4) {
                layout = sndspkrlayout5;
            }
        }
        for (i = 0; i < chan->numchan; i++) {
            if (i == 5 && sndgs.sso.set.outputlfe) {
                for (j = 0; j < sndgs.sso.set.outputchannels; j++) {
                    SndDrvPs2.voice[chan->voices[i]].balances[j] = 0;
                }
                SndDrvPs2.voice[chan->voices[i]].balances[j] = 32767;
            } else {
                SNDI_aztospkrvol(chan->azimuthOffsets[i] + layout[i].azimuth,
                              SndDrvPs2.voice[chan->voices[i]].balances);
            }
            for (j = 0; j < sndgs.sso.set.outputchannels + sndgs.sso.set.outputlfe; j++) {
                SndDrvPs2.voice[chan->voices[i]].balances[j] =
                    SndDrvPs2.voice[chan->voices[i]].balances[j] * layout[i].level >> 15;
            }
            if ((chan->rendermode & RENDERMODE_SURROUND) &&
                (unsigned int)(chan->azimuthOffsets[i] + layout[i].azimuth - (AZIMUTH(90) + 1)) < AZIMUTH(180) - 1) {
                SndDrvPs2.voice[chan->voices[i]].balances[0] *= -1;
            }
        }
    }
    SNDPLATFORM_setvol(key);
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDPLATFORM_asyncresolvetimbre);
#ifdef SKIP_ASM
int SNDPLATFORM_asyncresolvetimbre(SNDIPATCHHEADER* patch, char* mem, int* start)
{
    if (*start == 0) {
        *start = patch->sampleoffset[0];
    }
    *patch->paudioramaddr = reinterpret_cast<int>(mem) + (patch->sampleoffset[0] - *start);
    return 0;
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDPLATFORM_playtimbre__FP15SNDIPATCHHEADERPviiiii);
#ifdef SKIP_ASM
// Starts a timbre's voices on a channel through its render path (SPU, IOP CPU or the mixer). Returns 0.
int SNDPLATFORM_playtimbre(SNDIPATCHHEADER* patch, void* bank, int voice, int timemult, int pad2, int lowpasscutoff,
                           int highpasscutoff)
{
    CHANPUB* chan = &sndgs.chan[voice];
    int i;

    if (chan->rendermode & RENDERMODE_SPU) {
        SNDPLATFORM_setpitch(voice);
        SNDPLATFORM_set3dpos(voice);
        SNDPLATFORM_setfxlevel(voice, 0);
        for (i = 0; i < chan->numchan; i++) {
            SndDrvPs2.voice[chan->voices[i]].addr = *patch->paudioramaddr;
            if (i == 1) {
                SndDrvPs2.voice[chan->voices[1]].addr += (chan->frames << 4) / 28;
            }
            SndDrvPs2.addrtag += SPU_MEMSIZE * 4;
            SndDrvPs2.pvoicetable->spuvoice[chan->voices[i]].addr =
                SndDrvPs2.voice[chan->voices[i]].addr | SndDrvPs2.addrtag;
            SndDrvPs2.spuplayaddr[chan->voices[i]] = SndDrvPs2.voice[chan->voices[i]].addr;
            if (sndgs.sso.set.outputspdifmode == SPDIF_DTS) {
                SndDrvPs2.pvoicetable->spuvoice[chan->voices[i] + SPU_COREVOICES].addr =
                    SndDrvPs2.voice[chan->voices[i]].addr | SndDrvPs2.addrtag;
                SndDrvPs2.spuplayaddr[chan->voices[i] + SPU_COREVOICES] = SndDrvPs2.voice[chan->voices[i]].addr;
            }
        }
    } else if (chan->rendermode & RENDERMODE_IOPCPU) {
        SNDPLATFORM_setpitch(voice);
        SNDPLATFORM_set3dpos(voice);
        SNDPLATFORM_setfxlevel(voice, 0);
        for (i = 0; i < chan->numchan; i++) {
            SndDrvPs2.voice[chan->voices[i]].addr =
                *patch->paudioramaddr + (patch->sampleoffset[i] - patch->sampleoffset[0]);
            SndDrvPs2.addrtag += SPU_MEMSIZE * 4;
            SndDrvPs2.pvoicetable->iopcpuvoice[chan->voices[i] - sndgs.sso.set.voicesspu].addr =
                SndDrvPs2.voice[chan->voices[i]].addr | SndDrvPs2.addrtag;
            SndDrvPs2.iopcpuframe[chan->voices[i] - sndgs.sso.set.voicesspu] = 0;
        }
    } else {
        for (i = 0; i < chan->numchan; i++) {
            MIX_playinit(chan->voices[i] - VOICES_BEFORE_MIXER, patch->samplerep, 1,
                         static_cast<char*>(bank) + patch->sampleoffset[i], 0, chan->numchan, chan->frames,
                         patch->sustainstart, patch->sustainend, i);
        }
        SNDPLATFORM_setpitch(chan->voices[0]);
        SNDPLATFORM_set3dpos(chan->voices[0]);
        SNDPLATFORM_setfxlevel(chan->voices[0], 0);
        SNDPLATFORM_timemult(chan->voices[0], timemult);
        SNDDRV_setcliplevel(chan->voices[0], pad2);
        SNDPLATFORM_lowpass(chan->voices[0], lowpasscutoff);
        SNDPLATFORM_highpass(chan->voices[0], highpasscutoff);
        for (i = 0; i < chan->numchan; i++) {
            MIX_play(chan->voices[i] - VOICES_BEFORE_MIXER);
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDPLATFORM_download);
#ifdef SKIP_ASM
int SNDPLATFORM_download(int type, void* src, void* dst, int size)
{
    return SNDDRV_queuedownload(type, reinterpret_cast<int>(src), reinterpret_cast<int>(dst), size, 10);
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDPLATFORM_downloadcomplete);
#ifdef SKIP_ASM
int SNDPLATFORM_downloadcomplete(int id)
{
    return SNDDRV_waittransfer(id);
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDPLATFORM_getcurframe__Fi);
#ifdef SKIP_ASM
// The frame a voice has reached: the rendermode picks which kind of voice it is (SPU, IOP CPU or main CPU).
int SNDPLATFORM_getcurframe(int key)
{
    CHANPUB* chan = &sndgs.chan[key];
    SNDDRVVOICE* rec = &SndDrvPs2.voice[key];

    if (chan->rendermode & RENDERMODE_SPU) {
        return (unsigned int)((SndDrvPs2.spuplayaddr[key] - rec->addr) * 28) >> 4;
    }
    if (chan->rendermode & RENDERMODE_IOPCPU) {
        return SndDrvPs2.iopcpuframe[key - sndgs.sso.set.voicesspu];
    }
    return MIX_getframe(key - VOICES_BEFORE_MIXER);
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDDRV_startnexttransfer);
#ifdef SKIP_ASM
// Descriptive name: sends a block to the IOP once the last transfer is done (SSX 3's SNDDRV_sendblock).
static inline void sendBlockToIop(unsigned int data, unsigned int addr, int size, int inInterrupt)
{
    sceSifDmaData transfer;

    transfer.data = data;
    transfer.size = size;
    transfer.addr = addr;
    transfer.mode = 0;
    if (inInterrupt) {
        iFlushCache(0);
        while (isceSifDmaStat(snddrvlastdma) >= 0) {
        }
        snddrvlastdma = isceSifSetDma(&transfer, 1);
    } else {
        FlushCache(0);
        while (sceSifDmaStat(snddrvlastdma) >= 0) {
        }
        snddrvlastdma = sceSifSetDma(&transfer, 1);
    }
}

// Starts the next queued sound memory transfer: picks the entry with the highest priority, the lowest id among equals,
// sends its data to the IOP and then a request for it.
void SNDDRV_startnexttransfer(int inInterrupt)
{
    SNDDRVREQUEST request;
    SNDDRVTRANSFER* chosen;
    int count = 0;
    unsigned int best = 0xFFFFFFFF; // the lowest id so far
    unsigned char priority = 0;
    int i;

    for (i = 0; i < MAXTRANSFERS; i++) {
        SNDDRVTRANSFER* entry = &SndDrvPs2.transfers[i];

        if (entry->id != 0) {
            count++;
            if (priority < entry->priority) {
                SndDrvPs2.nexttransfer = i;
                best = entry->id;
                priority = entry->priority;
            } else if (entry->priority == priority && entry->id < best) {
                SndDrvPs2.nexttransfer = i;
                best = entry->id;
            }
            if (count >= (signed char)SndDrvPs2.numtransfers) {
                break;
            }
        }
    }
    chosen = &SndDrvPs2.transfers[(signed char)SndDrvPs2.nexttransfer];
    sendBlockToIop(chosen->src, reinterpret_cast<unsigned int>(SndDrvPs2.staging[0].pbuf), chosen->size, inInterrupt);
    SndDrvPs2.transferactive = 1;
    request.size = sizeof(SNDDRVREQUEST);
    request.type = 1;
    request.id = chosen->id;
    request.staging = SndDrvPs2.staging[0].pbuf;
    request.dst = chosen->dst;
    request.length = chosen->size;
    if (inInterrupt) {
        isceSifSendCmd(0, &request, sizeof(SNDDRVREQUEST), 0, 0, 0);
    } else {
        sceSifSendCmd(0, &request, sizeof(SNDDRVREQUEST), 0, 0, 0);
    }
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDDRV_kicktransfers);
#ifdef SKIP_ASM
// Starts the next queued transfer when none is running. Interrupts are off meanwhile, unless it is called from one.
void SNDDRV_kicktransfers(int inInterrupt)
{
    if (inInterrupt == 0) {
        int status;

        do {
            EE_DI();
            EE_SYNC_P();
            EE_READ_STATUS(status);
        } while (status & EE_STATUS_EIE);
    }
    if (SndDrvPs2.transferactive == 0 && (signed char)SndDrvPs2.numtransfers > 0) {
        SNDDRV_startnexttransfer(inInterrupt);
    }
    if (inInterrupt == 0) {
        EE_EI();
    }
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDDRV_queuetransfer);
#ifdef SKIP_ASM
// Queues one transfer to sound memory, its size rounded up to 64 bytes, and returns its id; type RENDERMODE_IOPCPU copies
// straight to IOP memory. Returns 0 when all 28 slots are taken.
int SNDDRV_queuetransfer(int type, int src, int dst, int size, int priority)
{
    SNDDRVTRANSFER* entry;
    int status;
    int i;

    if (size & 63) {
        size += 64;
        size &= 0xFFFFFFC0; // the match needs it unsigned
    }
    do {
        EE_DI();
        EE_SYNC_P();
        EE_READ_STATUS(status);
    } while (status & EE_STATUS_EIE);
    SndDrvPs2.lasttransferid++;
    if (SndDrvPs2.lasttransferid == 0) {
        SndDrvPs2.lasttransferid = 1;
    }
    if (type == RENDERMODE_IOPCPU) {
        sendBlockToIop(src, dst, size, 0);
        EE_EI();
        return SndDrvPs2.lasttransferid;
    }
    for (i = 0; i < MAXTRANSFERS; i++) {
        entry = &SndDrvPs2.transfers[i];
        if (entry->id == 0) {
            SndDrvPs2.numtransfers++;
            entry->id = SndDrvPs2.lasttransferid;
            entry->src = src;
            entry->dst = dst;
            entry->size = size;
            entry->priority = priority;
            EE_EI();
            SNDDRV_kicktransfers(0);
            return SndDrvPs2.lasttransferid;
        }
    }
    EE_EI();
    return 0;
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDDRV_queuedownload);
#ifdef SKIP_ASM
// Queues a transfer to sound memory in pieces of up to 4 KB. Before each piece it waits until at least 5 of the 28
// queue slots are free. Returns the last piece's id, 0 for a size of 0.
int SNDDRV_queuedownload(int type, int src, int dst, int size, int priority)
{
    int id = 0;
    int chunk;

    while (size > 0) {
        chunk = TRANSFERSIZE;
        if (size <= TRANSFERSIZE - 1) {
            chunk = size;
        }
        while (MAXTRANSFERS - (signed char)SndDrvPs2.numtransfers < 5) {
            SNDDRV_kicktransfers(0);
        }
        id = SNDDRV_queuetransfer(type, src, dst, chunk, priority);
        src += chunk;
        dst += chunk;
        size -= chunk;
    }
    return id;
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDDRV_waittransfer);
#ifdef SKIP_ASM
// Returns 1 once the transfer is no longer queued.
int SNDDRV_waittransfer(int id)
{
    int i;

    if ((signed char)SndDrvPs2.numtransfers <= 0) {
        return 1;
    }
    for (i = 0; i < MAXTRANSFERS; i++) {
        if (SndDrvPs2.transfers[i].id == id) {
            return 0;
        }
    }
    return 1;
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDDRV_transferdone);
#ifdef SKIP_ASM
// Frees the queue slot of a finished transfer and starts the next one.
void SNDDRV_transferdone(int id)
{
    int i;

    for (i = 0; i < MAXTRANSFERS; i++) {
        if (SndDrvPs2.transfers[i].id == id) {
            SndDrvPs2.transferactive = 0;
            SndDrvPs2.numtransfers--;
            SndDrvPs2.transfers[i].id = 0;
            SNDDRV_kicktransfers(1);
            return;
        }
    }
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDDRV_sendblock);
#ifdef SKIP_ASM
// Sends a block to the IOP once the last transfer is done.
void SNDDRV_sendblock(void* data, void* addr, int size, int inInterrupt)
{
    sendBlockToIop(reinterpret_cast<unsigned int>(data), reinterpret_cast<unsigned int>(addr), size, inInterrupt);
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDDRV_transferspace);
#ifdef SKIP_ASM
// Returns the number of free transfer queue slots.
int SNDDRV_transferspace(void)
{
    return MAXTRANSFERS - (signed char)SndDrvPs2.numtransfers;
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDDRV_dmatospr);
#ifdef SKIP_ASM
// Copies count quadwords to the scratchpad; the flag SPRDMA_WAIT waits for the end.
void SNDDRV_dmatospr(int source, int dest, int count, int flags)
{
    int status;

    do {
        status = *D9_CHCR;
    } while (status & DMACHCR_START);
    *D9_MADR = source;
    *D9_SADR = dest;
    *D9_QWC = count;
    *D9_CHCR = DMACHCR_START;
    if (flags & SPRDMA_WAIT) {
        do {
            status = *D9_CHCR;
        } while (status & DMACHCR_START);
    }
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDDRV_dmafromspr);
#ifdef SKIP_ASM
// Copies count quadwords from the scratchpad; the flag SPRDMA_WAIT waits for the end.
void SNDDRV_dmafromspr(int source, int dest, int count, int flags)
{
    int status;

    do {
        status = *D8_CHCR;
    } while (status & DMACHCR_START);
    *D8_MADR = dest;
    *D8_SADR = source;
    *D8_QWC = count;
    *D8_CHCR = DMACHCR_START;
    if (flags & SPRDMA_WAIT) {
        do {
            status = *D8_CHCR;
        } while (status & DMACHCR_START);
    }
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDDRV_clipsegment);
#ifdef SKIP_ASM
// Clips a start and count to the SPU memory limits.
void SNDDRV_clipsegment(int* start, int* count)
{
    if (*start < SndDrvPs2.memlimitlow) {
        int clipped = SndDrvPs2.memlimitlow - *start;

        *start = SndDrvPs2.memlimitlow;
        *count -= clipped;
    }
    if (*start + *count > SndDrvPs2.memlimithigh) {
        *count = SndDrvPs2.memlimithigh - *start;
    }
    if (*start + *count > SndDrvPs2.memlimitreverb) {
        *count = SndDrvPs2.memlimitreverb - *start;
    }
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDPLATFORM_memalloc);
#ifdef SKIP_ASM
// Allocates sound memory: size + 64 bytes of IOP heap for type RENDERMODE_IOPCPU; otherwise finds the first gap of the sorted
// segment table, clipped to the limits, that holds the size in 64-byte units, inserts a segment there and returns its
// address, or 0 when nothing fits.
void* SNDPLATFORM_memalloc(int type, int size)
{
    int start;
    int length;
    int i = 0;
    int j;
    SNDDRVSEGMENT* segment;
    SNDDRVSEGMENT* previous;

    if (type == RENDERMODE_IOPCPU) {
        return sceSifAllocIopHeap(size + 64);
    }
    if (SndDrvPs2.numsegments >= sndgs.sso.set.maxbanks) {
        return 0;
    }
    size += 63;
    size >>= 6;
    if (SndDrvPs2.numsegments == 0) {
        start = SndDrvPs2.memlimitlow;
        length = SndDrvPs2.memlimithigh - SndDrvPs2.memlimitlow;
        SNDDRV_clipsegment(&start, &length);
        if (length < size) {
            return 0;
        }
    } else {
        for (i = 0; i < SndDrvPs2.numsegments; i++) {
            segment = &SndDrvPs2.psegments[i];
            if (i == 0) {
                start = SndDrvPs2.memlimitlow;
            } else {
                previous = &SndDrvPs2.psegments[i - 1];
                start = previous->start + previous->size;
            }
            length = segment->start - start;
            SNDDRV_clipsegment(&start, &length);
            if (length >= size) {
                for (j = SndDrvPs2.numsegments; i < j; j--) {
                    SndDrvPs2.psegments[j] = SndDrvPs2.psegments[j - 1];
                }
                segment = &SndDrvPs2.psegments[i];
                segment->start = start;
                segment->size = size;
                SndDrvPs2.numsegments++;
                return reinterpret_cast<void*>(start << 6);
            }
        }
        previous = &SndDrvPs2.psegments[i - 1];
        start = previous->start + previous->size;
        length = SndDrvPs2.memlimithigh - start;
        SNDDRV_clipsegment(&start, &length);
        if (length < size) {
            return 0;
        }
    }
    segment = &SndDrvPs2.psegments[i];
    segment->start = start;
    segment->size = size;
    SndDrvPs2.numsegments++;
    return reinterpret_cast<void*>(start << 6);
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDPLATFORM_memfree);
#ifdef SKIP_ASM
// Frees sound memory: IOP heap for type RENDERMODE_IOPCPU, else the SPU memory segment starting at the address. Returns 0, or -8
// when no segment starts there.
int SNDPLATFORM_memfree(int type, void* mem)
{
    unsigned int address;
    int i;

    if (type == RENDERMODE_IOPCPU) {
        return sceSifFreeSysMemory(mem);
    }
    address = reinterpret_cast<unsigned int>(mem) >> 6;
    for (i = 0; i < SndDrvPs2.numsegments; i++) {
        SNDDRVSEGMENT* segment = &SndDrvPs2.psegments[i];

        if (segment->start == address) {
            SndDrvPs2.numsegments--;
            for (; i < SndDrvPs2.numsegments; i++) {
                SndDrvPs2.psegments[i] = SndDrvPs2.psegments[i + 1];
            }
            return 0;
        }
    }
    return SNDERR_BADPARAM;
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDPLATFORM_memlimits__Fii);
#ifdef SKIP_ASM
// Sets the SPU memory limits (64-byte units, so a size rounds up to 64): the lower one starts at SPU_FIRSTUNIT (-1 picks
// that), the upper one is at most SPU_UNITS (-1 picks that). Returns 0, or -8 if one is out of range.
int SNDPLATFORM_memlimits(int low, int high)
{
    if (low == -1) {
        SndDrvPs2.memlimitlow = SPU_FIRSTUNIT;
    } else {
        low = (low + 63) >> 6;
        if (low < SPU_FIRSTUNIT) {
            return SNDERR_BADPARAM;
        }
        SndDrvPs2.memlimitlow = low;
    }
    if (high == -1) {
        SndDrvPs2.memlimithigh = SPU_UNITS;
    } else {
        high = (high + 63) >> 6;
        if (high > SPU_UNITS) {
            return SNDERR_BADPARAM;
        }
        SndDrvPs2.memlimithigh = high;
    }
    return 0;
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDDRV_memlargest);
#ifdef SKIP_ASM
// Finds the largest free block of SPU memory: checks the gaps before, between and after the allocated segments, stores
// the block's address in *out and returns its size in bytes.
int SNDDRV_memlargest(int* out)
{
    int start;
    int length;
    int best = 0;
    int i;
    SNDDRVSEGMENT* segment;
    SNDDRVSEGMENT* previous;

    if (SndDrvPs2.numsegments == 0) {
        start = SndDrvPs2.memlimitlow;
        length = SndDrvPs2.memlimithigh - SndDrvPs2.memlimitlow;
        SNDDRV_clipsegment(&start, &length);
        best = length;
        *out = start;
    } else {
        for (i = 0; i < SndDrvPs2.numsegments; i++) {
            segment = &SndDrvPs2.psegments[i];
            if (i == 0) {
                start = segment->start;
                length = segment->start - SPU_FIRSTUNIT;
                SNDDRV_clipsegment(&start, &length);
                if (best < length) {
                    best = length;
                    *out = start;
                }
            } else {
                previous = &SndDrvPs2.psegments[i - 1];
                start = previous->start + previous->size;
                length = segment->start - start;
                SNDDRV_clipsegment(&start, &length);
                if (best < length) {
                    best = length;
                    *out = start;
                }
            }
        }
        previous = &SndDrvPs2.psegments[i - 1];
        start = previous->start + previous->size;
        length = SndDrvPs2.memlimitreverb - start;
        SNDDRV_clipsegment(&start, &length);
        if (best < length) {
            best = length;
            *out = start;
        }
    }
    *out <<= 6;
    return best << 6;
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDPLATFORM_filteradd);
#ifdef SKIP_ASM
// Adds a custom filter to each of a channel's software mixer voices; -7 for other render kinds.
int SNDPLATFORM_filteradd(int key, SNDFILTERDEF* filter)
{
    CHANPUB* chan = &sndgs.chan[key];
    int i;

    if (chan->rendermode & RENDERMODE_MAINCPU) {
        for (i = 0; i < chan->numchan; i++) {
            MIX_filteradd(chan->voices[i] - VOICES_BEFORE_MIXER, i, filter);
        }
        return 0;
    }
    return -7;
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDPLATFORM_filterremove);
#ifdef SKIP_ASM
// Removes a custom filter from each of a channel's software mixer voices. Returns 0.
int SNDPLATFORM_filterremove(int key, int order)
{
    CHANPUB* chan = &sndgs.chan[key];
    int i;

    if (chan->rendermode & RENDERMODE_MAINCPU) {
        for (i = 0; i < chan->numchan; i++) {
            MIX_filterremove(chan->voices[i] - VOICES_BEFORE_MIXER, order);
        }
    }
    return 0;
}
#endif

// The unit's .data, at the end of the file (doc/data_sections.md).
#include "snddrv.h"

int snddrvbound = 0;
SNDPLATFORMSTATE SndDrvPs2 __attribute__((aligned(64))) = { { 0 } };
// The DTS encoder's functions, which DTSENC_install sets.
int (*snddtsgetsizes)(int, int, int*, int*) __attribute__((aligned(64))) = 0;
int (*snddtsinit)(int, int, char*) = 0;
int (*snddtsencode)(char**, int, char*) = 0;
char snddrvvu0save[0x210] __attribute__((aligned(16))) = { 0 };
char snddrvthreadstack[THREADSTACKSIZE] __attribute__((aligned(16))) = { 0 };
int snddrvthreadid = 0;
char snddrvcmdbuffer[PACKETBUFSIZE] __attribute__((aligned(64))) = { 0 };
unsigned char snddrvdefaultfx[24] = {
    'F', 'X', 0, 0, 4, 0, 0, 250, // four delay lines, one after the other
    0, 100, 64, 0,
    0, 70, 64, 95,
    0, 49, 76, 0,
    0, 34, 76, 95,
};
int sndreverbmemsize[10] = { 16, 140992, 139072, 149568, 159712, 175584, 194240, 229440, 229440, 146432 };
int snddrvfxchanges = 0;
SNDDRVSOURCE sndspkrlayout0[6] = {
    { 0, 32767 }, { 0, 32767 }, { 0, 32767 }, { 0, 32767 }, { 0, 32767 }, { 0, 32767 },
};
SNDDRVSOURCE sndspkrlayout3[6] = {
    { -8192, 32767 }, { 0, 32767 }, { 8192, 32767 }, { 8192, 32767 }, { -8192, 32767 }, { 0, 0 },
};
SNDDRVSOURCE sndspkrlayout3swapped[6] = {
    { -8192, 32767 }, { 0, 32767 }, { 8192, 32767 }, { -8192, 32767 }, { 8192, 32767 }, { 0, 0 },
};
SNDDRVSOURCE sndspkrlayout5[4] = {
    { -8192, 32767 }, { 8192, 32767 }, { 8192, 32767 }, { -8192, 32767 },
};
SNDDRVSOURCE sndspkrlayout5swapped[4] = {
    { -8192, 32767 }, { 8192, 32767 }, { -8192, 32767 }, { 8192, 32767 },
};
int snddrvlastdma = 0;
char* sndlibauthor = "SNDAUTHOR:  Dave Mercier, Thursday 05:15PM Aug 02, 2001, V7.23.00";

