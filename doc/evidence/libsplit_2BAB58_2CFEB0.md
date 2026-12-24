# Identification pass A: tu_002BAB58, vram 0x2BAB58-0x2D0000 (extended to 0x2CFEB0)

Method: disassembled both ELFs (objdump -m mips:5900), compared each Tricky function against SSX 3's (mnemonic
sequence ratio via difflib, size, callees, constants, gp/data locality, jump tables). "seq" = mnemonic-sequence ratio.
All addresses are vram (file offset = vram - 0xFF000 in both games). SSX 3 unit names are from ssx3_us.yaml.
Scripts and raw match tables are in the scratchpad: match2.py/match3.py/names.py, res2.txt, names_final.txt.

Headline: this slice is **not** the video player plus realcore. It is, in order, the tail of a video player object,
**lib/spch** (8 files), **lib/path**, **shape**, **realcore codec/std/file**, **mem/\***, then **realcore system**.
The same libraries SSX 3 links, but older versions (smaller functions, different file order), and in a different link
order from SSX 3 (SSX 3: path, spch, std, file..., Tricky: spch, path, shape, codec, std, file, mem, system).

## 1. Proposed split (address order, no holes)

Boundaries are real function starts (all in the objdump/asm function list). `end` is exclusive = next row's start.
Confidence is per boundary and per identification: high = same code as SSX 3 (seq >= 0.9 and sizes agree) at the
unit's first/last functions; medium = unit identified but a boundary could be 1-2 small functions off; low = guess.

