// Descriptive file name (the real one isn't known).
#ifndef RENDER_RECT_H
#define RENDER_RECT_H

// Apart from util/menu.h: main/loadscreens draws with render/unknown337fe8.h, which needs this, and doesn't have cErrorMenu's type name.

// In pixels. SSX 3 made these floats; Tricky's code compares and copies them as ints.
struct tRect {
    tRect() {}
    tRect(int x, int y, int w, int h)
    {
        X = x;
        Y = y;
        W = w;
        H = h;
    }
    tRect(const tRect& r)
    {
        X = r.X;
        Y = r.Y;
        W = r.W;
        H = r.H;
    }

    int X;
    int Y;
    int W;
    int H;
};

#endif /* RENDER_RECT_H */
