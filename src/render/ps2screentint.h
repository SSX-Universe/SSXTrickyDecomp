#ifndef RENDER_PS2SCREENTINT_H
#define RENDER_PS2SCREENTINT_H

struct tARGB;

// What render/ps2screentint gives other files.

// drawPictureTiled (ui/overlayrecord.h) with a colour for each corner of the rectangle; the tiles' corners get
// colours in between.
// Descriptive name: Draws an overlay picture as tiles with a colour for each corner.
void drawPictureTiled(void* picture, float x, float y, float width, float height, int flags, const tARGB& topLeftColour,
                      const tARGB& topRightColour, const tARGB& bottomLeftColour, const tARGB& bottomRightColour,
                      float tilesX, float tilesY);

#endif /* RENDER_PS2SCREENTINT_H */
