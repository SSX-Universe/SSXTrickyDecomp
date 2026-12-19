# ident_B: 0x2D0000-0x30F960 (end of .text)

Method: the Ghidra cross-game table `/mnt/c/Ghidra/analysis/crossgame/tricky_vs_ssx3_matches.tsv` (tiers exact/string/callee/mnem/bsim, via SSX 3's current `ssx3_us.yaml` units), then checked by size arithmetic (a unit boundary is "high" when the Tricky span equals the SSX 3 unit size and the first function matches the unit's first function), objdump of `disc/SLUS_203.26` for the odd cases, and Tricky's own strings. SSX 3 yaml offsets = vram - 0xFF000 (same as Tricky), so SSX 3 unit `0x2b5dd8` is vram 0x3B4DD8. All addresses below are Tricky vram. No file in the checkout was edited (note: the checkout's `asm/` was being regenerated while I worked; I only used a snapshot taken at the start plus objdump on the disc ELF).

Big picture of the range:
- 0x2CFEB0-0x2E55B0: **EA SND library (older SND, with the DTS encoder and snddrv)**, in SSX 3's own file order for most files. Not REAL/realcore: realcore ends before 0x2D0000.
- 0x2E55B0-0x2F2880: Sony SDK in this order: libgraph, libdma, libdev, libpad, libcdvd, libmpeg, libipu, libmc.
- 0x2F2880-0x2F44C0: Sony libm (tanf, fmodf, logf ...).
- 0x2F44C0-0x2FA1B8: GCC runtime (libgcc2 + C++ cp/ runtime: exception, fp-bit/dp-bit, frame, new, tinfo, tinfo2).
- 0x2FA1B8-0x3063C0: newlib libc.
- 0x3063C0-0x30E4D8: Sony libkernl; 0x30E4D8-0x30F960: libgcc2 long-long routines.

## 1. Unit table (address order, no holes)

Confidence: high = first function matches SSX 3's unit-first function AND sizes agree; med = one of the two; low = guess from order/size. "SSX3" = unit in ../ssx3/config/ssx3_us.yaml. Boundaries are all real function starts (checked against the splat function list, or objdump where noted).

