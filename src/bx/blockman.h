#ifndef BX_BLOCKMAN_H
#define BX_BLOCKMAN_H

// The range of memory a pool hands its blocks out of.
struct tMemPool {
    /* 0x0 */ int Start;
    /* 0x4 */ int Size;
};

// The header in front of every block handed out by cBlockMan. A free block links to the next one of its group; an
// allocated one holds the debug name instead. Size 0x10.
struct tMemBlock {
    /* 0x0 */ int Group;
    union {
        /* 0x4 */ tMemBlock* Next;
        /* 0x4 */ const char* Name;
    };
    /* 0x8 */ int Unknown08; // the allocation's last two arguments (SSX 3's PSP build has a file and a line)
    /* 0xC */ int Unknown0C;
};

// One group of fixed-size blocks (SSX 3's names, in Tricky's older order). Size 0x10.
struct tBlockGroup {
    /* 0x0 */ int NumBlocks;
    /* 0x4 */ unsigned int Size; // of one block, without its header
    /* 0x8 */ tMemBlock* FreeBlocks;
    /* 0xC */ char* MemBlock;
};

// The groups to make.
struct tBlockPoolDesc {
    /* 0x0 */ int NumBlocks;
    /* 0x4 */ int BlockSize;
};

// The fixed-size block allocator (SSX 3's cBlockMan; both allocate their memory as "BlockManMem"). Size 0x10.
class cBlockMan : public tMemPool {
public:
    cBlockMan(); // 0x23D148
    // Rounds a size up to a multiple of 16 (SSX 3's name and spelling; the alignment is a member there).
    static int allignSize(int size) { return (size + 15) / 16 * 16; }
    void init(int numPools, const tBlockPoolDesc* descs);
    // Descriptive name: Frees every group of blocks.
    void purge(); // frees the memory

    /* 0x8 */ tBlockGroup* Groups;
    /* 0xC */ int NumGroups;
};

extern cBlockMan gBlockMan;

#endif /* BX_BLOCKMAN_H */
