#ifndef MAIN_GAMERENDER_H
#define MAIN_GAMERENDER_H

class cCourseData;
class cLensFXObjNode;
struct tInstanceRecord;
struct tLightMats;
struct t4Matrix;

// What main/gamerender gives other files.

// Draws an instance with a transform and lights of the caller's.
void renderInstance(cCourseData* table, tInstanceRecord* inst, const t4Matrix* transform, tLightMats* lights);

// Gives the lens effects the lights in view that have a halo.
// Descriptive name: Adds the halos of the lights.
void addHalos(cCourseData* obj, cLensFXObjNode* node);

#endif /* MAIN_GAMERENDER_H */