| start | end | proposed unit | SSX 3 counterpart | evidence | conf |
|---|---|---|---|---|---|
| 0x2CFEB0 | 0x2D0510 | snd/cmn/ssysinit | snd/cmn/ssysinit | 2CFEB0 matches SSX3 3B4DD8 (first fn); 2D0080/2D0260/2D0430 map to SNDSYS_setopts/init/restore. Starts BEFORE my range (ident_A's tail) | high |
| 0x2D0510 | 0x2D05A0 | snd/cmn/ssysreal | snd/cmn/ssysreal | 0x90 bytes in both (3 fns: 0xC,0x20,0x58) | med |
| 0x2D05A0 | 0x2D0968 | snd/cmn/sserver | snd/cmn/sserver | 2D0698 = SNDSYSI_100hzserver (bsim); SSX3 file is 0x430, Tricky 0x3C8 | med |
| 0x2D0968 | 0x2D0A80 | snd/cmn/sclnt100 | snd/cmn/sclnt100 | 2D0968 callee-match SNDSYS_add100hzclient, first fn of SSX3 unit, size 0x118 both | high |
| 0x2D0A80 | 0x2D0AC0 | snd/cmn/susercb (guess) | snd/cmn/susercb | two 0x1C stubs calling snddrv functions; SSX3 file is 0xF8, so name is a guess | low |
| 0x2D0AC0 | 0x2D0E98 | snd/cmn/smemman | snd/cmn/smemman (+ smemhigh) | 2D0AC0/2D0AF0/2D0DD0 exact = SNDMEMI_constrain/init/free; 2D0B60 (exact) = SNDMEMI_percentused sits INSIDE smemman here (SSX3 later split it as smemhigh); SSX3 smemlmt/smemlargest/spoutlat not present yet | med |
| 0x2D0E98 | 0x2D1200 | snd/cmn/sbadd | snd/cmn/sbadd | first fn match (userdatacallback), 0x368 both | high |
| 0x2D1200 | 0x2D13D8 | snd/cmn/sbremove | snd/cmn/sbremove | first fn, 0x1D8 both | high |
| 0x2D13D8 | 0x2D1428 | snd/cmn/sbvalid | snd/cmn/sbvalid | exact, 0x50 | high |
| 0x2D1428 | 0x2D1448 | snd/cmn/sbhdrsze | snd/cmn/sbhdrsze | exact, 0x1C/0x20 | high |
| 0x2D1448 | 0x2D14D0 | snd/cmn/sbhdrcpy | snd/cmn/sbhdrcpy | 0x88 both | high |
| 0x2D14D0 | 0x2D1570 | snd/cmn/sbnkuse | snd/cmn/sbnkuse | 0xA0 both | high |
| 0x2D1570 | 0x2D1680 | snd/cmn/sbpatinf | snd/cmn/sbpatinf | 0x110 vs 0x118 | high |
| 0x2D1680 | 0x2D1718 | snd/cmn/sresopat | snd/cmn/sresopat | 0x98 both | high |
| 0x2D1718 | 0x2D17B0 | snd/cmn/sbplay | snd/cmn/sbplay | 0x98 both | high |
| 0x2D17B0 | 0x2D2A88 | snd/cmn/sst | snd/cmn/sst | 0x12D8 vs 0x11B8 (Tricky has extra fns 2D1960, 2D1E30-2D2090, 2D2178, 2D24E0-2D2948 = createfile/queue paths); last fn 2D2968 = SNDSTRM_purge | high |
| 0x2D2A88 | 0x2D2B08 | snd/cmn/sstovrhd | snd/cmn/sstovrhd | first fn, 0x80 both | high |
| 0x2D2B08 | 0x2D2C10 | snd/cmn/sststat | snd/cmn/sststat | first fn | high |
| 0x2D2C10 | 0x2D2D50 | snd/cmn/sstrstat | snd/cmn/sstrstat | 0x140 both | high |
| 0x2D2D50 | 0x2D2DB0 | snd/cmn/ssthold | snd/cmn/ssthold | 0x60 vs 0x68 | high |
| 0x2D2DB0 | 0x2D2E10 | snd/cmn/sstqreqi+sstcrtap (two stubs: 2D2DB0, 2D2DD8) | sstqreqi / sstqueuemem / sstcrtap | 2D2DB0 wraps SNDSTRMI_queue (as SSX3 sstqreqi); 2D2DD8 wraps SNDSTRMI_create (createtap?). Keep as two 1-fn files or one _Unknown | low |
| 0x2D2E10 | 0x2D2E50 | snd/cmn/sstvol | snd/cmn/sstvol | calls SNDvol (2D3108) after getstreamptr; sits just before sstautov | med |
| 0x2D2E50 | 0x2D2EB8 | snd/cmn/sstautov | snd/cmn/sstautov | first fn, 0x68 vs 0x60 | high |
| 0x2D2EB8 | 0x2D2F10 | snd/cmn/sst3dpos | snd/cmn/sst3dpos | callee match, calls SND3dpos | high |
| 0x2D2F10 | 0x2D2F50 | snd/cmn/sstpmult | snd/cmn/sstpmult | calls SNDpitchmult (2D31B8) | med |
| 0x2D2F50 | 0x2D2F90 | snd/cmn/sstsetgl | snd/cmn/sstsetgl | calls STREAM fn (2C7270) after getstreamptr: SNDSTRM_setgreedylevel | med |
| 0x2D2F90 | 0x2D3048 | snd/cmn/smasterv | snd/cmn/smasterv | first fn, 0xB8 both | high |
| 0x2D3048 | 0x2D3108 | snd/cmn/sautovol | snd/cmn/sautovol | 0xC0 both | high |
| 0x2D3108 | 0x2D31B8 | snd/cmn/svol | snd/cmn/svol | first fn | high |
| 0x2D31B8 | 0x2D3260 | snd/cmn/spitch | snd/cmn/spitch | callee | high |
| 0x2D3260 | 0x2D32B8 | snd/cmn/sstop | snd/cmn/sstop | first fn, 0x58 | high |
| 0x2D32B8 | 0x2D3338 | snd/cmn/sstopall | snd/cmn/sstopall | first fn | high |
| 0x2D3338 | 0x2D3358 | snd/cmn/sover | snd/cmn/sover | first fn | high |
| 0x2D3358 | 0x2D3480 | snd/cmn/stimerem | snd/cmn/stimerem | first fn, 0x128 | high |
| 0x2D3480 | 0x2D3548 | snd/cmn/s3dlow | snd/cmn/s3dlow | fuzzy match SND3dpos, 0xC8 both | med |
| 0x2D3548 | 0x2D3718 | snd/cmn/seffect | snd/cmn/seffect | 2D35F8 = SNDI_fxbuslevel (bsim, inside seffect); Tricky order differs from SSX3 (seffect after s3dlow here) | med |
| 0x2D3718 | 0x2D37E8 | snd/cmn/sctlfilt | snd/cmn/sctlfilt | first fn, 0xC8 vs 0xD0 | high |
| 0x2D37E8 | 0x2D4440 | snd/cmn/smidi | snd/cmn/smidi | first fn exact, 0xC58 vs 0xC68 | high |
| 0x2D4440 | 0x2D45A8 | snd/cmn/smidplay | snd/cmn/smidplay | 0x168 both | high |
| 0x2D45A8 | 0x2D4660 | snd/cmn/smidptch | snd/cmn/smidptch | 0xB8 both | high |
| 0x2D4660 | 0x2D4740 | snd/cmn/smidaz | snd/cmn/smidaz | 0xE0 both | high |
| 0x2D4740 | 0x2D4808 | snd/cmn/sseqpaus | snd/cmn/sseqpaus | 0xC8 both | high |
| 0x2D4808 | 0x2D4888 | snd/cmn/sseqres | snd/cmn/sseqres | 0x80 both | high |
| 0x2D4888 | 0x2D4978 | snd/cmn/sseqvol | snd/cmn/sseqvol | 0xF0 both | high |
| 0x2D4978 | 0x2D4A08 | snd/cmn/sseqavol | snd/cmn/sseqavol | 0x90 both | high |
| 0x2D4A08 | 0x2D4A60 | snd/cmn/sseqstat | snd/cmn/sseqstat | 0x58 both | high |
| 0x2D4A60 | 0x2D4AB0 | snd/cmn/splysdef | snd/cmn/splysdef | 0x50 vs 0x58 | high |
| 0x2D4AB0 | 0x2D5148 | snd/cmn/salloc | snd/cmn/salloc | exact first fn, 0x698 vs 0x6C8. (scalcfx, 0x70, absent in Tricky) | high |
| 0x2D5148 | 0x2D51F8 | snd/cmn/slib | snd/cmn/slib | first fn | med |
| 0x2D51F8 | 0x2D5350 | snd/cmn/sclcptch | snd/cmn/sclcptch | first fn, 0x158 vs 0x178 | high |
| 0x2D5350 | 0x2D5410 | snd/cmn/spatkey | snd/cmn/spatkey | exact, 0xC0 both | high |
| 0x2D5410 | 0x2D5960 | snd/cmn/stpparse | snd/cmn/stpparse | first fn | high |
| 0x2D5960 | 0x2D60B0 | snd/cmn/stagpat | snd/cmn/stagpat | exact first fn, 0x750 vs 0x758 | high |
| 0x2D60B0 | 0x2D65F0 | snd/cmn/spat2hdr | snd/cmn/spat2hdr | first fn, 0x540 vs 0x580 | high |
| 0x2D65F0 | 0x2D6910 | snd/cmn/sgparse + satospkr (2D65F0-2D68A8 and 2D68A8-2D6910) | sgparse / satospkr | not matched; position and size only (0x320 total vs 0x260+0x570) | low |
| 0x2D6910 | 0x2D6928 | snd/cmn/spantoaz | snd/cmn/spantoaz | exact, 0x18 both | high |
| 0x2D6928 | 0x2D6A18 | snd/cmn/srandom | snd/cmn/srandom | callee, 0xEC vs 0x130 | med |
| 0x2D6A18 | 0x2D6AD0 | snd/cmn/sbend | snd/cmn/sbend | first fn, 0xB4 vs 0xB8 | high |
| 0x2D6AD0 | 0x2DA8D8 | snd/ps2/dtsencoder | snd/ps2/dtsencoder | first fn exact SNDSYS_linkdtsencoder; ~28 exact matches DTSENC_*; size 0x3E08 vs 0x3E78. Surprising: Tricky already has the DTS encoder | high |
| 0x2DA8D8 | 0x2DECAC | snd/ps2/snddrv | snd/ps2/snddrv | first fn bsim; 2DBC10 'libsd.irx'/'snddrv.irx' string match = SNDDRV_thread; last fn 2DEBF8 precedes SNDI_memcpy | high |
| 0x2DECAC | 0x2DEDC0 | _Unknown/snd_memcpy (asm, 0x110) | SSX3 asm 0x2c61e8 (SNDI_memcpy + 003C52C8 branching into it) | 0x110 both; called by every snd file. This fn is hand-written asm (likely stays asm) | high |
| 0x2DEDC0 | 0x2DEF00 | snd/cmn/ssysserv | snd/cmn/ssysserv | exact, 0x140 both. SSX3's ssys.cpp (0xD20) is NOT between snddrv and ssysserv here | high |
| 0x2DEF00 | 0x2DEFE8 | snd/cmn/srender | snd/cmn/srender | exact, 0xE8 both | high |
| 0x2DEFE8 | 0x2DF158 | snd/cmn/smath64 | snd/cmn/smath64 | 0x170 vs 0x180; SSX3 slinklst (0x108) absent | high |
| 0x2DF158 | 0x2DF1D8 | snd/cmn/sballoc | snd/cmn/sballoc | exact, 0x80 both | high |
| 0x2DF1D8 | 0x2DFCF0 | snd/cmn/spktplay | snd/cmn/spktplay | exact first fn, 0xB18 vs 0xBB8; 2DF238 exact SNDPKTPLAYI_overhead | high |
| 0x2DFCF0 | 0x2DFDA0 | snd/cmn/sfxlevel | snd/cmn/sfxlevel | 0xB0 vs 0xAC; sits here, not in SSX3's order | med |
| 0x2DFDA0 | 0x2DFE78 | snd/cmn/srelease | snd/cmn/srelease | first fn, 0xD8 vs 0xE0 | high |
| 0x2DFE78 | 0x2DFF90 | snd/cmn/sattrdef | snd/cmn/sattrdef | first fn; 0x118 incl. 2DFEF0 (0x9C) vs SSX3 0x88 | med |
| 0x2DFF90 | 0x2DFFE8 | snd/cmn/srrange | snd/cmn/srrange | first fn, 0x58 both | high |
| 0x2DFFE8 | 0x2E00E0 | snd/cmn/sgettag | snd/cmn/sgettag | first fn, 0xF8 vs 0xF0 | high |
| 0x2E00E0 | 0x2E1030 | snd/mix/smixer (+ sdefaultspeakers? merged) | snd/mix/smixer | 2E0348 (bsim) is deep inside SSX3's bigger smixer; tail 2E1030 smixfram boundary exact. Start is a guess: 2E00E0 (0x20)+2E0100 (0x248) may be sdefaultspeakers (SSX3 0x180) | low |
| 0x2E1030 | 0x2E1078 | snd/mix/smixfram | snd/mix/smixfram | first fn, 0x48 vs 0x44 | high |
| 0x2E1078 | 0x2E1138 | snd/mix/smixptch | snd/mix/smixptch | first fn, 0xB8 vs 0xC0 | high |
| 0x2E1138 | 0x2E11E8 | snd/mix/smixclip | snd/mix/smixclip | first fn; smixtmul (0x40) absent | high |
| 0x2E11E8 | 0x2E12A0 | snd/mix/smixhip | snd/mix/smixhip | first fn callee, 0xB8 vs 0xD0 | med |
| 0x2E12A0 | 0x2E1360 | snd/mix/smixlowp | snd/mix/smixlowp | calls the lowpass helpers 2E3C90/2E3CC0; 0xC0 vs 0x128 | low |
| 0x2E1360 | 0x2E13F8 | snd/mix/smixfilt | snd/mix/smixfilt | first fn, 0x98 vs 0x120 | med |
| 0x2E13F8 | 0x2E1530 | snd/mix/sfilter | snd/mix/sfilter | 2E14E0 callee-matches into sfilter; sizes differ (0x138 vs 0x320) | low |
| 0x2E1530 | 0x2E1578 | snd/mix/sinit16 | snd/mix/sinit16 | exact first fn, 0x48 both | high |
| 0x2E1578 | 0x2E15C0 | snd/mix/sinitxa | snd/mix/sinitxa | exact first fn, 0x48 both | high |
| 0x2E15C0 | 0x2E1600 | snd/mix/sinitut | snd/mix/sinitut | 0x40 (incl 8-byte empty stub 2E15F8) vs 0x60 | med |
| 0x2E1600 | 0x2E17D0 | snd/mix/supmutf | snd/mix/supmutf | 0x1D0 vs 0x1C0 | med |
| 0x2E17D0 | 0x2E19E8 | snd/mix/supmutlf | snd/mix/supmutlf | 0x218 incl stub 2E19E0 vs 0x1D8; SSX3 supmutpf (0x308) absent | med |
| 0x2E19E8 | 0x2E1AF0 | snd/mix/supf | snd/mix/supf | bsim first fn, 0x108 vs 0x110 | med |
| 0x2E1AF0 | 0x2E1BE8 | snd/mix/suplf | snd/mix/suplf | 0xF8 vs 0x100 | med |
| 0x2E1BE8 | 0x2E1D80 | snd/mix/suppf | snd/mix/suppf | first fn, 0x198 both | high |
| 0x2E1D80 | 0x2E2B98 | _Unknown/snd_mix_xa_block (smixconv / supxaf / supxalf / supxapf / eaxadecf, merged) | snd/mix/smixconv ... supxapf, snd/extern/coda/* | 0xE18 bytes; 8-byte empty stubs at 2E1FA0 and 2E24B0 are probably object ends but sizes do not line up with SSX3 files. Leave merged | low |
| 0x2E2B98 | 0x2E3620 | snd/extern/coda/cmn/mtdecf | snd/extern/coda/cmn/mtdecf | exact fns 2E2B98..2E2E98 map into mtdecf; 0xA88 vs 0xF38 (SSX3 grew). Start is where matches begin | med |
| 0x2E3620 | 0x2E39D0 | snd/extern/coda/ps2/lpcsynthesis | snd/extern/coda/ps2/lpcsynthesis | exact first fn, 0x3B0 vs 0x3AC | high |
| 0x2E39D0 | 0x2E3A5C | snd/mix/sfft16 (partial) | snd/mix/sfft16 | 2E3A48 exact = SSX3's last sfft16 fn; Tricky is 0x8C vs 0x110 | low |
| 0x2E3A5C | 0x2E3E40 | _Unknown/snd_mix_lowpass (sflpf / sfhpffir8 helpers) | snd/mix/sflpf, sfhpffir8 | 2E3C90/2E3CC0 used by smixlowp | low |
| 0x2E3E40 | 0x2E3F10 | snd/cmn/SNDI_sin | snd/cmn/SNDI_sin | first fn bsim, 0xD0 both | high |
| 0x2E3F10 | 0x2E3FE0 | snd/cmn/SNDI_cos | snd/cmn/SNDI_cos | first fn bsim, 0xD0 both | high |
| 0x2E3FE0 | 0x2E4300 | _Unknown/snd_math (soft-float users: 2E3FE0, 2E4238, 2E4260, 2E4280) | - | call fptodp/__muldf3 and sin/cos | low |
| 0x2E4300 | 0x2E4510 | snd/mix/sfclip | snd/mix/sfclip | first fn, 0x210 vs 0x20C | high |
| 0x2E4510 | 0x2E4BD8 | _Unknown/snd_mix_effects (sfrsf / sfamplf / sfreson... older, fewer effects) | snd/mix/sf* | 0x6C8, no matches | low |
| 0x2E4BD8 | 0x2E4CA0 | snd/cmn/SNDI_findprime | snd/cmn/SNDI_findprime | first fn exact, 0xC4 vs 0xC8 | high |
| 0x2E4CA0 | 0x2E5218 | _Unknown/snd_effects_tail | - | 0x578: effect create/destroy using smemman, SNDI_findprime and sgetdata | low |
| 0x2E5218 | 0x2E5490 | snd/ps2/snddrv_tail | snd/ps2/snddrv_tail | first 2 fns exact (SNDDRV_getmastervoice/getsamplechan), 0x278 vs 0x298 | high |
| 0x2E5490 | 0x2E5528 | snd/cmn/spktctoh | snd/cmn/spktctoh | first fn, 0x98 both | high |
| 0x2E5528 | 0x2E55B0 | snd/cmn/sgetdata | snd/cmn/sgetdata | first fn (SNDI_getb), 0x88 vs 0x90. Order differs from SSX3 | med |
| 0x2E55B0 | 0x2E5650 | sce/libgraph/graph002 | sce/libgraph/graph002 | 2E55B0 = sceGsResetPath: verified in code (resets GIF/VIF1/VU1 regs 0x10003C10/3C20/3000, VU CPCOND 0x404) | med |
| 0x2E5650 | 0x2E56E0 | sce/libgraph/graph012 (guess) | sce/libgraph/graph012 | 0x8C path-status/sync helper (reads 0x10009000/0x1000A000/0x10003C00/0x10003020 bits); position only | low |
| 0x2E56E0 | 0x2E5800 | sce/libgraph/graph001 | sce/libgraph/graph001 | 2E56E0 = sceGsResetGraph (GsPutIMR, CSR 0x12001000, DisableIntc 2); 2E57F0 = sceGsGetGParam (returns &gparam). Order reversed vs SSX3 (graph002 first in Tricky) | high |
| 0x2E5800 | 0x2E62B0 | sce/libdma/libdma | sce/libdma/libdma | memclr/sceDmaGetChan/sceDmaReset/sceDmaPutEnv exact; 8 x "libdma: sync timeout" fns (2E5B88-2E61A0) = sceDmaSend/Recv family. SSX3's unit also starts with WaitDma/WatchDma/CheckAddress, which are not in front here | high |
| 0x2E62B0 | 0x2E6C18 | _Unknown/sce_libdev_main (SSX3: 0x2ff678 asm) | 0x2ff678 asm | first fn exact (FUN_003FE678), 0x968 vs 0x9E8 | high |
| 0x2E6C18 | 0x2E6F48 | sce/libdev/devvif0 | sce/libdev/devvif0 | sceDevVif0Reset/Pause/Continue/Sync/GetCnd exact; 0x330 both | high |
| 0x2E6F48 | 0x2E82F0 | sce/libpad/libpad | (inside SSX3 asm 0x300390, wrongly commented "SIF RPC") | string 'libpad: ...'; all fns only call sceSifCallRpc/printf. SSX3's 0x300390 asm = libpad + libcdvd main. scePadPortOpen etc. already named in Tricky | high |
| 0x2E82F0 | 0x2E9728 | _Unknown/sce_libcdvd_main (cdvd001-style) | (rest of SSX3 asm 0x300390) | 2E82F0 alarm callback (iSignalSema) + semaphore + 'Libcdvd bind err' strings; exact matches to sceCdSync/Init/etc. | med |
| 0x2E9728 | 0x2E9908 | sce/libcdvd/cdvd005 | sce/libcdvd/cdvd005 | sceCdRead exact, 0x1E0 both | high |
| 0x2E9908 | 0x2E9B98 | sce/libcdvd/cdvd009 | sce/libcdvd/cdvd009 | sceCdGetToc exact, 0x290 both | high |
| 0x2E9B98 | 0x2E9C48 | _Unknown/sce_libcdvd_002E9B98 | - | 0xB0 ncmd fn with no SSX3 counterpart (older SDK) | low |
| 0x2E9C48 | 0x2E9CE0 | sce/libcdvd/sceCdGetDiskType | asm 0x303268 sceCdGetDiskType | 0x98 both, position | med |
| 0x2E9CE0 | 0x2E9D78 | sce/libcdvd/cdvd015 | sce/libcdvd/cdvd015 | sceCdGetError exact, 0x98 | high |
| 0x2E9D78 | 0x2E9E70 | sce/libcdvd/cdvd039 | sce/libcdvd/cdvd039 | sceCdReadClock exact, 0xF8 both. Tricky has no PowerOff/Mmode/TrayReq (older SDK) | high |
| 0x2E9E70 | 0x2EA4B8 | sce/libmpeg/mpeg (SSX3 asm 0x303708) | asm 0x303708 | 2E9E70 = sceMpegInit (position: next fn 2E9F10 is sceMpegCreate, string match), exact GetPicture* run; 0x648 both | high |
| 0x2EA4B8 | 0x2EA570 | sce/libmpeg/alalc | sce/libmpeg/alalc | _sceMpegAlalcInit exact first fn, 0xB8 vs 0xC0 | high |
| 0x2EA570 | 0x2EAA40 | _Unknown/sce_libmpeg_internals | asm 0x303e10 | first fn string match; 0x4D0 vs 0x498 | high |
| 0x2EAA40 | 0x2EB5D0 | sce/libmpeg/init | sce/libmpeg/init | 2EAA40 is the 0x10 first fn (SSX3 first fn at 4032A8 is 0x10 too); _ErrMessage, _RefImageInit, _sequenceExtension strings | high |
| 0x2EB5D0 | 0x2EB630 | sce/libmpeg/defhandler | sce/libmpeg/defhandler | 6 x 0xC stub handlers ('Unknown Extension', '_sequenceScalableExtension() is not implemented' ...) | med |
| 0x2EB630 | 0x2F0AB8 | _Unknown/sce_libmpeg_decode (motion comp / VLC / csc; SSX3 asm 0x304e00) | asm 0x304e00 | 0x5488 vs 0x5510; _motionComp0, _getAllRefs, _doMC, _slice0, _decMB0, _decPicture, _doCSC (2F0398), _doCSC2 (2F05C8) string matches. Sony libmpeg has mpc.o/vlc.o/csc.o objects inside; csc.o plausibly starts at 2F0398 | high (outer), low (inner) |
| 0x2F0AB8 | 0x2F0E28 | sce/libipu/libipu | sce/libipu/libipu | first fn callee (setD3_CHCR), sceIpuRestartDMA/sceIpuSync exact, 0x370 vs 0x390 | high |
| 0x2F0E28 | 0x2F10C8 | sce/libipu/ipuinit | sce/libipu/ipuinit | first fn callee (setD4_CHCR), sceIpuInit exact, 0x2A0 both | high |
| 0x2F10C8 | 0x2F2880 | sce/libmc/libmc | asm 0x30a940 (commented "SIF RPC", really libmc) | 'bind error libmc', 'libmc: too old release of mcserv.irx' strings; 0x17B8 vs 0x17F0 | high |
| 0x2F2880 | 0x2F44C0 | sce/libm/libm (one unit; no inner file bounds) | asm 0x30d028 (inside) | tanf, fmodf, logf, __ieee754_fmodf/logf, matherr (2F40D0), isnanf exact vs SSX3 names; Tricky has no libmrpc/libscf; internal newlib-libm object bounds unknown (candidates: w_fmodf 2F2908, w_logf 2F2A48, e_fmodf 2F2B90, e_logf 2F2DE0, k_standard 2F34E8 (0x94C), s_matherr 2F40D0, s_isnan 2F4200) | high (outer) |
| 0x2F44C0 | 0x2F44E0 | libgcc/_main | inside SSX3 asm 0x30d028 | __main exact vs SSX3 __main, libgcc2.c | high |
| 0x2F44E0 | 0x2F5480 | libgcc/exception_eh (C++ EH core: __default_terminate, __terminate, eh matching, __cp_push_exception ...) | inside SSX3 asm 0x311410 | exact vs SSX3 all the way; __terminate exact. File name guess (GCC 2.95 cp/exception.cc as built into libgcc) | med |
| 0x2F5480 | 0x2F54E0 | libgcc/_muldi3 | inside SSX3 asm 0x311c18 | __muldi3 exact, 0x60 | high |
| 0x2F54E0 | 0x2F54E8 | libgcc/_pure_virtual (8 bytes) | - | `j __terminate` (2F44F0) | high |
| 0x2F54E8 | 0x2F5AB8 | libgcc/_udivdi3 | - | __udivdi3 exact, 0x5D0 | high |
| 0x2F5AB8 | 0x2F67B0 | libgcc/dp-bit | - | __pack_d..dptofp exact run (SSX3 names dpadd/dpsub/dpmul/dpdiv/dpcmp/litodp/dptoli/dptoul/dptofp); ends at dptofp (0x54) | high |
| 0x2F67B0 | 0x2F6F08 | libgcc/exception_misc (C++: set_terminate, __default_unexpected, __cp_exception_info, bad_exception/exception type_info, uncaught_exception, __throw_bad_cast/typeid) | SSX3 same, unsplit | runs 2F67B0..2F6E80 + __tf13bad_exception 2F6E30 + __tf9exception 2F6EC8. HIDDEN function starts inside 2F6AD0: 2F6C88, 2F6D08, 2F6D88 (see section 3). Note: the yaml's tu_002BAB58 ends at 2F6EB0, mid-file | med |
| 0x2F6F08 | 0x2F7AE8 | libgcc/fp-bit | - | __pack_f exact, __unpack_f, __negsf2, __make_fp, fptoui, fptodp exact; fptodp is the last (0x40) | high |
| 0x2F7AE8 | 0x2F8B18 | libgcc/frame | - | 2F8730 = __deregister_frame_info (exact SSX3 name), 2F87A8 = __deregister_frame, 2F8680/2F86A8/2F86D8/2F8700 = __register_frame_info / __register_frame / __register_frame_info_table / __register_frame_table (malloc in the second and fourth). 2F87C8 (0x1D8) = __frame_state_for-style user. ends before set_new_handler | high |
| 0x2F8B18 | 0x2F8D68 | libstdc++/new (set_new_handler, placement new, bad_alloc, operator new, operator new[]) | - | 2F8B18 swaps the global new-handler pointer and returns the old one, 2F8B28/2F8B30 return their 2nd arg (new(size_t,void*), new[]), 2F8B38 bad_alloc::what, 2F8B48 __tf9bad_alloc, 2F8B98 ~bad_alloc; HIDDEN starts 2F8BC8 (operator new: malloc loop, throws bad_alloc) and 2F8CF0 (operator new[]) lie inside asm-gap, not in the splat function list | high |
| 0x2F8D68 | 0x2F9AF0 | libstdc++/tinfo | - | __user_type_info, __si_type_info, __class_type_info, rtti_class/si/user (2F8DD8-2F8E20), 2F8E40..2F8F08 (dcast helpers), __tf10bad_typeid, __tf8bad_cast, type_info (2F93F8), type_info::operator== (2F9438), __dynamic_cast (2F9460, 0x4C8) | high |
| 0x2F9AF0 | 0x2FA1B8 | libstdc++/tinfo2 | - | 16 x 0x38 ctors of builtin type_infos (2F9AF0-2F9E70) then __tf17__array_type_info .. __tf19__pointer_type_info; boundary equals unit tu_002F9AF0's start | high |
| 0x2FA1B8 | 0x2FA1D8 | libc/abort | - | 0x20, called by __default_terminate (2F44E0) | med |
| 0x2FA1D8 | 0x2FA230 | libc/assert | - | libc____assert_fail (0x38) + 2FA210 (0x20) wrapper | med |
| 0x2FA230 | 0x2FA258 | libc/atoi | SSX3 asm 0x31705c (inside) | exact vs SSX3 atoi | high |
| 0x2FA258 | 0x2FA330 | libc/bsearch | - | bsim vs SSX3 bsearch, 0xD8 | med |
| 0x2FA330 | 0x2FA4F0 | _Unknown/libc_002FA330 (6 small fns) | - | callee/bsim only (SSX3 418D48, 418E68 area) | low |
| 0x2FA4F0 | 0x2FA780 | libc/findfp | - | 2FA4F0 = std (exact), 2FA6B8 = __sinit (bsim), plus _cleanup-style fns | med |
| 0x2FA780 | 0x2FA818 | libc/fwalk | - | _fwalk bsim, 0x98 | med |
| 0x2FA818 | 0x2FA850 | libc/malloc (wrappers malloc 0x28, free 0x10) | - | names from Tricky; call _malloc_r/_free_r | med |
| 0x2FA850 | 0x2FB220 | libc/mallocr (_malloc_r/_free_r/ ...) | - | 0x258 + 0x778 + ... | med |
| 0x2FB220 | 0x2FB2B4 | libc/memcmp | libc/memcmp | exact, 0x94 both | high |
| 0x2FB2B4 | 0x2FB364 | libc/memcpy | inside asm 0x31705c | exact, 0xB0 | high |
| 0x2FB364 | 0x2FB468 | libc/memmove | - | exact, 0x104 | high |
| 0x2FB468 | 0x2FB528 | libc/memset | - | exact; function ends at 2FB528 (jr ra) | high |
| 0x2FB528 | 0x2FB538 | _Unknown/unk_002FB528 (two 8-byte empty stubs at 2FB528 and 2FB530) | - | objdump: `jr ra; nop` twice. NOT memset's tail. Unit is correct as is (0x10) | high |
| 0x2FB538 | 0x2FB5C8 | libc/printf | - | 2FB578 = printf (bsim) currently named `bruh` in Tricky; 2FB538 is the 0x40 varargs prologue fn next to it (_printf_r-style) | med |
| 0x2FB5C8 | 0x2FBFF0 | libc/qsort | - | qsort bsim, 0xA28 | med |
| 0x2FBFF0 | 0x2FC590 | libc/realloc (realloc 0x30 + _realloc_r 0x570) | - | names from Tricky | med |
| 0x2FC590 | 0x2FCA28 | _Unknown/libc_002FC590 (12 small fns: 0x60..0xF0) | - | not matched (SSX3 has no names at 417xxx there) | low |
| 0x2FCA28 | 0x2FCAA0 | libc/sprintf | - | callee | med |
| 0x2FCAA0 | 0x2FCB28 | libc/sscanf | - | callee, 0x88 | med |
| 0x2FCB28 | 0x2FCC98 | _Unknown/libc_002FCB28 (scanf helpers) | - | bsim __svscan-like | low |
| 0x2FCC98 | 0x2FCD4C | libc/stricmp (Tricky name `stricmp_`) | - | existing name | low |
| 0x2FCD4C | 0x2FCE78 | libc/strcat | - | bsim | med |
| 0x2FCE78 | 0x2FD008 | libc/strchr | - | bsim | med |
| 0x2FD008 | 0x2FD14C | libc/strcmp | - | bsim | med |
| 0x2FD14C | 0x2FD260 | libc/strcpy | - | bsim | med |
| 0x2FD260 | 0x2FD398 | libc/strlen | - | bsim | med |
| 0x2FD398 | 0x2FD478 | libc/strncat (guess) | - | 0xE0 in newlib alphabetical order strlen, strncat, strncmp, strncpy | low |
| 0x2FD478 | 0x2FD630 | libc/strncmp | - | bsim | med |
| 0x2FD630 | 0x2FD7F0 | libc/strncpy | - | bsim; Tricky currently calls it `libc__newlib_memset_` - wrong, SSX3 bsim says strncpy | med |
| 0x2FD7F0 | 0x2FD860 | libc/strstr | - | bsim | med |
| 0x2FD860 | 0x2FE7B8 | libc/strtod (_strtod_r 0xF00, + strtod 2FE760) | - | bsim | med |
| 0x2FE7B8 | 0x2FEA28 | libc/strtol (_strtol_r 0x238, strtol 2FE9F0 callee) | - | SSX3 names | med |
| 0x2FEA28 | 0x2FF770 | libc/strtoul + mprec? (2FEA28, 2FEA70, 2FEB28, 2FEBA0 0xBD0) | - | unmatched, 0xD48 | low |
| 0x2FF770 | 0x2FF8E8 | libc/vsprintf (2FF770 + 2FF7B8 + 2FF870 libc__vsprintf) | - | Tricky name for 2FF870 | low |
| 0x2FF8E8 | 0x300E00 | libc/vfprintf (libc__vprintf_ 0x1518 = _vfprintf_r) | - | Tricky name | med |
| 0x300E00 | 0x301090 | _Unknown/libc_00300E00 (2 fns) | - | between vfprintf and vfscanf | low |
| 0x301090 | 0x301CA0 | libc/vfscanf (__svfscanf 0xB08, __sccl 301B98) | - | bsim | med |
| 0x301CA0 | 0x301EC0 | libc/vsprintf-family + helpers (301CA0 vsprintf callee, 301CF8, 301D58, 301E68) | - | low | low |
| 0x301EC0 | 0x3032A8 | libc/dtoa + mprec fns (301EC0 FUN, 3020D8 _dtoa_r 0x11D0 string) | - | _dtoa_r string-matched | med |
| 0x3032A8 | 0x303F08 | libc/mprec/ctype helpers (3032A8..303DE8) | - | bsim only | low |
| 0x303F08 | 0x3048C0 | libc/stdio helpers (fclose/fflush? 303F08, 304228, 304398, 304770...) | - | bsim only | low |
| 0x3048C0 | 0x304A10 | libc/makebuf (__smakebuf 0x150) | - | bsim | med |
| 0x304A10 | 0x304B30 | libc/memchr (304A4C) | - | bsim | low |
| 0x304B30 | 0x305BD0 | libc/stdio (fputs/fwrite/ ... 0x10A0) | - | unnamed | low |
| 0x305BD0 | 0x305D48 | libc/refill (__srefill 0x178) | - | bsim | med |
| 0x305D48 | 0x3063C0 | _Unknown/libc_00305D48 (stdio/reent tail, 0x678) | - | bsim | low |
| 0x3063C0 | 0x306C60 | sce/libkernl/klib | sce/libkernl/klib | stub table: 3063C0 is exactly 18 stubs before RemoveIntcHandler (3064E0), same as SSX3 (423980..423AA0); ends after Deci2Call + 4 stubs | high |
| 0x306C60 | 0x306F88 | sce/libkernl/glue | sce/libkernl/glue | write/read/sbrk/fstat/kill exact; 0x328 vs 0x3D0 | high |
| 0x306F88 | 0x307208 | sce/libkernl/cache | sce/libkernl/cache | _sceSDC first fn exact, 0x280 both | high |
| 0x307208 | 0x307428 | sce/libkernl/intr | sce/libkernl/intr | DisableIntc/DisableDmac/EnableDmac, 0x220 vs 0x230 | high |
| 0x307428 | 0x307568 | sce/libkernl/alarm | sce/libkernl/alarm | RFU116_SetSyscall/RFU091/InitAlarm exact, 0x140 both | high |
| 0x307568 | 0x3078C8 | sce/libkernl/thread | sce/libkernl/thread | topThread, InitThread, iWakeupThread ... exact, 0x360 both | high |
| 0x3078C8 | 0x307AA8 | sce/libkernl/deci2 | sce/libkernl/deci2 | sceDeci2Open exact, 0x1E0 both | high |
| 0x307AA8 | 0x307FC8 | sce/libkernl/tty | sce/libkernl/tty | QueueInit, sceTtyHandler/Write/Read/Init exact, 0x520 both | high |
| 0x307FC8 | 0x308940 | sce/libkernl/kprintf | sce/libkernl/kprintf | kputchar..scePrintf exact, 0x978 vs 0x970 | high |
| 0x308940 | 0x309088 | sce/libkernl/sifcmd | sce/libkernl/sifcmd | sceSifInitCmd..sceSifWriteBackDCache exact, 0x748 both | high |
| 0x309088 | 0x309FE8 | _Unknown/sce_libkernl_sifrpc (SSX3 asm 0x327408 first part) | - | sceSifCallRpc 3098C8 etc. exact; ends after sceSifRpcLoop (309FA8, 0x40) | high |
| 0x309FE8 | 0x30D558 | _Unknown/sce_libkernl_filestub (SDK filestub.o: sceFs*, sceOpen..sceReadlink) | rest of SSX3 asm 0x327408 | _sceFsIobSemaMK/new_iob/get_iob/sceFsInit/sceOpen/... all exact vs SSX3 names; 0x3570 | high |
| 0x30D558 | 0x30D7B8 | sce/libkernl/iopheap | sce/libkernl/iopheap | first fn exact, 0x260 vs 0x550 (SSX3 has more fns) | high |
| 0x30D7B8 | 0x30E150 | sce/libkernl/eeloadfile | sce/libkernl/eeloadfile | _lf_bind first fn exact | high |
| 0x30E150 | 0x30E400 | sce/libkernl/iopreset | sce/libkernl/iopreset | sceSifResetIop/IsAliveIop/SyncIop/RebootIop, 0x2B0 both | high |
| 0x30E400 | 0x30E460 | sce/libkernl/diei | sce/libkernl/diei | DIntr/EIntr exact, 0x60 both | high |
| 0x30E460 | 0x30E4D8 | sce/libkernl/initsys | sce/libkernl/initsys | objdump: 30E460 = syscall 0x74 wrapper (SetSyscall), 30E470 clears syscalls 128..255, 30E4B0 calls it then InitAlarm (307490) and InitThread (307640) = SDK initsys; 0x78 vs SSX3 0x268 (the SSX3 libosd/exit/tlb* parts are absent here) | med |
| 0x30E4D8 | 0x30EBC8 | libgcc/_divdi3 | - | __divdi3 exact, 0x6F0 | high |
| 0x30EBC8 | 0x30EC28 | libgcc/_fixdfdi | libgcc/_fixdfdi | exact, 0x60 | high |
| 0x30EC28 | 0x30ED18 | libgcc/_fixunsdfdi | libgcc/_fixunsdfdi | exact, 0xF0 | high |
| 0x30ED18 | 0x30EDB0 | libgcc/_fixsfdi (guess) | - | exact vs SSX3 FUN_00411438 (0x98, between __fixunssfdi and __muldi3) | low |
| 0x30EDB0 | 0x30F418 | libgcc/_moddi3 | libgcc/_moddi3 | exact, 0x668 | high |
| 0x30F418 | 0x30F960 | libgcc/_umoddi3 | libgcc/_umoddi3 | exact, 0x548; ends exactly at the vutext start (0x30F960) | high |

## 2. Names to carry over (address, name, evidence)

EA SND names: the rule is an EA-game symbol AND the same job. The SND names below are SSX 3's, which took them from the NASCAR/FIFA/MOH tables (ea_symbol_sources.md). exact/string tiers = identical modulo relocations or equal string; bsim is only a candidate.

### Verified by me against the code (beyond the tier labels)
- 2F44E0 `__default_terminate` (candidate; calls abort 2FA1B8; SSX 3 has this fn unnamed at 4103A0)
- 2F44F0 `__terminate`: calls through the pointer at D_0035D3AC (`__terminate_func`). Tricky currently calls it `cxxabi____purecall_handler`; byte-match with SSX 3's `__terminate` (4103B0). `cxxabi____pure_virtual` (2F54E0, `j 2F44F0`) stays valid (`__pure_virtual` -> `__terminate`).
- 2F6C88 `__throw_bad_cast`, 2F6D08 `__throw_bad_typeid`, 2F6D88 `uncaught_exception` (SSX 3 names at 412CD8/412D58/412DD8, same offsets inside the 0x2EC "function" 2F6AD0; objdump shows three separate prologues; uncaught_exception tests the eh-info count == 0).
- 2F8B18 `set_new_handler__FPFv_v`, 2F8B28 `__nw__FUiPv`, 2F8B30 `__vn__FUiPv` (placement new / new[], return arg 2), 2F8B38 `bad_alloc::what` (returns "bad_alloc"), 2F8BC8 `__nw__FUi` (operator new: malloc loop, calls the handler, throws bad_alloc), 2F8CF0 `__vn__FUi` (operator new[], calls 2F8BC8).
- 2F8680 `__register_frame_info`, 2F86A8 `__register_frame`, 2F86D8 `__register_frame_info_table`, 2F8700 `__register_frame_table`, 2F8730 `__deregister_frame_info` (SSX 3 name, exact), 2F87A8 `__deregister_frame` (calls 2F8730 then `free`; SSX 3 mislabels it `ctime`). The first four are by position/size and the malloc calls (candidates).
- 2E55B0 sceGsResetPath, 2E56E0 sceGsResetGraph, 2E57F0 sceGsGetGParam (code checked: DMA/VU resets, GsPutIMR + CSR + DisableIntc(2), returns &gparam; SSX 3 has the first two as bsim only).
- 2E9C48 sceCdGetDiskType (position/size), 2E8380 sceCdCallback (position, +0x68 after the 400838 fn), 2E9E70 sceMpegInit (position: next fn is sceMpegCreate), 2EA150 sceMpegDelete (8-byte stub, SSX 3 4029C8).
- 2FB578 `printf` (Tricky has `bruh`; libpad's debug prints call it; SSX 3 bsim agrees), 2FD630 `strncpy` (Tricky has `libc__newlib_memset_`, which looks wrong; SSX 3 bsim says strncpy).
- libpad (2E6F48-2E82F0): `scePadPortOpen`, `scePadPortClose`, `scePadGetDmaStr`, `scePadRead` already named. I did not rename the rest.

### Tier exact / string / callee against SSX 3's current names (carry over; SDK/GCC/newlib names are SSX 3's, matched there against SDK objects)
- 2D0968 SNDSYS_add100hzclient (callee)
- 2D0AC0 SNDMEMI_constrain__FPUiPi (exact)
- 2D0AF0 SNDMEMI_init__FPvi (exact)
- 2D0B60 SNDMEMI_percentused (exact)
- 2D0DD0 SNDMEMI_free__FPv (exact)
- 2D13D8 SNDBANKI_valid (exact)
- 2D1428 SNDbankheadersize (exact)
- 2D1928 SNDSTRMI_getstreamptr__Fi (exact)
- 2D2EB8 SNDSTRM_setazimuth (callee)
- 2D31B8 SNDpitchmult (callee)
- 2D3718 SNDCTRL_filteradd (callee)
- 2D37E8 SNDI_midigetseqindex__Fi (exact)
- 2D4AB0 SNDVOICEI_isreserved__Fii (exact)
- 2D4F58 SNDVOICEI_free__Fi (exact)
- 2D50F0 SNDVOICEI_get__Fi (exact)
- 2D5350 iSNDpatchkey__FiPi (exact)
- 2D5960 SNDBANKI_findfreekey__Fv (exact)
- 2D6910 SNDI_pantoazimuth__Fi (exact)
- 2D6928 iSNDrandom__Fv (callee)
- 2D6AD0 SNDSYS_linkdtsencoder (exact)
- 2D6B08 DTSENC_dmatospr (callee)
- 2D6B88 DTSENC_dmafromspr (callee)
- 2D6C08 DTSENC_putbits (exact)
- 2D7AF0 DTSENC_packscales40 (exact)
- 2D9510 DTSENC_copyblock (exact)
- 2D9570 DTSENC_s16tofloat (exact)
- 2D95F0 DTSENC_window4 (exact)
- 2D96D0 DTSENC_window6 (exact)
- 2D97E0 DTSENC_window8 (exact)
- 2D9930 DTSENC_transform1 (exact)
- 2D9A00 DTSENC_transform2 (exact)
- 2D9A90 DTSENC_transform3 (exact)
- 2D9BF0 DTSENC_transform4 (exact)
- 2D9CC0 DTSENC_transform5 (exact)
- 2D9D80 DTSENC_transform6 (exact)
- 2D9E90 DTSENC_transform7 (exact)
- 2D9FB0 DTSENC_transform8 (exact)
- 2DA0D0 DTSENC_transform9 (exact)
- 2DA2D0 DTSENC_transform10 (exact)
- 2DA510 DTSENC_bandpeaks (exact)
- 2DA694 DTSENC_quantize10bit (exact)
- 2DA710 DTSENC_quantize8bit (exact)
- 2DA770 DTSENC_quantize5bit (exact)
- 2DA7E0 DTSENC_decimatelfe (exact)
- 2DA980 SNDDRV_vu0save (exact)
- 2DACE0 SNDPLATFORM_getvoicerange__FiPiT1 (exact)
- 2DAD58 SNDPLATFORM_outputcaps__Fv (callee)
- 2DBC10 SNDPLATFORM_init__Fv (string)
- 2DCC88 SNDPLATFORM_timemult__Fii (callee)
- 2DCD40 SNDDRV_setcliplevel (callee)
- 2DCED0 SNDPLATFORM_highpass (callee)
- 2DD990 SNDPLATFORM_asyncresolvetimbre (exact)
- 2DE4C8 SNDDRV_dmatospr (callee)
- 2DE548 SNDDRV_dmafromspr (callee)
- 2DE5C8 SNDDRV_clipsegment (exact)
- 2DE920 SNDPLATFORM_memlimits__Fii (exact)
- 2DEDC0 iSNDserveraddclient__FPFv_v (exact)
- 2DEDE8 iSNDserverremoveclient__FPFv_v (exact)
- 2DEF00 SNDI_validrendermode__FPiP15SNDIPATCHHEADER (exact)
- 2DF100 iSNDdivu64 (exact)
- 2DF158 SNDBANKI_alloc__Fv (exact)
- 2DF198 SNDBANKI_getppatch__FP8BANKVER5i (exact)
- 2DF1D8 SNDPKTPLAYI_gethighchannel__Fii (exact)
- 2DF238 SNDPKTPLAYI_overhead__Fi (exact)
- 2E0610 MIX_reset (exact)
- 2E0630 MIX_setresamplequality (exact)
- 2E0640 MIX_playinit (callee)
- 2E11E8 MIX_sethighpass (callee)
- 2E14E0 SFILTER_remove (callee)
- 2E1530 MIXI_initunpack16 (exact)
- 2E1578 MIXI_initunpackxa (exact)
- 2E2B98 getbits__3SndPQ23Snd15UTALKSTATE_CODAi (exact)
- 2E2C00 discardbits__3SndPQ23Snd15UTALKSTATE_CODAi (exact)
- 2E2E98 interpolate__3SndPf (exact)
- 2E3620 lpcsynthesis__3SndiPCfPfT3 (exact)
- 2E3A48 SFILTER_ft16init__FP9FT16STATE (exact)
- 2E4480 SFILTER_clipsetlevel (exact)
- 2E4500 SFILTER_clipinit (exact)
- 2E4BD8 SNDI_cheapsqrt__Fi (exact)
- 2E5218 SNDDRV_getmastervoice__Fi (exact)
- 2E5250 SNDDRV_getsamplechan__Fi (exact)
- 2E5800 memclr (exact)
- 2E5838 sceDmaGetChan (exact)
- 2E5860 sceDmaReset (exact)
- 2E5950 sceDmaPutEnv (exact)
- 2E6C18 sceDevVif0Reset (exact)
- 2E6C40 sceDevVif0Pause (exact)
- 2E6CA8 sceDevVif0Continue (exact)
- 2E6D18 sceDevVif0Sync (exact)
- 2E6D68 sceDevVif0GetCnd (exact)
- 2E83D8 _sceCd_cd_callback (exact)
- 2E8478 _Cdvd_cbLoop (string)
- 2E8748 cdvd_exit (callee)
- 2E8A00 sceCdLayerSearchFile (string)
- 2E8D00 _sceCd_ncmd_prechk (string)
- 2E8E70 sceCdNcmdDiskReady (callee)
- 2E8F08 sceCdSync (exact)
- 2E8FA8 sceCdSyncS (exact)
- 2E9018 _sceCd_scmd_prechk (string)
- 2E9188 sceCdInit (exact)
- 2E9468 sceCdDiskReady_old (exact)
- 2E9728 sceCdRead (exact)
- 2E9908 sceCdGetToc (exact)
- 2E9CE0 sceCdGetError (exact)
- 2E9D78 sceCdReadClock (exact)
- 2E9F10 sceMpegCreate (string)
- 2EA190 sceMpegGetPicture (exact)
- 2EA1D8 sceMpegGetPictureRAW8 (exact)
- 2EA220 sceMpegGetPictureRAW8xy (exact)
- 2EA3E8 _dispatchMpegCbNodata (callee)
- 2EA4B8 _sceMpegAlalcInit (exact)
- 2EA4F0 _sceMpegAlalcAlloc (string)
- 2EAA50 _lastFrame (string)
- 2EABF0 _ErrMessage (string)
- 2EAD60 _RefImageInit (exact)
- 2EB3C8 _sequenceExtension (string)
- 2EB630 _motionComp0 (string)
- 2EB968 _getAllRefs (string)
- 2EC438 _doMC (string)
- 2ED398 _ipuSetMPEG1 (exact)
- 2ED988 _sliceA0 (string)
- 2EDAB0 _slice0 (string)
- 2EDCB0 _skipMB0 (string)
- 2EDD80 _decMB0 (string)
- 2EE2A8 _decode_motion_vector (exact)
- 2EF6E8 _decPicture (string)
- 2EFC60 _isOutSizeOK (string)
- 2F05C8 _doCSC2 (string)
- 2F0AB8 setD3_CHCR (callee)
- 2F0C70 sceIpuRestartDMA (exact)
- 2F0DC0 sceIpuSync (exact)
- 2F0E28 setD4_CHCR (callee)
- 2F0E90 sceIpuInit (exact)
- 2F2880 tanf (exact)
- 2F2908 fmodf (exact)
- 2F2A48 logf (exact)
- 2F2B90 __ieee754_fmodf (exact)
- 2F2DE0 __ieee754_logf (exact)
- 2F40D0 matherr (exact)
- 2F4200 isnanf (exact)
- 2F44C0 __main (exact)  [Tricky now: libgcc____main]
- 2F44F0 __terminate (exact)  [Tricky now: cxxabi____purecall_handler]
- 2F5480 __muldi3 (exact)
- 2F54E8 __udivdi3 (exact)
- 2F5AB8 __pack_d (exact)
- 2F5BE8 __unpack_d (exact)
- 2F5C88 _fpadd_parts (exact)
- 2F5EC8 dpadd (exact)
- 2F5F20 dpsub (exact)
- 2F5F88 dpmul (exact)
- 2F6230 dpdiv (exact)
- 2F6398 __fpcmp_parts_d (exact)
- 2F64B0 dpcmp (exact)
- 2F6500 litodp (exact)
- 2F65B8 dptoli (exact)
- 2F6650 dptoul (exact)
- 2F66F0 __negdf2 (exact)
- 2F6728 __make_dp (exact)
- 2F6758 dptofp (exact)
- 2F6F08 __pack_f (exact)
- 2F7018 __unpack_f (exact)
- 2F79A8 fptoui (exact)
- 2F7A40 __negsf2 (exact)
- 2F7A78 __make_fp (exact)
- 2F7AA8 fptodp (exact)
- 2F8730 __deregister_frame_info (exact)
- 2F87A8 ctime (exact)
- 2F8E00 __rtti_si (exact)  [Tricky now: cxxabi____rtti_si]
- 2F8E20 __rtti_user (exact)  [Tricky now: cxxabi____rtti_user]
- 2FA230 atoi (exact)
- 2FA4F0 std (exact)
- 2FB220 memcmp (exact)
- 2FB2B4 memcpy (exact)
- 2FB364 memmove (exact)
- 2FB468 memset (exact)  [Tricky now: libc__unoptimized_memset]
- 2FCA28 sprintf (callee)
- 2FCAA0 sscanf (callee)
- 2FE9F0 strtol (callee)
- 301CA0 vsprintf (callee)
- 3020D8 _dtoa_r (string)
- 3064E0 RemoveIntcHandler (callee)
- 3064F0 AddDmacHandler (callee)
- 306510 RemoveDmacHandler (callee)
- 306530 _DisableIntc (callee)
- 306540 _EnableDmac (callee)
- 306550 _DisableDmac (callee)
- 306560 SetAlarm (callee)
- 3065E0 CreateThread (callee)
- 306600 StartThread (callee)
- 306670 ChangeThreadPriority (callee)
- 306690 RotateThreadReadyQueue (callee)
- 3066D0 GetThreadId (callee)
- 3066E0 ReferThreadStatus (callee)
- 306700 SleepThread (callee)
- 306710 WakeupThread (callee)
- 306720 _iWakeupThread (callee)
- 306750 SuspendThread (callee)
- 306760 _iSuspendThread (callee)
- 3067C0 EndOfHeap (callee)
- 3067E0 CreateSema (callee)
- 3067F0 DeleteSema (callee)
- 306800 SignalSema (callee)
- 306810 iSignalSema (callee)
- 306820 WaitSema (callee)
- 306830 PollSema (callee)
- 306A60 FlushCache (callee)
- 306A90 iFlushCache (callee)
- 306B80 sceSifDmaStat (callee)
- 306B90 isceSifDmaStat (callee)
- 306BA0 sceSifSetDma (callee)
- 306BB0 isceSifSetDma (callee)
- 306BC0 sceSifSetDChain (callee)
- 306BD0 isceSifSetDChain (callee)
- 306BE0 sceSifSetReg (callee)  [Tricky now: ps2sdk__sceSifSetReg]
- 306BF0 sceSifGetReg (callee)  [Tricky now: ps2sdk__sceSifGetReg]
- 306C10 Deci2Call (callee)
- 306D00 write (exact)
- 306D80 read (exact)
- 306E38 sbrk (exact)
- 306EF0 fstat (exact)
- 306F10 kill (exact)
- 306F88 _sceSDC (exact)
- 307030 SyncDCache (callee)
- 3070C8 _sceIDC (exact)
- 307208 DisableIntc (callee)
- 3072D8 DisableDmac (callee)
- 307340 EnableDmac (callee)
- 307490 InitAlarm (exact)
- 307568 topThread (exact)
- 307640 InitThread (exact)
- 307718 iWakeupThread (exact)
- 3077B0 iRotateThreadReadyQueue (exact)
- 307830 iSuspendThread (exact)
- 3078C8 sceDeci2Open (exact)  [Tricky now: ps2sdk__sceDeci2Open]
- 307938 sceDeci2ReqSend (callee)
- 307968 sceDeci2Poll (callee)
- 307990 sceDeci2ExRecv (callee)
- 3079C8 sceDeci2ExSend (callee)
- 307A80 kputs (callee)
- 307AA8 QueueInit (exact)
- 307AD0 QueuePeekWriteDone (callee)
- 307B10 QueuePeekReadDone (callee)
- 307B50 sceTtyHandler (exact)
- 307CE8 sceTtyWrite (exact)
- 307E38 sceTtyRead (exact)
- 307F08 sceTtyInit (exact)
- 307FC8 kputchar (exact)
- 308000 deci2Putchar (exact)
- 3080B0 serialPutchar (exact)
- 3080E8 ftoi (exact)
- 308178 printfloat (exact)
- 3082E0 _printf (callee)
- 3088A8 kprintf (exact)
- 3088E0 scePrintf (exact)
- 308970 sceSifGetSreg (callee)
- 3089B8 sceSifInitCmd (exact)
- 308C38 sceSifExitCmd (exact)
- 308CA0 sceSifAddCmdHandler (exact)
- 308CD0 sceSifRemoveCmdHandler (exact)
- 308CF8 _sceSifSendCmd (exact)
- 308E30 sceSifSendCmd (exact)
- 308E70 isceSifSendCmd (exact)
- 308EB0 _sceSifCmdIntrHdlr (exact)
- 308FD8 sceSifWriteBackDCache (exact)
- 3098C8 sceSifCallRpc (exact)
- 309AB8 sceSifCheckStatRpc (exact)
- 309AF8 sceSifSetRpcQueue (exact)
- 309C60 sceSifRemoveRpc (exact)
- 309CF8 sceSifRemoveRpcQueue (exact)
- 309D88 sceSifGetNextRequest (exact)
- 309DE0 sceSifExecRequest (exact)
- 309FA8 sceSifRpcLoop (exact)
- 309FE8 _sceFsIobSemaMK (exact)
- 30A048 new_iob (exact)
- 30A0D0 get_iob (exact)
- 30A588 sceFsInit (callee)
- 30A728 _fs_version (callee)
- 30A7B8 sceFsReset (exact)
- 30A7F0 sceOpen (exact)
- 30AA78 sceClose (exact)
- 30ABF8 sceLseek (exact)
- 30B0A0 sceWrite (exact)
- 30B888 _sceCallCode (exact)
- 30BA50 sceMkdir (exact)
- 30BC20 sceFormat (exact)
- 30BE90 sceAddDrv (exact)
- 30C070 sceDclose (exact)
- 30C1D8 sceDread (exact)
- 30C330 sceGetstat (exact)
- 30C4D0 sceChstat (exact)
- 30C710 sceRename (exact)
- 30C920 sceSync (exact)
- 30CAB8 sceMount (exact)
- 30CD48 sceLseek64 (exact)
- 30D1B0 sceSymlink (exact)
- 30D390 sceReadlink (exact)
- 30D558 sceSifInitIopHeap (exact)
- 30D5E0 sceSifAllocIopHeap (exact)
- 30D650 sceSifFreeSysMemory (exact)
- 30D6C8 sceSifLoadIopHeap (exact)
- 30D7B8 _lf_bind (exact)
- 30D8B8 _lf_version (callee)
- 30D948 sceSifLoadFileReset (exact)
- 30DBC8 _sceSifLoadModule (exact)
- 30DDF0 sceSifLoadModule (exact)  [Tricky now: ps2sdk__sceSifLoadModule]
- 30DE30 _sceSifLoadElfPart (exact)
- 30DF80 sceSifGetIopAddr (exact)
- 30E070 sceSifSetIopAddr (exact)
- 30E280 sceSifIsAliveIop (exact)
- 30E2F0 sceSifRebootIop (exact)  [Tricky now: ps2sdk__sceSifRebootIop]
- 30E400 DIntr (exact)
- 30E448 EIntr (exact)
- 30E4D8 __divdi3 (exact)
- 30EBC8 __fixdfdi (exact)
- 30EC28 __fixunsdfdi (exact)
- 30EDB0 __moddi3 (exact)
- 30F418 __umoddi3 (exact)

### Candidates only (BSim / mnem / fuzzy tier; check the code before using)
- 2D0080 SNDSYS_setopts (bsim)
- 2D0260 SNDSYSI_init__FPvii (bsim)
- 2D0430 SNDSYS_restore (bsim)
- 2D0698 SNDSYSI_100hzserver__Fv (bsim)
- 2D09A0 SNDSYS_remove100hzclient (bsim)
- 2D0B98 SNDMEMI_allocz__Fi (bsim)
- 2D0E98 SNDBANKI_userdatacallback__FP15SNDIPATCHHEADERi (bsim)
- 2D0F98 SNDbankadd (bsim)
- 2D1200 SNDbankremove (bsim)
- 2D1448 SNDbankheadercopy (bsim)
- 2D14D0 SNDbankinuse (bsim)
- 2D1570 SNDBANK_patchinfo (bsim)
- 2D1680 SNDBANKI_asyncresolvepatch__FiP11TAGGEDPATCHPcPi (bsim)
- 2D1718 SNDBANK_play (bsim)
- 2D17B0 SNDSTRMI_startstream (bsim)
- 2D1840 SNDSTRMI_calcdatarate (bsim)
- 2D18C8 SNDSTRMI_destroyall (bsim)
- 2D1A80 SNDSTRMI_releasecallback (bsim)
- 2D1AB8 SNDSTRMI_framescallback (bsim)
- 2D1B70 SNDSTRMI_parseheader (bsim)
- 2D20C8 SNDSTRMI_parsechunk (bsim)
- 2D2270 SNDSTRMI_service (bsim)
- 2D24A8 SNDSTRMI_numcreated (bsim)
- 2D28A8 SNDSTRM_destroy (bsim)
- 2D2968 SNDSTRM_purge (bsim)
- 2D2A88 SNDSTRM_overheadtap (bsim)
- 2D2AC0 SNDSTRM_overhead (bsim)
- 2D2B08 SNDSTRM_status (bsim)
- 2D2C10 SNDSTRM_requeststatus (bsim)
- 2D2D50 SNDSTRM_modifyhold (bsim)
- 2D2E50 SNDSTRM_autovol (bsim)
- 2D2F90 SNDmastervol (bsim)
- 2D3048 SNDautovol (bsim)
- 2D3108 SNDvol (bsim)
- 2D3260 SNDstop (bsim)
- 2D32B8 SNDstopall (bsim)
- 2D3338 SNDover (bsim)
- 2D3358 SNDtimeremaining (bsim)
- 2D3480 SND3dpos (fuzzy)
- 2D35F8 SNDI_fxbuslevel (bsim)
- 2D3838 SNDI_midiupdatefade__Fi (bsim)
- 2D3938 SNDI_midiseqover__Fi (bsim)
- 2D39C8 SNDI_midiparsenoteon__FiP11SNDMIDICHANii (bsim)
- 2D3B90 SNDI_midiparsenoteoff__Fiii (bsim)
- 2D3C30 SNDI_midiparsecontrol__FiP11SNDMIDICHANii (bsim)
- 2D3E18 SNDI_midiparsepitchbend__FiP11SNDMIDICHANii (bsim)
- 2D3F00 SNDI_midiprocesstick__Fi (bsim)
- 2D4108 SNDI_midiserver__Fv (bsim)
- 2D4228 SNDmidiinit (bsim)
- 2D42C8 SNDmidirestore (bsim)
- 2D4308 SNDmidistopall (bsim)
- 2D4368 SNDseqstop (bsim)
- 2D4440 SNDMIDI_play (mnem)
- 2D45A8 SNDMIDI_pitchmult (bsim)
- 2D4660 SNDMIDI_azimuth (bsim)
- 2D4740 SNDseqpause (bsim)
- 2D4808 SNDseqresume (bsim)
- 2D4888 SNDseqvol (bsim)
- 2D4978 SNDseqautovol (bsim)
- 2D4A08 SNDseqstatus (bsim)
- 2D4A60 SNDplaysetdef (bsim)
- 2D4AE8 SNDVOICEI_alloc__FiiPiii (bsim)
- 2D5148 iSNDcalcvol__Fi (bsim)
- 2D51F8 iSNDdetunetolinear__Fi (bsim)
- 2D5288 iSNDcalcpitch__Fi (bsim)
- 2D5410 SNDI_parsetimbre__FPPvP15SNDIPATCHHEADER (bsim)
- 2D59D8 SNDBANKI_playtimbre__FiiPvP11SNDPLAYOPTSP15SNDIPATCHHEADERiii (bsim)
- 2D5E18 SNDBANKI_playpatch__FPvP11TAGGEDPATCHiiP11SNDPLAYOPTS (bsim)
- 2D60B0 SNDI_patchtohdr__FPvP11TAGGEDPATCHP15SNDSAMPLEFORMATP13SNDSAMPLEATTRP13SNDSAMPLEDESCPUc (bsim)
- 2D6A18 SNDpitchbend__Fii (bsim)
- 2D6CC0 DTSENC_writeheader (bsim)
- 2D7198 DTSENC_encodelfe (bsim)
- 2D7350 DTSENC_filterblock (bsim)
- 2D76D0 DTSENC_quantize40 (bsim)
- 2D7F38 DTSENC_quantize51 (bsim)
- 2D8828 DTSENC_packscales51 (bsim)
- 2D9220 DTSENC_encodeframe (bsim)
- 2DA8D8 SNDDRV_vu0setmacflags (bsim)
- 2DAA20 SNDDRV_vu0restore (bsim)
- 2DAAE0 SNDDRV_sprsave (bsim)
- 2DAB88 SNDDRV_sprrestore (bsim)
- 2DACB0 SNDDRV_freegroupvoice (bsim)
- 2DAEE8 SNDPLATFORM_outputset__Fv (bsim)
- 2DB3B8 SNDDRV_freeendedvoices (bsim)
- 2DB690 SNDDRV_sifcmdhandler (bsim)
- 2DB6F0 SNDDRV_strcat (bsim)
- 2DB738 SNDDRV_initpacketbuffer (bsim)
- 2DC340 SNDPLATFORM_stop__Fi (bsim)
- 2DC4E8 SNDPLATFORM_setpitch__Fi (bsim)
- 2DC6F0 SNDPLATFORM_setfxlevel__Fii (bsim)
- 2DCDF0 SNDPLATFORM_lowpass__Fii (bsim)
- 2DCF80 SNDI_mutexalloc__Fv (bsim)
- 2DD060 SNDI_mutexunlock__Fv (bsim)
- 2DD188 SNDDRV_reverbmode (bsim)
- 2DD408 SNDDRV_mirrorgains (bsim)
- 2DD9C8 SNDPLATFORM_playtimbre__FP15SNDIPATCHHEADERPviiiii (bsim)
- 2DDE08 SNDPLATFORM_getcurframe__Fi (bsim)
- 2DDEB8 SNDDRV_startnexttransfer (bsim)
- 2DE088 SNDDRV_kicktransfers (bsim)
- 2DE108 SNDDRV_queuetransfer (bsim)
- 2DE258 SNDDRV_queuedownload (bsim)
- 2DE368 SNDDRV_waittransfer (bsim)
- 2DE3B8 SNDDRV_transferdone (bsim)
- 2DE418 SNDDRV_sendblock (bsim)
- 2DE640 SNDPLATFORM_memalloc (bsim)
- 2DE848 SNDPLATFORM_memfree (bsim)
- 2DE998 SNDDRV_memlargest (bsim)
- 2DEB38 SNDPLATFORM_filteradd (bsim)
- 2DEE88 SNDSYS_service (bsim)
- 2DEFE8 iSNDmulu64 (bsim)
- 2DF278 SNDPKTPLAY_create (bsim)
- 2DF3B0 SNDPKTPLAY_start (bsim)
- 2DF6F8 SNDPKTPLAY_submit (bsim)
- 2DF878 SNDPKTPLAY_framesoutstanding (mnem)
- 2DF8C8 SNDPKTPLAY_stop (bsim)
- 2DF978 SNDPKTPLAY_destroy (bsim)
- 2DFCF0 SNDfxlevel (bsim)
- 2DFDA0 SNDrelease (bsim)
- 2DFE78 SND_attrsetdef (bsim)
- 2DFF90 randrange__Fi (bsim)
- 2DFFE8 SNDI_gettag__FP10SNDTAGINFO (bsim)
- 2E0348 MIX_create (bsim)
- 2E08A8 MIXI_stop__Fi (bsim)
- 2E1030 MIX_getframe (bsim)
- 2E1078 MIX_setpitch (bsim)
- 2E1138 MIX_setclip (bsim)
- 2E1360 MIX_filteradd (bsim)
- 2E19E8 SFILTER_unpackf__FPviT0T0i (bsim)
- 2E1AF0 SFILTER_unpacklf__FPviT0T0i (bsim)
- 2E1BE8 SFILTER_unpackpf__FPviT0T0i (bsim)
- 2E1D08 SFILTER_unpackpfinit__FPvP16UNPACKINITPARAMS (bsim)
- 2E2C50 readsamples__3SndPQ23Snd15UTALKSTATE_CODAiPfi (bsim)
- 2E2F10 reftolpc__3SndPfT1 (bsim)
- 2E3010 filter__3SndPQ23Snd15UTALKSTATE_CODAii (bsim)
- 2E3070 initmut__Q23Snd10CMTBLKDecfPUcPQ23Snd15UTALKSTATE_CODAi (bsim)
- 2E31E8 decodemut__3SndPQ23Snd15UTALKSTATE_CODA (bsim)
- 2E3E40 SNDI_sin__Ff (bsim)
- 2E3F10 SNDI_cos__Ff (bsim)
- 2E4300 SFILTER_clip__FPviT0T0i (bsim)
- 2E4C08 SNDI_findprime__Fii (bsim)
- 2E4EC0 REAL_restore (bsim)
- 2E52E8 SNDPLATFORM_packetplay__FiiiiiiP15SNDSAMPLEFORMATP13SNDSAMPLEATTR (bsim)
- 2E5490 SNDPKTPLAYI_voicetopackethandle__Fi (bsim)
- 2E5528 SNDI_getb__FPvi (bsim)
- 2E55B0 sceGsResetPath (bsim)
- 2E56E0 sceGsResetGraph (bsim)
- 2E8538 sceCdInitEeCB (bsim)
- 2E86B0 cmd_sem_init (bsim)
- 2E8838 _sceCd_Poff_Intr (bsim)
- 2E9E70 sceMpegInit (bsim)
- 2EA158 sceMpegAddBs (bsim)
- 2EA2C8 sceMpegReset (bsim)
- 2EAB28 _clearEach (bsim)
- 2EAC88 _sendDataToIPU (bsim)
- 2EB220 _initRefImages (bsim)
- 2EB530 sequence_display_extension__Fv (bsim)
- 2EC018 _getRef0 (bsim)
- 2EE330 _motionVectors (bsim)
- 2EE4B0 _motionVector (fuzzy)
- 2EE5F0 _sendIpuCommand (bsim)
- 2EEEE8 picture_header__Fv (bsim)
- 2EF298 next_start_code (bsim)
- 2EF2D0 Update_Temporal_Reference_Tacking_Data__Fv (bsim)
- 2EF3B0 group_of_pictures_header__Fv (bsim)
- 2EF638 copyright_extension__Fv (bsim)
- 2EFD00 _cpr8 (bsim)
- 2F0398 _doCSC (bsim)
- 2FA258 bsearch (bsim)
- 2FA6B8 __sinit (bsim)
- 2FA780 _fwalk (bsim)
- 2FB578 printf (bsim)  [Tricky now: bruh]
- 2FB5C8 qsort (bsim)
- 2FCD4C strcat (bsim)  [Tricky now: libc__strcat]
- 2FCE78 strchr (bsim)
- 2FD008 strcmp (bsim)  [Tricky now: libc__strcmp]
- 2FD14C strcpy (bsim)  [Tricky now: libc__strcpy_newlib_]
- 2FD260 strlen (bsim)  [Tricky now: func_002FD260__FPCc]
- 2FD478 strncmp (bsim)  [Tricky now: func_002FD478__FPCcT0i]
- 2FD630 strncpy (bsim)  [Tricky now: libc__newlib_memset_]
- 2FD7F0 strstr (bsim)
- 2FD860 _strtod_r (bsim)
- 2FE7B8 _strtol_r (bsim)
- 301090 __svfscanf (bsim)
- 301B98 __sccl (bsim)
- 3048C0 __smakebuf (bsim)
- 304A4C memchr (bsim)
- 305BD0 __srefill (bsim)
- 30AE30 sceRead (bsim)
- 30B360 sceIoctl (bsim)
- 30B6B0 sceIoctl2 (bsim)
- 30BFD0 sceDopen (bsim)
- 30CF80 sceDevctl (bsim)
- 30E150 sceSifResetIop (bsim)
- 30E2A8 sceSifSyncIop (bsim)  [Tricky now: ps2sdk__sceSifSyncIop]
- 30E4B0 SLoginShutdown (bsim)

## 3. Surprising / things the manager should act on

1. **The range is mostly EA SND, not REAL.** SND starts at 0x2CFEB0 (inside ident_A's range) and runs to 0x2E55B0, in nearly SSX 3's file order, with sizes within a few bytes of SSX 3's files (see "first fn + size" evidence). It includes `snd/ps2/dtsencoder` (0x3E08 bytes, about 28 exact function matches) and `snddrv`. SSX 3 files absent here: ssys, slinklst, smemlmt, smemlargest, spoutlat, scalcfx, sstgetrp, smixtmul, supmutpf, sfxrevc and most later effects.
2. **Name error in Tricky**: `cxxabi____purecall_handler` (2F44F0) is `__terminate`. `__pure_virtual` just jumps to it.
3. **SSX 3 error**: SSX 3's `libc/ctime` unit (yaml 0x3157F8, vram 0x4147F8) is really `__deregister_frame` (frame.c); same code at Tricky 2F87A8. Worth telling the SSX 3 manager.
4. **Hidden function starts** (not in splat's list, so they hide inside a neighbour's size): 2F6C88, 2F6D08, 2F6D88 (inside 2F6AD0, shown as 0x2EC); 2F8BC8 and 2F8CF0 (inside 2F8B98, shown as 0x1D0). Also the yaml's tu_002BAB58 ends at 2F6EB0, in the middle of the exception file; `__tf9exception` (2F6EC8) and the whole fp-bit file are in the next asm gap. Natural file ends are 2F6F08, 2F7AE8, 2F8B18, 2F8D68, 2F9AF0, 2FA1B8 (see table).
5. **unk_002FB528 is a correct unit but not what it looks like**: two 8-byte `jr ra; nop` stubs (2FB528, 2FB530) after memset, not memset's tail.
6. **SSX 3 mislabels two SDK blocks as "SIF RPC client"**: its asm 0x300390 is libpad + libcdvd main (strings 'libpad:', 'Libcdvd bind err'), and 0x30A940 is libmc ('bind error libmc'). Tricky has no libmrpc/libscf, so SSX 3's msifrpc/libscf have no counterpart here.
7. **libgraph order is reversed** in Tricky (graph002, a graph012-like helper, graph001) and its libdma lacks the three functions SSX 3 puts in front (WaitDma/WatchDma/CheckAddress). Tricky's SDK is older: libcdvd has no sceCdPowerOff/sceCdMmode/sceCdTrayReq, and sceCdDiskReady is the old version.
8. The crossgame tsv's `ref_unit` column is the pre-split chunk; I re-resolved every ref address against the current yaml. BSim-tier rows are weak: a few are plainly wrong (e.g. 2E1760 -> movieplayer, 2E3E08 -> replay frame, 2E4EC0 -> REAL_restore, 30E4B0 -> sharedlogin; ignore these).
9. Blocks I could not subdivide: 2E1D80-2E2B98 (SND xa/up* files; the empty 8-byte stubs at 2E1FA0/2E24B0 are probably object ends but sizes do not line up), 2E4510-2E4BD8 and 2E4CA0-2E5218 (older SND effects), the newlib stdio/mprec stretch 0x301CA0-0x3063C0 (SSX 3 does not split it either), libm inner objects, and the libmpeg decode block's inner objects (mpc/vlc/csc).
10. Link order is the SDK's own: libgraph, libdma, libdev, libpad, libcdvd, libmpeg, libipu, libmc; kernel side: klib, glue, cache, intr, alarm, thread, deci2, tty, kprintf, sifcmd, sifrpc, filestub, iopheap, eeloadfile, iopreset, diei, initsys. Files use these object names where SSX 3 has them (sce/libXXX/...); the rest keep `_Unknown/...`.
