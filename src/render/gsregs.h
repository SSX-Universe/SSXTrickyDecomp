// Descriptive file name.
#ifndef RENDER_GSREGS_H
#define RENDER_GSREGS_H

// The registers of the GS (the PS2's rasteriser) and the tags of the packets that reach it: DMA tag, VIF code, GIF tag. The
// SCE_ names are those of the PS2 manuals; the others are descriptive.

// Register numbers. Most registers exist twice, one for each drawing context.
#define SCE_GS_PRIM 0x00
#define SCE_GS_RGBAQ 0x01
#define SCE_GS_XYZ2 0x05
#define SCE_GS_TEX0_1 0x06
#define SCE_GS_TEX0_2 0x07
#define SCE_GS_CLAMP_1 0x08
#define SCE_GS_CLAMP_2 0x09
#define SCE_GS_TEX1_1 0x14
#define SCE_GS_TEX1_2 0x15
#define SCE_GS_XYOFFSET_1 0x18
#define SCE_GS_XYOFFSET_2 0x19
#define SCE_GS_PRMODECONT 0x1A
#define SCE_GS_SCANMSK 0x22
#define SCE_GS_MIPTBP1_1 0x34
#define SCE_GS_MIPTBP1_2 0x35
#define SCE_GS_TEXA 0x3B
#define SCE_GS_TEXFLUSH 0x3F
#define SCE_GS_SCISSOR_1 0x40
#define SCE_GS_SCISSOR_2 0x41
#define SCE_GS_ALPHA_1 0x42
#define SCE_GS_ALPHA_2 0x43
#define SCE_GS_DIMX 0x44
#define SCE_GS_DTHE 0x45
#define SCE_GS_COLCLAMP 0x46
#define SCE_GS_TEST_1 0x47
#define SCE_GS_TEST_2 0x48
#define SCE_GS_PABE 0x49
#define SCE_GS_FBA_1 0x4A
#define SCE_GS_FBA_2 0x4B
#define SCE_GS_FRAME_1 0x4C
#define SCE_GS_FRAME_2 0x4D
#define SCE_GS_ZBUF_1 0x4E
#define SCE_GS_ZBUF_2 0x4F
#define SCE_GS_BITBLTBUF 0x50
#define SCE_GS_TRXPOS 0x51
#define SCE_GS_TRXREG 0x52
#define SCE_GS_TRXDIR 0x53
#define SCE_GS_FINISH 0x61

// What is drawn.
#define SCE_GS_PRIM_LINESTRIP 2
#define SCE_GS_PRIM_TRIANGLE 3
#define SCE_GS_PRIM_TRISTRIP 4
#define SCE_GS_PRIM_TRIFAN 5
#define SCE_GS_PRIM_SPRITE 6

// Pixel formats: 32 bit, 24 bit, 16 bit, 8 bit with a palette, and 8 bit in the high bytes of a 32 bit buffer.
#define SCE_GS_PSMCT32 0x00
#define SCE_GS_PSMCT24 0x01
#define SCE_GS_PSMCT16 0x02
#define SCE_GS_PSMT8 0x13
#define SCE_GS_PSMT8H 0x1B
#define SCE_GS_PSMT4 0x14
#define SCE_GS_PSMCT16S 0x0A
// And of the Z buffer.
#define SCE_GS_PSMZ32 0x30
#define SCE_GS_PSMZ24 0x31
#define SCE_GS_PSMZ16 0x32
#define SCE_GS_PSMZ16S 0x3A

// How the alpha test compares a pixel's alpha with the reference, and the depth test its depth with the buffer's.
#define SCE_GS_ALPHA_ALWAYS 1
#define SCE_GS_ALPHA_LESS 2
#define SCE_GS_ALPHA_GREATER 6
#define SCE_GS_DEPTH_ALWAYS 1
#define SCE_GS_DEPTH_GEQUAL 2
#define SCE_GS_DEPTH_GREATER 3

// Register values.
#define SCE_GS_SET_PRIM(prim, iip, tme, fge, abe, aa1, fst, ctxt, fix) \
    ((unsigned long)(prim) | ((unsigned long)(iip) << 3) | ((unsigned long)(tme) << 4) | ((unsigned long)(fge) << 5) | \
     ((unsigned long)(abe) << 6) | ((unsigned long)(aa1) << 7) | ((unsigned long)(fst) << 8) | \
     ((unsigned long)(ctxt) << 9) | ((unsigned long)(fix) << 10))
