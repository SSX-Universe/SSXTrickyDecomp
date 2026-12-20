#ifndef LIB_SPCH_SPCHPRIV_H
#define LIB_SPCH_SPCHPRIV_H

const int SN114LIB_INIT_MAGIC = 0x1789A34;
extern int D_00348DC8;

struct VoxDat {
    /* 0x00 */ unsigned short Format;
    /* 0x02 */ char Unknown02[6];
    /* 0x08 */ unsigned char b8;
    /* 0x09 */ unsigned char b9;
    /* 0x0A */ char Unknown0A[6];
    /* 0x10 */ unsigned short count;
    /* 0x12 */ char Unknown12[2];
    /* 0x14 */ unsigned short filterLength;
    /* 0x16 */ char Unknown16[2];
    /* 0x18 */ unsigned short index[1];
};

struct EventDat {
    /* 0x00 */ VoxDat* bank;
    /* 0x04 */ int value;
};

extern EventDat D_00348E08[];

struct VoxInGame {
    /* 0x00 */ unsigned short id;
    /* 0x04 */ int value;
};

extern VoxInGame D_003494B0[8];

struct VOXBANKHDR {
    /* 0x00 */ unsigned short id;
    /* 0x02 */ unsigned short subId;
    /* 0x04 */ unsigned char flags;
    /* 0x05 */ unsigned char width;
    /* 0x06 */ unsigned char count;
    /* 0x07 */ unsigned char scale;
    /* 0x08 */ unsigned short end;
    /* 0x0A */ unsigned short limit;
};

inline unsigned char* slotData(VOXBANKHDR* slot)
{
    unsigned char* data = (unsigned char*)slot + (slot->width * ((slot->flags & 15) + 2) + 12);
    return data + ((slot->flags & 0x70) >> 3);
}

#endif
