#ifndef MAIN_GAMERENDER_H
#define MAIN_GAMERENDER_H

class cCourseData;
class cLensFXObjNode;
struct tInstanceRecord;
struct tLightMats;
struct t4Matrix;

// Draws an instance with a transform and lights of the caller's.
void renderInstance(cCourseData* courseData, tInstanceRecord* inst, const t4Matrix* transform, tLightMats* lights);

// Descriptive name: gives the lens effects the lights in view that have a halo.
void addHalos(cCourseData* courseData, cLensFXObjNode* node);

#endif /* MAIN_GAMERENDER_H */
