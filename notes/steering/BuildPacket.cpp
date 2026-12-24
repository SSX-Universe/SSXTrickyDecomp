INCLUDE_ASM("render/ps2graphicsman", BuildPacket__12cPS2GridMeshiiP10tGridStripPc);
#ifdef SKIP_ASM
// 57.05%, see doc/problematic_functions.md
// A VIF UNPACK code: VU address, element count, FLG bit (address relative to TOPS) and the command byte, as the
// high word (SSX 3's).
static inline unsigned int VifUnpackCode(int addr, int num, int flg, unsigned int cmd)
{
    return (addr | cmd) | ((num << 16) | (flg << 15));
}

// Builds one strip buffer's DMA packet in mem (a VIF unpack of the strip lengths, UVs, colours and vertices for each
// chunk, then the program call) and points the strips at their data in it.
void cPS2GridMesh::BuildPacket(int numStrip, int stripLen, tGridStrip* strips, char* mem)
{
    unsigned int first = reinterpret_cast<unsigned int>(D_130) >> 3;
    unsigned int next = reinterpret_cast<unsigned int>(D_1E0) >> 3;
    MEM_fill(mem, 0, BufferQwc << 4);
    unsigned long* p = reinterpret_cast<unsigned long*>(mem);
    int strip = 0;
    int qwc = 0;
    unsigned long nreg = 3;
    unsigned long prim = 0x5C;
    unsigned long regs = 0x412;
    *p++ = (BufferQwc - 3) | 0x10000000;
    *p++ = 0;
    for (int i = 0; i < NumChunks; i++) {
        int base = i == 0 ? 0xB : 0;
        *p++ = 0x0100010100000000;
        *p++ = static_cast<unsigned long>(static_cast<unsigned int>(base) | 0x6C028000) << 32;
        *p++ = static_cast<unsigned long>(Chunks[i].NumVertices) | (1UL << 15) | (1UL << 46) | (prim << 47) | (nreg << 60);
        *p++ = regs;
        *p++ = Chunks[i].NumStrips;
        *p++ = Chunks[i].NumVertices;
        *p++ = 0x0100010100000000;
        *p++ = static_cast<unsigned long>(VifUnpackCode(base + 2, Chunks[i].NumStrips, 1, 0x66000000)) << 32;
        unsigned char* lengths = reinterpret_cast<unsigned char*>(p);
        for (int j = 0; j < Chunks[i].NumStrips; j++) {
            *lengths++ = static_cast<unsigned char>(stripLen) * 3;
            *lengths++ = 0;
        }
        int lengthQwords = (Chunks[i].NumStrips * 2) / 16;
        unsigned long* uvCode = p + (((Chunks[i].NumStrips * 2) & 15) ? lengthQwords + 1 : lengthQwords) * 2;
        qwc += (((Chunks[i].NumStrips * 2) & 15) ? (Chunks[i].NumStrips * 2) / 16 + 1 : (Chunks[i].NumStrips * 2) / 16);
        int colourBase = base + 1;
        int vertBase = base + 2;
        int offset = Chunks[i].NumStrips + 2;
        int uvAddr = base + offset;
        int colourAddr = colourBase + offset;
        int vertAddr = vertBase + offset;
        uvCode[0] = 0x3000000005000000;
        uvCode[1] = 0;
        uvCode[2] = 0x0000100000001000;
        uvCode[3] = 0x5050505020000000;
        uvCode[4] = 0x0100010300000000;
        uvCode[5] = static_cast<unsigned long>(VifUnpackCode(uvAddr, Chunks[i].NumVertices, 1, 0x75000000)) << 32;
        p = uvCode + 6;
        short* uvs = reinterpret_cast<short*>(p);
        int uvQwords = (Chunks[i].NumVertices * 4) / 16;
        unsigned long* colourCode = p + (((Chunks[i].NumVertices * 4) & 15) ? uvQwords + 1 : uvQwords) * 2;
        qwc += (((Chunks[i].NumVertices * 4) & 15) ? (Chunks[i].NumVertices * 4) / 16 + 1 : (Chunks[i].NumVertices * 4) / 16);
        colourCode[0] = 0x3000000005000000;
        colourCode[1] = 0;
        colourCode[2] = 0x0000800000000000;
        colourCode[3] = 0x4040404020000000;
        colourCode[4] = 0x0100010300000000;
        colourCode[5] = static_cast<unsigned long>(VifUnpackCode(colourAddr, Chunks[i].NumVertices, 1, 0x79000000)) << 32;
        p = colourCode + 6;
        short* colours = reinterpret_cast<short*>(p);
        int colourQwords = (Chunks[i].NumVertices * 6) / 16;
        unsigned long* vertCode = p + (((Chunks[i].NumVertices * 6) & 15) ? colourQwords + 1 : colourQwords) * 2;
        qwc += (((Chunks[i].NumVertices * 6) & 15) ? (Chunks[i].NumVertices * 6) / 16 + 1 : (Chunks[i].NumVertices * 6) / 16);
        vertCode[0] = 0x0100010300000000;
        vertCode[1] = static_cast<unsigned long>(VifUnpackCode(vertAddr, Chunks[i].NumVertices, 1, 0x79000000)) << 32;
        p = vertCode + 2;
        short* verts = reinterpret_cast<short*>(p);
        int vertQwords = (Chunks[i].NumVertices * 6) / 16;
        unsigned long* callCode = p + (((Chunks[i].NumVertices * 6) & 15) ? vertQwords + 1 : vertQwords) * 2;
        qwc += (((Chunks[i].NumVertices * 6) & 15) ? (Chunks[i].NumVertices * 6) / 16 + 1 : (Chunks[i].NumVertices * 6) / 16);
        if (i == 0) {
            callCode[0] = 0;
            callCode[1] = static_cast<unsigned long>(first | 0x14000000) << 32;
            p = callCode + 2;
        } else {
            callCode[0] = 0;
            callCode[1] = static_cast<unsigned long>(next | 0x14000000) << 32;
            p = callCode + 2;
        }
        for (int j = 0; j < Chunks[i].NumStrips; j++) {
            int vertex = j * stripLen;
            strips[strip].cnt = stripLen;
            strips[strip].Uvs = uvs + vertex * 2;
            strips[strip].Colours = colours + vertex * 3;
            strips[strip].Verts = verts + vertex * 3;
            strip++;
        }
    }
    *p++ = 0x60000001;
    *p++ = 0;
    *p++ = 0;
    *p++ = 0x0100010100000000;
}
#endif
