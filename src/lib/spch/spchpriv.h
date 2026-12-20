#ifndef LIB_SPCH_SPCHPRIV_H
#define LIB_SPCH_SPCHPRIV_H

const int SN114LIB_INIT_MAGIC = 0x1789A34;
extern int D_00348DC8;

struct VOXBANKHDR {
    unsigned short id;
    unsigned short subId;
    unsigned char flags;
    unsigned char count;
    char pad6[4];
    unsigned short limit;
};

#endif
