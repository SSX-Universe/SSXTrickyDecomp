#ifndef AI_BOARDERGROUND_H
#define AI_BOARDERGROUND_H

#include "math/vector.h"

// What ai/boarderground gives other files.

// The way up of a surface along direction; other when direction is vertical.
t4Vector getDownHill(const t4Vector& normal, const t4Vector& other);

#endif /* AI_BOARDERGROUND_H */
