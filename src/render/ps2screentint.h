#ifndef RENDER_PS2SCREENTINT_H
#define RENDER_PS2SCREENTINT_H

struct tVec4F;

// What render/ps2screentint gives other files.

// drawPictureTiled (ui/overlayrecord.h) with a colour for each corner of the rectangle; the tiles' corners get colours in between.
// Descriptive name: Draws an overlay picture as tiles with a colour for each corner.
void drawPictureTiled(void* record, float x, float y, float width, float height, int flags, const tVec4F& corner0,
                   const tVec4F& corner1, const tVec4F& corner2, const tVec4F& corner3, float tilesX, float tilesY);

#endif /* RENDER_PS2SCREENTINT_H */
