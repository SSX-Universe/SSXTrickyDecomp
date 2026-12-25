// Descriptive file name.
#ifndef UI_MENUDRAWING_H
#define UI_MENUDRAWING_H

#include "render/graphicstypes.h"

// Descriptive names: the colours that the menus draw with most. Yellow marks titles and what is selected.
#define COLOUR_WHITE tARGB(1.0f, 1.0f, 1.0f, 1.0f)
#define COLOUR_BLACK tARGB(1.0f, 0.0f, 0.0f, 0.0f)
#define COLOUR_YELLOW tARGB(1.0f, 0.953f, 0.729f, 0.106f)
#define COLOUR_RED tARGB(1.0f, 1.0f, 0.0f, 0.0f)
#define COLOUR_GREEN tARGB(1.0f, 0.0f, 1.0f, 0.0f)

// Descriptive names: where drawMenu puts the lines of a menu, as bits. Without a bit for x or y that is their left or
// top edge.
enum tMenuAlign {
    MENU_UP_TO_X = 0x1, // x is the right edge
    MENU_UP_TO_Y = 0x2, // y is the bottom edge
    MENU_CENTRED_X = 0x4,
    MENU_CENTRED_Y = 0x8
};

// Descriptive names: flags of drawWrappedText.
enum tWrappedTextFlags {
    WRAPPED_CENTRE_SHORT = 0x1, // a text that fits in one line is centred on x too
    WRAPPED_UP_TO_Y = 0x2 // y is the bottom of the text
};

#endif /* UI_MENUDRAWING_H */
