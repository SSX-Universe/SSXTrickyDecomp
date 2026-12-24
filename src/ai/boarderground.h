#ifndef AI_BOARDERGROUND_H
#define AI_BOARDERGROUND_H

#include "math/vector.h"

// What ai/boarderground gives other files.

// The way down a slope with this normal; other where the ground is level.
t4Vector getDownHill(const t4Vector& normal, const t4Vector& other);

#endif /* AI_BOARDERGROUND_H */
