#ifndef UI_OVERLAYRECORD_H
#define UI_OVERLAYRECORD_H

struct tOverlayRecord {
    // The default values are the ones the files' static initialisers store (see ui/overlaydefaults.h).
    tOverlayRecord(int unknown00 = -1, float scaleX = 1.0f, float scaleY = 1.0f, float unknown0C = 0.0f,
                   float unknown10 = 0.0f, float unknown14 = 1.0f, float unknown18 = 1.0f)
        : TextureId(unknown00), ScaleX(scaleX), ScaleY(scaleY), TexTop(unknown0C), TexLeft(unknown10),
          TexRight(unknown14), TexBottom(unknown18)
    {
    }

    // Descriptive name: The id of the texture the picture is taken from, -1 for none.
    /* 0x00 */ int TextureId;
    /* 0x04 */ float ScaleX;
    /* 0x08 */ float ScaleY;
    // Descriptive name: The texture coordinate of the picture's top edge.
    /* 0x0C */ float TexTop;
    // Descriptive name: The texture coordinate of the picture's left edge.
    /* 0x10 */ float TexLeft;
    // Descriptive name: The texture coordinate of the picture's right edge.
    /* 0x14 */ float TexRight;
    // Descriptive name: The texture coordinate of the picture's bottom edge.
    /* 0x18 */ float TexBottom;
};

// How a picture is drawn, as bits (our names).
enum ePictureFlags {
    PICTURE_MIRRORED = 1,
    PICTURE_UPSIDE_DOWN = 2,
    PICTURE_FROM_BOTTOM = 4, // y is its bottom edge
    PICTURE_FROM_RIGHT = 8, // x is its right edge
    PICTURE_ON_SIDE = 0x10,
    PICTURE_CENTRED_X = 0x20,
    PICTURE_CENTRED_Y = 0x40,
};

// Descriptive name: Draws an overlay picture at a size.
void drawPictureSized(void* record, float x, float y, float width, float height, int flags);

// Draws a record at a place, scaled. Retail has a copy in every file that calls it: GCC doesn't inline a function that ends in
// a call.
// Descriptive name: draws a picture record at a place, scaled.
inline void drawPictureScaled(void* record, float a, float b, int arg, float c, float d)
{
    tOverlayRecord* entry = static_cast<tOverlayRecord*>(record);
    drawPictureSized(record, a, b, entry->ScaleX * c, entry->ScaleY * d, arg);
}
// Descriptive name: Draws an overlay picture as tiles.
void drawPictureTiled(void* record, float x, float y, float width, float height, int flags, float tilesX, float tilesY);

#endif
