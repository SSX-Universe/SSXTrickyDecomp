#ifndef UI_OVERLAYRECORD_H
#define UI_OVERLAYRECORD_H

struct tOverlayRecord {
    // The default values are the ones the files' static initialisers store (see ui/overlaydefaults.h).
    tOverlayRecord(int unknown00 = -1, float scaleX = 1.0f, float scaleY = 1.0f, float unknown0C = 0.0f,
                   float unknown10 = 0.0f, float unknown14 = 1.0f, float unknown18 = 1.0f)
        : Unknown00(unknown00), ScaleX(scaleX), ScaleY(scaleY), Unknown0C(unknown0C), Unknown10(unknown10),
          Unknown14(unknown14), Unknown18(unknown18)
    {
    }

    /* 0x00 */ int Unknown00;
    /* 0x04 */ float ScaleX;
    /* 0x08 */ float ScaleY;
    /* 0x0C */ float Unknown0C;
    /* 0x10 */ float Unknown10;
    /* 0x14 */ float Unknown14;
    /* 0x18 */ float Unknown18;
};

// Draw a picture record; the second repeats the picture.
void func_001FC178(void* record, float x, float y, float width, float height, int flags);
void func_001FC728(void* record, float x, float y, float width, float height, int flags, float tilesX, float tilesY);

#endif