#define SCE_GS_SET_TEX0(tbp0, tbw, psm, tw, th, tcc, tfx, cbp, cpsm, csm, csa, cld) \
    ((unsigned long)(tbp0) | ((unsigned long)(tbw) << 14) | ((unsigned long)(psm) << 20) | ((unsigned long)(tw) << 26) | \
     ((unsigned long)(th) << 30) | ((unsigned long)(tcc) << 34) | ((unsigned long)(tfx) << 35) | \
     ((unsigned long)(cbp) << 37) | ((unsigned long)(cpsm) << 51) | ((unsigned long)(csm) << 55) | \
     ((unsigned long)(csa) << 56) | ((unsigned long)(cld) << 61))
#define SCE_GS_SET_TEX1(lcm, mxl, mmag, mmin, mtba, l, k) \
    ((unsigned long)(lcm) | ((unsigned long)(mxl) << 2) | ((unsigned long)(mmag) << 5) | ((unsigned long)(mmin) << 6) | \
     ((unsigned long)(mtba) << 9) | ((unsigned long)(l) << 19) | ((unsigned long)(k) << 32))
#define SCE_GS_SET_CLAMP(wms, wmt, minu, maxu, minv, maxv) \
    ((unsigned long)(wms) | ((unsigned long)(wmt) << 2) | ((unsigned long)(minu) << 4) | ((unsigned long)(maxu) << 14) | \
     ((unsigned long)(minv) << 24) | ((unsigned long)(maxv) << 34))
#define SCE_GS_SET_SCISSOR(scax0, scax1, scay0, scay1) \
    ((unsigned long)(scax0) | ((unsigned long)(scax1) << 16) | ((unsigned long)(scay0) << 32) | \
     ((unsigned long)(scay1) << 48))
#define SCE_GS_SET_ALPHA(a, b, c, d, fix) \
    ((unsigned long)(a) | ((unsigned long)(b) << 2) | ((unsigned long)(c) << 4) | ((unsigned long)(d) << 6) | \
     ((unsigned long)(fix) << 32))
#define SCE_GS_SET_TEST(ate, atst, aref, afail, date, datm, zte, ztst) \
    ((unsigned long)(ate) | ((unsigned long)(atst) << 1) | ((unsigned long)(aref) << 4) | ((unsigned long)(afail) << 12) | \
     ((unsigned long)(date) << 14) | ((unsigned long)(datm) << 15) | ((unsigned long)(zte) << 16) | \
     ((unsigned long)(ztst) << 17))
#define SCE_GS_SET_FRAME(fbp, fbw, psm, fbmask) \
    ((unsigned long)(fbp) | ((unsigned long)(fbw) << 16) | ((unsigned long)(psm) << 24) | ((unsigned long)(fbmask) << 32))
#define SCE_GS_SET_ZBUF(zbp, psm, zmsk) \
    ((unsigned long)(zbp) | ((unsigned long)(psm) << 24) | ((unsigned long)(zmsk) << 32))
#define SCE_GS_SET_XYOFFSET(ofx, ofy) ((unsigned long)(ofx) | ((unsigned long)(ofy) << 32))
#define SCE_GS_SET_RGBAQ(r, g, b, a, q) \
    ((unsigned long)(r) | ((unsigned long)(g) << 8) | ((unsigned long)(b) << 16) | ((unsigned long)(a) << 24) | \
     ((unsigned long)(q) << 32))
#define SCE_GS_SET_ST(s, t) ((unsigned long)(s) | ((unsigned long)(t) << 32))
#define SCE_GS_SET_XYZ(x, y, z) ((unsigned long)(x) | ((unsigned long)(y) << 16) | ((unsigned long)(z) << 32))
#define SCE_GS_SET_BITBLTBUF(sbp, sbw, spsm, dbp, dbw, dpsm) \
    ((unsigned long)(sbp) | ((unsigned long)(sbw) << 16) | ((unsigned long)(spsm) << 24) | ((unsigned long)(dbp) << 32) | \
     ((unsigned long)(dbw) << 48) | ((unsigned long)(dpsm) << 56))
#define SCE_GS_SET_TRXPOS(ssax, ssay, dsax, dsay) \
    ((unsigned long)(ssax) | ((unsigned long)(ssay) << 16) | ((unsigned long)(dsax) << 32) | \
     ((unsigned long)(dsay) << 48))
#define SCE_GS_SET_TRXREG(rrw, rrh) ((unsigned long)(rrw) | ((unsigned long)(rrh) << 32))

