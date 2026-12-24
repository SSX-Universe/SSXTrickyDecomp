#ifndef RENDER_PS2SCREENTINT_H
#define RENDER_PS2SCREENTINT_H

struct tARGB;

// What render/ps2screentint gives other files.

// drawPictureTiled (ui/overlayrecord.h) with a colour for each corner of the rectangle; the tiles' corners get
// colours in between.
// Descriptive name: Draws an overlay picture as tiles with a colour for each corner.
void drawPictureTiled(void* record, float x, float y, float width, float height, int flags, const tARGB& corner0,
                   const tARGB& corner1, const tARGB& corner2, const tARGB& corner3, float tilesX, float tilesY);

#endif /* RENDER_PS2SCREENTINT_H */