| start | end | proposed unit | SSX 3 counterpart | evidence | conf |
|---|---|---|---|---|---|
| 2BAB58 | 2BAC78 | NOT a new unit: tail of the previous video-player object (extend tu_002B9FD8 / bx/text_002BAB08 to 2BAC78) | none (SSX 3 has cMoviePlayer, not cVideoPlayer) | 2BAB58 = cVideoPlayer deleting dtor (stores _vt$12cVideoPlayer 0x3B8DE8), 2BAB80 = __tf12cVideoPlayer, 2BABC0 = class operator delete (range check vs pool at 0x345E48, else REAL__MEM_free), 2BAC00/2BAC40 = _GLOBAL_$I / __tcf pair for a global at 0x348678 (calls func_002F86D8/func_002F8730 registry). GCC 2.95 emits static-init stubs at the END of an object, __tf15cPS2VideoPlayer is at 2BAB08 just before | medium-high |
| 2BAC78 | 2BADC0 | lib/spch/spchrslv | lib/spch/spchrslv (3D6498) | 2BAC78 registers an event DB in an 8-slot table at 0x348E08 and calls 2BC738 (= SPCH_GetEventDatInfo); 2BAD70 (0x30) = SPCH_AddEventDB size; 2BADA0 (0x1C) = SPCH_ResolveData (SSX 3 0x1C) | medium |
| 2BADC0 | 2BB060 | lib/spch/spchinit | lib/spch/spchinit (3D6768) | 2BADC0 iSPCH_InitInGame seq .88 size 0x48=0x48; 2BAE08 SPCH_GetSampleDataRate seq 1.00; 2BAE88 InitRuleCallbacks .95; 2BAEE8/2BAF10 InitReparmCallback/InitEventRuleCallback .93; 2BAF38 = SPCH_Init (calls rule/reparm/event init), 2BB018 = SPCH_Deinit. Order inside differs from SSX 3 | high |
| 2BB060 | 2BB610 | lib/spch/spchbank | lib/spch/spchbank (3D69F0) | GetBankPtr .93, FindBank .96, FindSubBank .93, TestSubBankBounds .97, FreeBank .86, AddToQueue .92, GetSampleTimeInQueue .91, SetCycleBits (size 0xC0 vs 0xB8), FindInsertPosition .79; 2BB4F0 (0x11C, uses bank list 0x348DCC) = AddBank-like | medium-high |
| 2BB610 | 2BC7A0 | lib/spch/spchevnt | lib/spch/spchevnt (3D7110) | SearchEventDat 1.00, FindEventDatInfo 1.00, InitEventDat 1.00, InitEventQueue .89, FindEventSlot .87, CheckLastEventIndex 1.00, AddEventV .93, EventInFollowGroup .86, ClearEvent 1.00, ClearEventQueue .81, 2BC720 SPCH_SetFilter 1.00, 2BC738 SPCH_GetEventDatInfo 1.00; event queue data 0x348E48 | medium-high |
| 2BC7A0 | 2BE218 | lib/spch/spchpick | lib/spch/spchpick (3D85C8) | GetPhraseBank .86, ClearCycleBit .88, TestBit 1.00, DecodeWeight 1.00, RepeatEvent 1.00, IterateChoice .93, InitSentenceChoice 1.00, SaveChosenSentence 1.00, OneChosen 1.00, ChooseSentence (2BDE40 0x2FC), 2BE140 = iSPCH_ChooseSingleSentence (size 0xC4 vs 0xC8, calls ChooseSentence), 2BE208 = SPCH_SetPreLoadTicks | medium |
| 2BE218 | 2BE678 | lib/spch/spchrule | lib/spch/spchrule (3DB040) | SentenceUsesParm (0x98 vs 0x90), GetRuleID 1.00, TestRuleBits 1.00, 2BE310/2BE468 = RuleSet/GetRuleSettings (called from ChooseSentence). Order inside is reversed vs SSX 3, so the start is uncertain by one function | medium |
| 2BE678 | 2BEA20 | lib/spch/spchrand | lib/spch/spchrand (3DB4D0) | 2BE678 iSPCH_EACrandom seq 1.00 size 0xEC; 2BE768 = seed (constants 0xF22D0E56, 0x96041893); 2BE8C8 = iSPCH_InitRandom (clears 32-entry history, calls seed); 2BE7D8/2BE880 history helpers; 2BE908 = iSPCH_Rand | medium-high |
| 2BEA20 | 2BEBE8 | lib/spch/spchsamp | lib/spch/spchsamp (3DB838) | InitSampleRequest 1.00, GetSampleSizeData .79 (0x168 vs 0x140), 2BEBB0 = SPCHEXT_gettick (byte-identical, callback pointer at 0x348E00) | high |
| 2BEBE8 | 2C0AF8 | lib/path, internal half (SSX 3 pathdebug + pathinit(PATHI_*) + pathserv + pathnode + part of pathvol) | lib/path/* | 2BEBE8 = PATHI_error (varargs, writes 'B' into buffer at 0x3495D3), 2BEC68 = PATHI_printf (1.00), 2BECA0 = PATHI_init, 2BEDB8 = PATH_shutdown, 2BEE88 = PATH_numtracks 1.00, 2BEFD8 = PATHI_sampleoffset .94, 2BF290 = PATHI_routenode 1.00, 2BFBB8 = PATHI_seeknextnode (.74), 2BF508 = PATHI_queuenode-sized (0x56C), 2C0AE8 = PATHI_getdebugchannels. All use one data block 0x3495C8-0x3495D3. Tricky's PATH is older and is probably only 2 objects (internal + API), not SSX 3's 8; do not split further without more evidence | medium (unit), low (finer split) |
| 2C0AF8 | 2C2040 | lib/path, API half (SSX 3 pathinit/pathcontrol/pathevent/pathvol API) | lib/path/* | 2C0AF8 PATH_getdebugchannels, 2C0B08 PATH_addmapfile-like, 2C0CB0 PATH_createstream (jump table in rodata 0x3B8E38), 2C1018 PATH_streammemsize .72, 2C1168 PATH_getplayer, 2C1430 PATH_numevents, 2C1890 PATH_clearallevents, 2C1A38 PATH_destroy, 2C1B98 PATH_pause, 2C1CC0 PATH_stop, 2C1DB8 PATH_volume, 2C1F10 PATH_fade | medium-low |
| 2C2040 | 2C2088 | shape/cmn/cluttype | shape/cmn/cluttype (3B38B8) | identical: addiu -15, sltiu 18, jump table, li 32 / 33 (SHAPE_cluttype); rodata jump table 0x3B8E80 | high |
| 2C2088 | 2C2528 | keep _Unknown (Tricky-only shape file, "streaming shape unpack") | none | 2C2088 (0x290) and UnpackStreamingShape (2C2318): call REAL__unpacksize_wrapper_, REAL__MEM_alloc, memcpy, REAL__unpack_wrapper_, ShapeUnpack. Sits between cluttype and locatshp; no SSX 3 equivalent (SSX 3's SHAPE_unpack is built differently). Candidate: part of SHAPE unpack (unpackf?) but order says it is its own object | low |
| 2C2528 | 2C2610 | shape/cmn/locatshp | shape/cmn/locatshp (3B3900) | SHAPE_locatez .75 (0xC8 vs 0xB4), SHAPE_locate .67 (0x20 vs 0x1C); calls SHAPE_pointer, SHAPE_name, strcmp | medium-high |
| 2C2610 | 2C266C | shape/cmn/shplongname (+ the 0xC stub at 2C2660, SSX 3's func_003B3CCC) | shape/cmn/shplongname (3B3A10) | SHAPE_longname .82 (0x50 vs 0x40); 2C2660 matches func_003B3CCC 1.00. In SSX 3 that stub is at the end of shpsize, so 2C2660 could instead start a missing shpsize | medium |
| 2C266C | 2C26D8 | shape/cmn/shpsubs | shape/cmn/shpsubs (3B3CD8) | SHAPE_pointer 1.00, SHAPE_name 1.00 | high |
| 2C26D8 | 2C27C8 | shape/cmn/shptype | shape/cmn/shptype (3B3DA8) | SHAPE_type .73 (0xF0 vs 0x98) | medium |
| 2C27C8 | 2C2DE0 | shape/cmn/unpackf | shape/cmn/unpackf (3B3B90) | s3DecodeRow (0x3B4) ~ decodeRGB (.55, 0x490), ShapeUnpack ~ undxtpack (.74), 2C2B80/2C2BB8 small bit-reader helpers ~ ggetm (.82), 2C2D18 is called from REAL__unpack as a decoder. Link order in Tricky is cluttype, ?, locatshp, shplongname, shpsubs, shptype, unpackf = alphabetical | medium |
| 2C2DE0 | 2C31B0 | realcore/codec/cmn/unpack | realcore/codec/cmn/unpack (3B4740) | REAL__unpack(0x1B0)+wrapper(0x1C)+REAL__unpacksize(0x1DC)+wrapper(0x1C) vs unpackz/unpack/unpacksizez/unpacksize; REAL__unpack dispatches to REF_decode (2C31B0), 2C2D18, HUFF (2C3730), 2C3540 | high |
| 2C31B0 | 2C34D8 | realcore/codec/cmn/refdecode | realcore/codec/cmn/refdecode (3B49D0) | REF_decode seq 0.99, 0x328 vs 0x330 | high |
| 2C34D8 | 2C3730 | keep _Unknown (Tricky-only codec, header 0x47FB) | none | 2C34D8 (recursive tree walk writing bytes) and 2C3540 (reads a 0x47FB header, 816-byte frame, gp-global state). Called by REAL__unpack. SSX 3 has no 0x47FB code, so this codec was dropped. Could be the bit-reader half of the huffman decoder; candidate realcore/codec/cmn/* | low |
| 2C3730 | 2C4478 | util/huffread (SSX 3 name; = EA HUFF_decompress) | util/huffread (2C76C0 in SSX 3 file offset space) | func_002C3730 is HUFF_decompress, seq 0.94 (0xD44 vs 0xC88). Tricky only has HUFF_decompress here (no HUFF_about/is/size/decode: older version) | high |
| 2C4478 | 2C4ED8 | realcore/std/cmn/ustrspf | realcore/std/cmn/ustrspf (3DBFD8) | format_uint 1.00, format_int, format_double .95, output_number .95, 2C48E8 = USTR_vsprintf (0x5A8 = 0x5A8, jump table 0x3B8ED0), 2C4E90 USTR_sprintf .88 | high |
| 2C4ED8 | 2C52F8 | realcore/std/cmn/locale | realcore/std/cmn/locale (3DB9D8) | 5 functions switch-compare language ids: getstate / setstate / compare / getstringidbyindex / getstr (2C5160 is named LOCALE_getstr__FP17cUnknownTextTablei). Sizes are bigger than SSX 3 (older), seq only .3-.5, so by position and role only. Order is locale AFTER ustrspf here, SSX 3 has locale first | medium-low |
| 2C52F8 | 2C5660 | realcore/std/cmn/ustrcore | realcore/std/cmn/ustrcore (3DBCA0) | USTR_length 1.00, findchar .75, find .81, compare/ncompare, ncopy, copycstr, format1, USTR_format2 .96 | high |
| 2C5660 | 2C6358 | realcore/file/cmn/hlafile | realcore/file/cmn/hlafile (3DEE70) | queueadd .88, queuefetch .88, newrequestid, locaterequest, releaserequest, finishrequest .94, loadfile*callback .92-.94, ASYNCFILE_init..cancel (.67-.94) | high |
| 2C6358 | 2C7E38 | realcore/file/cmn/stream | realcore/file/cmn/stream (3DFBD0) | validatehandle 1.00, inbetween 1.00, ... STREAM_create .83 (0x224 vs 0x270), queuefile .97, cancelrequest .97, get .94, release .93, requeststate .89 | high |
| 2C7E38 | 2C8938 | realcore/file/cmn/hlsfile | realcore/file/cmn/hlsfile (3E1700) | 2C7E38 = FILE_exists (0x20/0x24), filesizeatom .93, loadfileatom, loadfilesizeatom .93, loadfileatatom .95, scatterloadatom, loadbigheaderatom .94, FILE_save .93, FILE_savez .93, FILE_unpacksizez/FILE_unpacksize at the end (2C88D8, 2C8910) like SSX 3 | high |
| 2C8938 | 2C8BE8 | realcore/file/cmn/loadpack | realcore/file/cmn/loadpack (3E2190) | FILE_loadpackz .90, loadpack, FILE_loadpackatz .91, loadpackat | high |
| 2C8BE8 | 2C90C8 | realcore/file/cmn/syncfile | realcore/file/cmn/syncfile (3DEA48) | synccallback .97, syncblockio .91, FILESYS_opensync .93, readsync/writesync/closesync/sizesync/addbigsync/delbigsync/existssync (0x54 each) | high |
| 2C90C8 | 2CA170 | realcore/file/ps2/cdvd | realcore/file/ps2/cdvd (3E3588) | CDVD_readsector, scandir (0x21C vs 0x210), issueread .90, readerthread .89, recoverread, checkread .87, init (0x350 vs 0x470), findfile, readstep .92, getentry .89, findentry .90 | high |
| 2CA170 | 2CBC78 | realcore/file/ps2/filesys | realcore/file/ps2/filesys (3DCBD8) | FILESYS_init .88, initadr .91, overhead 1.00, operror 1.00, callbackop, priorityop, open/close/read/write/size .95-.96, addbig, delbig .96, atomic .92, setcurrentpath (REAL__FILESYS_setcurrentpath 0xE4), ExecCommand (2CB328, 0x458 vs 0x478), CommandCompleteCallback .95, bypassqueuefileinfo .97, reserveop .93, reservehandle | high |
| 2CBC78 | 2CBC88 | realcore/file/cmn/filesysopts (tiny) or tail of filesys | filesysopts (3DE910) | 2CBC78 = FILESYS_setmemcallbacks (.75, 0x10 vs 0x14); getopts/setopts do not exist yet in this version, so this "file" is one stub. Better to fold into filesys | low |
| 2CBC88 | 2CC2C0 | realcore/file/cmn/locatbig | realcore/file/cmn/locatbig (3E2490) | 2CBC88 compares 'BIGF' (0x42494746) = BIG_typeofheader (0x80 = 0x80); 2CBD08 BIG_sizeofheader-size; 2CBDC0 = BIG_locateentryz-size (0x250 vs 0x574); locateoffset .75, pointer .83, locate .83, locatemany .91, name .90 | medium-high |
| 2CC2C0 | 2CC808 | realcore/file/ps2/filedev | realcore/file/ps2/filedev (3E3020) | FILEDEV_init .87, resolvename .78, open .97, close .88, readexec .90, write .93, getsize | high |
| 2CC808 | 2CC9A0 | realcore/system/cmn/memfill | realcore/system/cmn/memfill (3E6448) | 2CC808 (named libc__memset) = MEM_fill, seq 1.00, size 0x12C = 0x12C; the 3 small stubs after it mirror SSX 3 memfill's two trailing functions | medium (unit end), high (MEM_fill) |
| 2CC9A0 | 2CCFC0 | mem/memalloc | mem/memalloc (252980) | 2CC9A0 = MEM_allocaligna wrapper-size, 2CCA00 _MEM_allocaligna .88 (0x54C vs 0x550), 2CCF50 MEM_allocalign, 2CCF70 (REAL__MEM_alloc) = MEM_alloc, 2CCF98 = MEM_allocz | medium-high |
| 2CCFC0 | 2CD168 | mem/memfree | mem/memfree (2523A8) | 2CCFC0 (REAL__MEM_free, 0x1A8) = _MEM_free .84 (0x1A8 vs 0x228) | medium |
| 2CD168 | 2CD250 | mem/memblock | mem/memblock (2516D0) | 2CD168 writes a block header with magic 0x424D ('MB') and size fields = MEM_initblock | medium-low |
| 2CD250 | 2CD798 | mem/memclass | mem/memclass (2516F0) | 2CD250 memset(0x34EFF8,0,64) = func_002516F0 (0x28 = 0x28, .80); MEMCLASS_create .82, remove .87, purge .81, getfree .84, MEM_largestunused .98, MEM_totalunused .95 | high |
| 2CD798 | 2CD990 | mem/meminit + memfind (+ memcontain, memlink?) | mem/meminit, memfind, memcontain, memlink, memprint | 2CD798 = MEM_initadr (printf-like debug call, 0x88 vs 0x48), 2CD8B0 = loop over class table (MEM_find-like). Cannot separate more | low |
| 2CD990 | 2CDC60 | mem/resize | mem/resize (252648) | MEM_tailsize 1.00 (0x20), 2CD9B0 MEM_size (8 = 8), _MEM_resize .94 (0x248 vs 0x244) | high |
| 2CDC60 | 2CE114 | mem/memvalid (+ memstd / MEM_validate tail) | mem/memvalid (252248) | 2CDC60 = checkfreelink .92 (0x68 = 0x68), checksentinel .76, 2CDDC0 checks block magic 'BS'/'BF' | medium |
| 2CE114 | 2CE228 | realcore/system/cmn/memcopy (MEM_copy; no SSX 3 file, it is inside memfill there) | memfill (3E6574 MEM_copy) | 2CE114 (named libc__memcpy) seq .91 vs MEM_copy, size 0x110 vs 0xE8. Tricky has MEM_fill and MEM_copy in separate objects | medium |
| 2CE228 | 2CE2C8 | realcore/system/cmn/memmove | realcore/system/cmn/memmove (3E6188) | MEM_move .88 (0x70 = 0x70), MEM_bcopy .78 (0x28 vs 0x24), 2CE2C0 tiny stub (MEM_clear?) | high |
| 2CE2C8 | 2CE3C0 | realcore/system/cmn/abortmsg | realcore/system/cmn/abortmsg (3E60E8) | SYSTEM_abortmessage .71 (0xE0 vs 0xA0), plus 2CE3A8/2CE3B8 stubs | medium |
| 2CE3C0 | 2CE950 | realcore/system/cmn/printstr | realcore/system/cmn/printstr (3E5A78) | PRINT_movedevice 1.00 (0x30 = 0x30), movechannel .79, init, restore .89, vstring, setdevicestate .90, ... todevice .81 | high |
| 2CE950 | 2CEA98 | realcore/system/cmn/realexit | realcore/system/cmn/realexit (3E49B8) | REAL_restore, REAL_exit, REAL_addexit .89, REAL_removeexit 1.00; sizes 0x60/0x20/0x78/0x50 vs 0x50/0x1C/0x68/0x4C | high |
| 2CEA98 | 2CEBB8 | realcore/system/cmn/mutex2 | realcore/system/cmn/mutex2 (3E5698) | MUTEX_create (REAL__CORE__MUTEX_init 0x44 = 0x44), destroy (0x20 vs 0x1C), lock (0x60 vs 0x58), unlock (0x50 vs 0x6C); 2CEBB0 is an 8-byte stub | high |
| 2CEBB8 | 2CEE88 | realcore/system/cmn/systask | realcore/system/cmn/systask (3E57D0) | SYNCTASK_init (0x30), add (0xB0 vs 0xCC), del .94, run (0x120 vs 0xE8), runticks .91 | high |
| 2CEE88 | 2CF550 | realcore/system/ps2/threads | realcore/system/ps2/threads (3E5018) | THREAD_createparam-size 2CEF30 (0xD8 = 0xD8), THREAD_iscurrent .88, getpriority, setpriority, release stubs (0x20 x5), 2CF2F8.. mutex/semaphore helpers. First function (2CEE88) is a guess: THREAD_init/restore are 0x38-byte functions here | medium-low |
| 2CF550 | 2CFAC0 | realcore/system/ps2/inittmr | realcore/system/ps2/inittmr (3E4AF0) | REAL__inittimer (0x14C) = TIMER_init (name differs; 0x274 in SSX 3), 2CF798 TIMER_restore .86 (0x48 vs 0x4C), 2CF7E0/2CF8E8 = saveRegisters/restoreRegisters (seq .99 with render/bxps2intc), 2CF9F0 tmrint .69. 2CF550/2CF598/2CF608 are exit-handler registration helpers sharing data 0x350688 with tmrint | medium |
| 2CFAC0 | 2CFC00 | realcore/system/cmn/timer | realcore/system/cmn/timer (3E4E98) | TIMER_gettick (0x10 vs 0xC), elapsedticks, reset, settimeout, waittimeout, testtimeout, waitticks .82, same order as SSX 3 | high |
| 2CFC00 | 2CFEB0 | realcore/system/cmn/ssort (radix + shell + debugger stub) | realcore/system/cmn/ssort (3E6328) | 2CFD90 SORT_shell .82 (0x100 vs 0xFC); 2CFE90 PRINT_debuggerfunc (0x20 vs 0x1C). 2CFC00 is a 2048-byte-table radix sort (memset(2048)) with no SSX 3 counterpart | medium |
| 2CFEB0 | (continues past 2D0000) | new unit, unidentified | none found | 2CFEB0 (0x1D0) and 2D0080 copy a 0x108-byte block from data 0x350FB8 with ldl/ldr; calls func_002DAD58. Outside this range: leave for the next pass | low |

## 2. Names to carry over

Rule check: every SSX 3 name below is for a function whose job I compared (seq >= 0.85 and size within ~30%, tiny stubs
excluded), SPCH names come from NASCAR/FIFA tables (speech_hdr.md), SHAPE/REAL_/PRINT_/FILESYS_/MEM_ names from the
PSP/FIFA 2005 tables per ea_symbol_sources.md. Mangled names are SSX 3's (static C++ functions keep their mangling in
the SSX 3 symbol table: take them verbatim). `seq` is the mnemonic ratio.

2BADC0 func_002BADC0 iSPCH_InitInGame (ssx3 3D69A8, ratio 0.88, size 0x48/0x48)
2BAE08 func_002BAE08 SPCH_GetSampleDataRate (ssx3 3D6778, ratio 1.00, size 0x80/0x80)
2BAE88 func_002BAE88 SPCH_InitRuleCallbacks (ssx3 3D6940, ratio 0.95, size 0x30/0x28)
2BB0D0 func_002BB0D0 SPCH_GetBankPtr (ssx3 3D6CC0, ratio 0.93, size 0x40/0x38)
2BB180 func_002BB180 iSPCH_FindBank (ssx3 3D6D50, ratio 0.96, size 0x70/0x68)
2BB1F0 func_002BB1F0 iSPCH_FindSubBank (ssx3 3D6DB8, ratio 0.93, size 0x80/0x78)
2BB270 func_002BB270 iSPCH_TestSubBankBounds (ssx3 3D6CF8, ratio 0.97, size 0x40/0x38)
2BB2B0 func_002BB2B0 SPCH_FreeBank (ssx3 3D6CA0, ratio 0.86, size 0x28/0x20)
2BB2D8 func_002BB2D8 iSPCHBank_AddToQueue (ssx3 3D6EE8, ratio 0.92, size 0x98/0x98)
2BB370 func_002BB370 iSPCHBank_GetSampleTimeInQueue (ssx3 3D6E30, ratio 0.91, size 0xC0/0xB8)
2BB610 func_002BB610 iSPCH_SearchEventDat (ssx3 3D8460, ratio 1.00, size 0x40/0x40)
2BB650 func_002BB650 iSPCH_FindEventDatInfo (ssx3 3D84A0, ratio 1.00, size 0x60/0x60)
2BB7A0 func_002BB7A0 iSPCH_InitEventDat (ssx3 3D8278, ratio 1.00, size 0x30/0x38)
2BB810 func_002BB810 iSPCH_InitEventQueue (ssx3 3D71D8, ratio 0.89, size 0xC8/0xC8)
2BB8D8 func_002BB8D8 iSPCH_FindEventSlot (ssx3 3D72A0, ratio 0.87, size 0x178/0x178)
2BBA50 func_002BBA50 iSPCH_CheckLastEventIndex (ssx3 3D8500, ratio 1.00, size 0x30/0x30)
2BBCF8 func_002BBCF8 SPCH_AddEventV (ssx3 3D76F0, ratio 0.93, size 0x70/0x70)
2BBD78 func_002BBD78 iSPCH_EventInFollowGroup (ssx3 3D8540, ratio 0.86, size 0x58/0x58)
2BC200 func_002BC200 iSPCH_ClearEvent (ssx3 3D7C38, ratio 1.00, size 0x120/0x120)
2BC850 func_002BC850 iSPCH_GetPhraseBank (ssx3 3DA5C8, ratio 0.86, size 0xE8/0xE8)
2BC938 func_002BC938 iSPCH_ClearCycleBit (ssx3 3DA6B0, ratio 0.88, size 0x68/0x68)
2BC9A0 func_002BC9A0 iSPCH_TestBit (ssx3 3DA718, ratio 1.00, size 0x38/0x38)
2BCDB0 func_002BCDB0 iSPCH_DecodeWeight (ssx3 3DA3C8, ratio 1.00, size 0x28/0x28)
2BCF48 func_002BCF48 iSPCH_RepeatEvent (ssx3 3DA9C8, ratio 1.00, size 0x48/0x48)
2BD2E8 func_002BD2E8 iSPCH_IterateChoice (ssx3 3DAC20, ratio 0.93, size 0x88/0x88)
2BDAE0 func_002BDAE0 iSPCH_InitSentenceChoice (ssx3 3D9A40, ratio 1.00, size 0x88/0x88)
2BDB68 func_002BDB68 iSPCH_SaveChosenSentence (ssx3 3D9AC8, ratio 1.00, size 0x108/0x110)
2BDC70 func_002BDC70 iSPCH_OneChosen (ssx3 3DA3F0, ratio 1.00, size 0x28/0x28)
2BE2B0 func_002BE2B0 iSPCH_GetRuleID (ssx3 3DB3E0, ratio 1.00, size 0x60/0x60)
2BE650 func_002BE650 iSPCH_TestRuleBits (ssx3 3DB3B8, ratio 1.00, size 0x28/0x28)
2BE678 func_002BE678 iSPCH_EACrandom (ssx3 3DB4D0, ratio 1.00, size 0xF0/0xF0)
2BEA20 func_002BEA20 iSPCH_InitSampleRequest (ssx3 3DB978, ratio 1.00, size 0x28/0x28)
2BEC68 func_002BEC68 PATHI_printf__FPce (ssx3 3D1658, ratio 1.00, size 0x38/0x38)
2BEE88 func_002BEE88 PATH_numtracks__FUi (ssx3 3D5330, ratio 1.00, size 0x80/0x88)
2BEFD8 func_002BEFD8 PATHI_sampleoffset__Fi (ssx3 3D4898, ratio 0.94, size 0x60/0x68)
2BF290 func_002BF290 PATHI_routenode__Fii (ssx3 3D3C90, ratio 1.00, size 0x90/0x90)
2C2040 func_002C2040 SHAPE_isclut__Fi (ssx3 3B4708, ratio 0.87, size 0x2C/0x38)
2C266C func_002C266C__FPvi SHAPE_pointer (ssx3 3B3CD8, ratio 1.00, size 0x28/0x28)
2C2694 func_002C2694 SHAPE_name (ssx3 3B3D00, ratio 1.00, size 0x44/0x40)
2C31B0 func_002C31B0 REF_decode__FPvPCvPi (ssx3 3B49D0, ratio 0.99, size 0x328/0x330)
2C4478 func_002C4478 format_uint (ssx3 3DBFD8, ratio 1.00, size 0x60/0x60)
2C4508 func_002C4508 format_double (ssx3 3DC068, ratio 0.95, size 0xD8/0xE0)
2C45E0 func_002C45E0 output_number__FPPUsdiiiiPCUs (ssx3 3DC148, ratio 0.95, size 0x308/0x308)
2C4E90 func_002C4E90 USTR_sprintf (ssx3 3DC9F8, ratio 0.88, size 0x48/0x48)
2C52F8 func_002C52F8 USTR_length (ssx3 3DBCA0, ratio 1.00, size 0x38/0x38)
2C5578 func_002C5578 USTR_format2 (ssx3 3DBEF0, ratio 0.96, size 0xE8/0xE8)
2C5660 func_002C5660 queueadd__FP12REQUESTQUEUEP16REQUESTSTRUCTtag (ssx3 3DEE70, ratio 0.88, size 0x68/0x68)
2C56C8 func_002C56C8 queuefetch__FP12REQUESTQUEUE (ssx3 3DEED8, ratio 0.88, size 0x68/0x68)
2C5730 func_002C5730 newrequestid__FP16REQUESTSTRUCTtag (ssx3 3DEF40, ratio 0.87, size 0x30/0x30)
2C5760 func_002C5760 locaterequest__Fi (ssx3 3DEF70, ratio 0.89, size 0x48/0x50)
2C5808 func_002C5808 finishrequest__FP16REQUESTSTRUCTtag (ssx3 3DF028, ratio 0.94, size 0x90/0x90)
2C58D0 func_002C58D0 loadfilereadcallback__FiiPv (ssx3 3DF0F0, ratio 0.93, size 0xF0/0xF0)
2C5A98 func_002C5A98 loadfileopencallback__FiiPv (ssx3 3DF2C0, ratio 0.92, size 0x100/0x100)
2C5B98 func_002C5B98 readfilereadcallback__FiiPv (ssx3 3DF3C0, ratio 0.94, size 0xC8/0xC8)
2C5E20 func_002C5E20__FPCci ASYNCFILE_load (ssx3 3DF690, ratio 0.89, size 0xB0/0xB8)
2C5F98 func_002C5F98 ASYNCFILE_read__FiiPvi (ssx3 3DF808, ratio 0.88, size 0xD8/0xE0)
2C6070 func_002C6070 ASYNCFILE_setcallback__FiPFi_v (ssx3 3DF8E8, ratio 0.92, size 0x98/0x98)
2C6108 func_002C6108__Fi ASYNCFILE_getstatus (ssx3 3DF980, ratio 0.86, size 0x58/0x58)
2C6160 func_002C6160__FiPPvi ASYNCFILE_release (ssx3 3DF9D8, ratio 0.94, size 0x118/0x118)
2C6278 func_002C6278__Fi ASYNCFILE_cancel (ssx3 3DFAF0, ratio 0.92, size 0xE0/0xE0)
2C6358 func_002C6358 validatehandle__FiPP15STREAMHEADERtagPP12TAPSTRUCTtag (ssx3 3DFBD0, ratio 1.00, size 0x38/0x38)
2C6390 func_002C6390 inbetween__FPcN20 (ssx3 3DFC08, ratio 1.00, size 0x40/0x40)
2C63D0 func_002C63D0 decbufferusage__FP15STREAMHEADERtagi (ssx3 3DFC48, ratio 0.92, size 0x90/0x90)
2C6460 func_002C6460 getfreerequest__FP15STREAMHEADERtag (ssx3 3DFCD8, ratio 0.89, size 0x80/0x80)
2C64E0 func_002C64E0 queuerequest__FP15STREAMHEADERtagP16REQUESTSTRUCTtag (ssx3 3DFD58, ratio 0.93, size 0x78/0x78)
2C6558 func_002C6558 locaterequest__FP15STREAMHEADERtagi (ssx3 3DFDD0, ratio 1.00, size 0x48/0x48)
2C65A0 func_002C65A0 freerequest__FP15STREAMHEADERtagP16REQUESTSTRUCTtag (ssx3 3DFE18, ratio 1.00, size 0x70/0x70)
2C6610 func_002C6610 filterchunk__FP15STREAMHEADERtagP14STREAMCHUNKHDR (ssx3 3DFE88, ratio 0.87, size 0x58/0x48)
2C6668 func_002C6668 parsechunks__FP15STREAMHEADERtag (ssx3 3DFED0, ratio 0.88, size 0x228/0x208)
2C6890 func_002C6890 opencallback__FiiPv (ssx3 3E00D8, ratio 0.87, size 0x40/0x40)
2C68D0 func_002C68D0 closecallback__FiiPv (ssx3 3E0118, ratio 0.90, size 0x58/0x58)
2C6928 func_002C6928 readcallback__FiiPv (ssx3 3E0170, ratio 0.93, size 0x100/0x100)
2C6A28 func_002C6A28 startnextrequest__FP15STREAMHEADERtagi (ssx3 3E0270, ratio 0.95, size 0x160/0x160)
2C6B88 func_002C6B88 restartstream__FP15STREAMHEADERtagi (ssx3 3E03D0, ratio 0.88, size 0x2C0/0x2E0)
2C6E48 func_002C6E48 STREAM_overhead (ssx3 3E06B0, ratio 1.00, size 0x28/0x28)
2C7098 func_002C7098 STREAM_setfilter (ssx3 3E0948, ratio 0.93, size 0xE0/0xE0)
2C7178 REAL__CORE__STREAM_destroy STREAM_destroy (ssx3 3E0A28, ratio 0.85, size 0xA8/0xB0)
2C7220 func_002C7220 STREAM_setpriority (ssx3 3E0AD8, ratio 0.87, size 0x50/0x50)
2C7270 func_002C7270 STREAM_setgreedylevel (ssx3 3E0B28, ratio 0.85, size 0x70/0x70)
2C72E0 func_002C72E0 STREAM_setgreedystate (ssx3 3E0B98, ratio 0.88, size 0x60/0x60)
2C7340 func_002C7340 STREAM_taphandle (ssx3 3E0BF8, ratio 0.92, size 0x60/0x60)
2C73D0 REAL__CORE__STREAM_queuefile STREAM_queuefile (ssx3 3E0C88, ratio 0.97, size 0xF8/0xF8)
2C74C8 func_002C74C8 STREAM_queuemem (ssx3 3E0D80, ratio 0.97, size 0x110/0x110)
2C75D8 REAL__CORE__STREAM_cancel STREAM_cancelrequest (ssx3 3E0E90, ratio 0.97, size 0x280/0x280)
2C7858 func_002C7858 STREAM_kill (ssx3 3E1110, ratio 0.87, size 0x1D0/0x1D0)
2C7A28 REAL__CORE__STREAM_get STREAM_get (ssx3 3E12E0, ratio 0.94, size 0x108/0x108)
2C7B30 REAL__CORE__STREAM_release STREAM_release (ssx3 3E13E8, ratio 0.93, size 0xE0/0xE0)
2C7C70 REAL__CORE__STREAM_state STREAM_isendofstream (ssx3 3E1530, ratio 0.86, size 0x48/0x50)
2C7CB8 func_002C7CB8 STREAM_buffersize (ssx3 3E1580, ratio 0.86, size 0x38/0x38)
2C7D20 func_002C7D20 STREAM_taprequestid (ssx3 3E15E8, ratio 0.94, size 0xC8/0xC8)
2C7DE8 func_002C7DE8 STREAM_requeststate (ssx3 3E16B0, ratio 0.89, size 0x50/0x50)
2C7E58 func_002C7E58 filesizeatom (ssx3 3E1728, ratio 0.93, size 0x70/0x70)
2C8258 func_002C8258 loadfileatatom__FiPv (ssx3 3E1AD0, ratio 0.95, size 0x98/0x98)
2C8398 func_002C8398 scatterloadatom (ssx3 3E1C00, ratio 0.86, size 0x98/0x98)
2C8508 func_002C8508 loadbigheaderatom (ssx3 3E1D68, ratio 0.94, size 0x160/0x160)
2C8708 func_002C8708 FILE_save (ssx3 3E1F48, ratio 0.93, size 0xE0/0xE8)
2C87E8 func_002C87E8 FILE_savez (ssx3 3E2030, ratio 0.93, size 0xF0/0x100)
2C8938 func_002C8938 FILE_loadpackz (ssx3 3E2190, ratio 0.90, size 0x138/0x160)
2C8A90 func_002C8A90 FILE_loadpackatz (ssx3 3E2310, ratio 0.91, size 0x138/0x160)
2C8BE8 func_002C8BE8 synccallback__FiiPv (ssx3 3DEA48, ratio 0.97, size 0x108/0x108)
2C8CF0 func_002C8CF0 syncblockio__FiiPviiPFiiPviiPv_i (ssx3 3DEB50, ratio 0.91, size 0xA8/0xA0)
2C94C0 func_002C94C0 CDVD_issueread (ssx3 3E3B00, ratio 0.90, size 0xC0/0xE0)
2C9580 func_002C9580 CDVD_readerthread (ssx3 3E3BE0, ratio 0.89, size 0x190/0x198)
2C9930 func_002C9930 CDVD_checkread (ssx3 3E4000, ratio 0.87, size 0x40/0x40)
2C9E20 func_002C9E20 CDVD_readstep (ssx3 3E4648, ratio 0.92, size 0x290/0x290)
2CA0B0 func_002CA0B0 CDVD_getentry (ssx3 3E48D8, ratio 0.89, size 0x70/0x90)
2CA120 func_002CA120 CDVD_findentry (ssx3 3E4968, ratio 0.90, size 0x50/0x50)
2CA170 func_002CA170 FILESYS_init (ssx3 3DCBD8, ratio 0.88, size 0x98/0xB0)
2CA208 func_002CA208 FILESYS_initadr (ssx3 3DCC88, ratio 0.91, size 0x118/0x110)
2CA320 func_002CA320 FILESYS_overhead (ssx3 3DCD98, ratio 1.00, size 0x48/0x48)
2CA410 func_002CA410 FILESYS_callbackop (ssx3 3DCF70, ratio 0.89, size 0x50/0x50)
2CA460 func_002CA460 FILESYS_priorityop (ssx3 3DCFC0, ratio 0.86, size 0x160/0x188)
2CA960 func_002CA960 FILESYS_close (ssx3 3DD5A0, ratio 0.95, size 0xA8/0xA8)
2CAA08 func_002CAA08 FILESYS_read (ssx3 3DD648, ratio 0.96, size 0xD8/0xD8)
2CAAE0 func_002CAAE0 FILESYS_write (ssx3 3DD720, ratio 0.96, size 0xC0/0xC0)
2CABA0 func_002CABA0 FILESYS_size (ssx3 3DD7E0, ratio 0.95, size 0x98/0x98)
2CAC38 func_002CAC38 FILESYS_null (ssx3 3DD878, ratio 0.85, size 0x70/0x70)
2CACA8 func_002CACA8 iFILE_addbigreadcallback (ssx3 3DD8E8, ratio 0.90, size 0x118/0x128)
2CADC0 func_002CADC0 iFILE_addbigopencallback (ssx3 3DDA10, ratio 0.95, size 0xB0/0xB0)
2CAFD8 func_002CAFD8 FILESYS_delbig (ssx3 3DDC30, ratio 0.96, size 0x1B8/0x1C0)
2CB190 func_002CB190 FILESYS_atomic (ssx3 3DDDF0, ratio 0.92, size 0x60/0x60)
2CB780 func_002CB780 iFILESYS_CommandCompleteCallback (ssx3 3DE420, ratio 0.95, size 0xA8/0xA8)
2CB830 func_002CB830 FILESYS_bypassqueuefileinfo (ssx3 3DE4D0, ratio 0.97, size 0x198/0x198)
2CB9D0 func_002CB9D0 reserveop__Fv (ssx3 3DE670, ratio 0.93, size 0x148/0x140)
2CBB68 func_002CBB68 reservehandle__Fv (ssx3 3DE800, ratio 0.90, size 0xC0/0xC0)
2CC120 func_002CC120 BIG_locatemany (ssx3 3E2E50, ratio 0.91, size 0x90/0x90)
2CC268 func_002CC268 BIG_name (ssx3 3E2F70, ratio 0.90, size 0x58/0x58)
2CC2C0 func_002CC2C0 FILEDEV_init__Fii (ssx3 3E3020, ratio 0.87, size 0x68/0x78)
2CC4B8 func_002CC4B8 FILEDEV_open__FPCcUiPi (ssx3 3E3208, ratio 0.97, size 0xF0/0xF0)
2CC5A8 func_002CC5A8 FILEDEV_close__Fi (ssx3 3E32F8, ratio 0.88, size 0x58/0x58)
2CC680 func_002CC680 FILEDEV_readexec__Fv (ssx3 3E33B0, ratio 0.90, size 0xB0/0xC8)
2CC730 func_002CC730 FILEDEV_write__FiPvii (ssx3 3E3478, ratio 0.93, size 0x70/0x70)
2CC808 libc__memset MEM_fill (ssx3 3E6448, ratio 1.00, size 0x130/0x12C)
2CCA00 func_002CCA00 _MEM_allocaligna (ssx3 252A10, ratio 0.88, size 0x550/0x550)
2CD500 func_002CD500 MEMCLASS_remove (ssx3 251998, ratio 0.87, size 0x70/0x70)
2CD738 func_002CD738 MEM_totalunused (ssx3 251B50, ratio 0.95, size 0x58/0x60)
2CD990 func_002CD990 MEM_tailsize (ssx3 252960, ratio 1.00, size 0x20/0x20)
2CDA18 func_002CDA18 _MEM_resize (ssx3 252718, ratio 0.94, size 0x248/0x248)
2CDC60 func_002CDC60 checkfreelink (ssx3 252248, ratio 0.92, size 0x68/0x68)
2CE114 libc__memcpy MEM_copy (ssx3 3E6574, ratio 0.91, size 0x114/0xE8)
2CE228 func_002CE228 MEM_move (ssx3 3E6188, ratio 0.88, size 0x70/0x70)
2CE3C0 func_002CE3C0 PRINT_movedevice__F11PRINTDEVICEi (ssx3 3E5A78, ratio 1.00, size 0x30/0x30)
2CE6E0 func_002CE6E0 PRINT_setdevicestate (ssx3 3E5DC8, ratio 0.90, size 0x68/0x70)
2CE9D0 func_002CE9D0 REAL_addexit (ssx3 3E4A30, ratio 0.89, size 0x78/0x70)
2CEA48 func_002CEA48 REAL_removeexit (ssx3 3E4AA0, ratio 1.00, size 0x50/0x50)
2CEC98 func_002CEC98 SYNCTASK_del (ssx3 3E58C8, ratio 0.94, size 0x68/0x60)
2CEE20 func_002CEE20 SYNCTASK_runticks (ssx3 3E5A10, ratio 0.91, size 0x68/0x68)
2CF200 func_002CF200 THREAD_iscurrent (ssx3 3E5440, ratio 0.88, size 0x50/0x58)
2CF798 func_002CF798 TIMER_restore (ssx3 3E4D68, ratio 0.86, size 0x48/0x50)

Name conflicts with Tricky's existing symbols (keep Tricky's only if the manager prefers; the SSX 3/EA name is the
real EA identifier):
- REAL__CORE__STREAM_create/destroy/queuefile/cancel/get/release/state = STREAM_create, STREAM_destroy,
  STREAM_queuefile, STREAM_cancelrequest, STREAM_get, STREAM_release; REAL__CORE__STREAM_state (0x48 vs 0x38) is
  closer to STREAM_isendofstream (.86) than to STREAM_state, so check before renaming.
- libc__memset (2CC808) is EA's MEM_fill (seq 1.00, same size, same unit as MEM_fill). libc__memcpy (2CE114) is EA's
  MEM_copy (seq .91). Neither is the Sony/toolchain libc; the real libc is further up (libc__malloc at 2FA818).
- REAL__MEM_alloc (2CCF70) = MEM_alloc (0x28 wrapper), REAL__MEM_free (2CCFC0) = _MEM_free (.84).
- REAL__CORE__MUTEX_init/lock/unlock (2CEA98/2CEB00/2CEB60) = MUTEX_create/MUTEX_lock/MUTEX_unlock; lock .71, unlock
  .76 on seq, sizes close.
- REAL__inittimer (2CF648) is TIMER_init in SSX 3 (seq .31, size differs by half): role-based only, keep Tricky's name
  until checked.
- REAL__unpack/REAL__unpacksize and their _wrapper_ = unpackz/unpacksizez and unpack/unpacksize by position only.
- REAL__FILESYS_setcurrentpath (2CB218, 0xE4 vs 0x108) = FILESYS_setcurrentpath by position (between FILESYS_atomic
  and FILESYS_getcurrentpath at 2CB300).
- REAL__loadfileadr_ (2C8018, 0x50) sits where SSX 3 has FILE_load (0x40) / loadfileatom; not named in SSX 3 sources.

Candidates (not names), by position only, from the unit tables: 2C8018-2C8398 hlsfile run = FILE_load, FILE_loadz,
FILE_loadsize, FILE_loadsizez, FILE_loadat, FILE_loadatz, FILE_scatterload, FILE_scatterloadz (sizes within 0x10);
2C88D8/2C8910 = FILE_unpacksizez/FILE_unpacksize; 2CE298 = MEM_bcopy; 2CA3E0 = FILESYS_opuserdata; 2CAC38 =
FILESYS_null; 2CC120 BIG_locatemany; 2CBC78 FILESYS_setmemcallbacks.

## 3. Surprises

- tu_002BAB58 is not the video player or EA realcore first: its first 0x120 bytes are the end of a video-player
  object, then 0x4000 bytes of SPCH and PATH (SSX 3's lib/spch and lib/path), then shape, codec, std, file and mem.
  The video player, Sony libpad etc. are not in 0x2BAB58-0x2D0000.
- Link order differs from SSX 3: SPCH before PATH; shape and codec after both; realcore std then file, then mem/*
  (SSX 3 has mem/* near 0x2516D0, far from realcore), then system. Inside realcore/file: hlafile, stream, hlsfile,
  loadpack, syncfile, cdvd, filesys, locatbig, filedev (SSX 3: filesys, syncfile, hlafile, stream, hlsfile, loadpack,
  locatbig, filedev, cdvd). Inside system: memfill, memcopy, memmove, abortmsg, printstr, realexit, mutex2, systask,
  threads, inittmr, timer, ssort (SSX 3: realexit, inittmr, timer, threads, mutex2, systask, printstr, abortmsg,
  memmove, memclear, validadr, crc, ssort, memfill). Tricky's mem/* objects use the same names as SSX 3's.
- Tricky's older libs are smaller and have fewer files: no filesysopts getters, no HUFF_about/is/size/decode, no
  SHAPE_depth/size/getoffset/clone here, PATH apparently two objects instead of eight, no strconv, no crc/validadr
  in system (they may exist as tiny functions I did not match).
- Tricky-only code: the 0x47FB codec (2C34D8, 2C3540), the radix sort (2CFC00), the "streaming shape" unpack
  (2C2088, UnpackStreamingShape), and the video-player operator delete (2BABC0) and the toolchain's start-up pair (2BAC00-2BAC78).

Correction (2026-12-24): 2BAC00-2BAC78, called a static constructor and destructor pair above, is `libgcc/ctors`: it registers
the exception-frame tables of the C++ runtime. The video player ends at 2BAC00. See "Files from 0x220000 up" in doc/name_sources.md.
- libc__memset/libc__memcpy in symbol_addrs are really EA MEM_fill / MEM_copy.
- Tricky shape files appear alphabetical (cluttype, locatshp, shplongname, shpsubs, shptype, unpackf), SSX 3's yaml
  order is not.
- Data locality (D sections) agrees with the splits: spch uses 0x348DC0-0x3495xx, path 0x3495C8-0x3495D3, cdvd 0x349D40,
  filesys 0x34EEC0, mem 0x34EFF8, system 0x34F2F8-0x350688; rodata strings run 0x3B8DD8 (video player) -> 0x3B8E20
  (spch rule) -> 0x3B8E38 (path) -> 0x3B8E80 (cluttype) -> 0x3B8ED0 (vsprintf) -> 0x3B9028.. (hlafile) -> 0x3B90C8
  (abortmsg) in ascending order with the units above.
