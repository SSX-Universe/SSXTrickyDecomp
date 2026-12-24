#ifndef WORLD_COURSEDATA_H
#define WORLD_COURSEDATA_H

class cAIUnknownRefMan;
class cCourseData;

// The functions of world/coursedata; the class cCourseData is in object/objunknown346488.h.

// Descriptive name: the extension of the course's polygon model files.
extern const char kPolyModelExtension[];

// Loads a course, or with -1 the front end's scene.
// Descriptive name: Loads a course's files.
void loadCourse(cCourseData* obj, int course);

// Frees the course; keepPaths is set for the front end's scene, which has neither paths nor sounds.
// Descriptive name: Frees what loadCourse loaded, on request without the paths.
void freeCourse(cCourseData* obj, int arg);

// Loads every image of a shape file as a texture, and hands back the table from its index to the texture.
int loadShapeTextures(cAIUnknownRefMan* man, const char* name, int** textures);

// Descriptive name: Returns a patch by its group, node and number, 0 for group 0xFFFF.
void* getGroupPatch(cAIUnknownRefMan* man, int group, int node, int patch);

#endif /* WORLD_COURSEDATA_H */