// The first word of a DMA tag: how many quadwords follow, and where the chain goes on. CNT: behind them; NEXT: at the address
// in the second word; REF: they are at that address; CALL and RET: a subroutine; END: nowhere.
#define DMA_CNT(quadwords) (0x10000000 | (quadwords))
#define DMA_NEXT(quadwords) (0x20000000 | (quadwords))
#define DMA_REF(quadwords) (0x30000000 | (quadwords))
#define DMA_CALL(quadwords) (0x50000000 | (quadwords))
#define DMA_RET(quadwords) (0x60000000 | (quadwords))
#define DMA_END(quadwords) (0x70000000 | (quadwords))
// The number in bits 28 to 30 of a tag.
enum eDmaTagId {
    DMA_ID_REFE = 0,
    DMA_ID_CNT = 1,
    DMA_ID_NEXT = 2,
    DMA_ID_REF = 3,
    DMA_ID_REFS = 4,
    DMA_ID_CALL = 5,
    DMA_ID_RET = 6,
    DMA_ID_END = 7,
};
// Both words of a tag with an address: a pointer, or for DMA_TAG_NUMBER an address that is kept as a number.
#define DMA_TAG(tag, pointer) DMA_TAG_NUMBER(tag, reinterpret_cast<unsigned int>(pointer))
#define DMA_TAG_NUMBER(tag, address) ((static_cast<unsigned long>(static_cast<unsigned int>(address)) << 32) | (tag))

// VIF codes. DIRECT sends quadwords on to the GIF, UNPACK writes them to VU1's memory; the FLUSH ones wait for VU1 (FLUSHE),
// for the GIF too (FLUSH), and for both and the third GIF path (FLUSHA).
#define VIF_FLUSHE 0x10000000
#define VIF_FLUSH 0x11000000
#define VIF_FLUSHA 0x13000000
#define VIF_DIRECT(quadwords) (0x50000000 | (quadwords))
#define VIF_UNPACK(quadwords, address) (0x6C000000 | ((quadwords) << 16) | (address))
// UNPACK for smaller data: one word, two words, pairs of bytes, and pairs and triples of 16 bit numbers. What the last two
// don't fill comes from the mask and the row that STMASK and STROW set.
#define VIF_UNPACK_S_32 0x60000000
#define VIF_UNPACK_V2_32 0x64000000
#define VIF_UNPACK_V2_8 0x66000000
#define VIF_UNPACK_V2_16_MASKED 0x75000000
#define VIF_UNPACK_V3_16_MASKED 0x79000000
#define VIF_STMASK 0x20000000
#define VIF_STROW 0x30000000
// UNPACK writes the first write quadwords of every cycle quadwords.
#define VIF_STCYCL(cycle, write) (0x01000000 | ((write) << 8) | (cycle))
// With mode 1 UNPACK adds the row to the data.
#define VIF_STMOD(mode) (0x05000000 | (mode))
// Added to the address of an UNPACK that goes to the buffer that VU1 is not working on.
#define VIF_TOPS 0x8000
// Start a VU1 program, given its address divided by 8. MSCALF also waits for the GIF first.
#define VIF_MSCAL(program) (0x14000000 | (program))
#define VIF_MSCALF(program) (0x15000000 | (program))
// The two codes that fit into a doubleword.
#define VIF_CODES(first, second) (((unsigned long)(unsigned int)(second) << 32) | (first))

// A GIF tag; behind it, in the next doubleword, stands which registers the nreg values of each loop go to.
#define SCE_GIF_SET_TAG(nloop, eop, pre, prim, flg, nreg) \
    ((unsigned long)(nloop) | ((unsigned long)(eop) << 15) | ((unsigned long)(pre) << 46) | ((unsigned long)(prim) << 47) | \
     ((unsigned long)(flg) << 58) | ((unsigned long)(nreg) << 60))
#define SCE_GIF_PACKED 0
#define SCE_GIF_REGLIST 1
#define SCE_GIF_IMAGE 2
#define GIF_ADDRESS_DATA 0xE // each value is followed by the number of the register that it is for
#define GIF_ST_RGBAQ_XYZF 0x412 // three registers for each vertex
#define GIF_RGBAQ_XYZF 0x41F // the same with the first left out

// Descriptive name: the bits of a float, as the GS registers take them.
inline int floatBits(float value)
{
    union {
        float Float;
        int Int;
    } bits;
    bits.Float = value;
    return bits.Int;
}

#endif /* RENDER_GSREGS_H */
