#ifndef WORLD_COURSEDATA_H
#define WORLD_COURSEDATA_H

class cCourseRefMan;
class cCourseData;

// The functions of world/coursedata; the class cCourseData is in object/objunknown346488.h.

// Descriptive name: the extension of the course's polygon model files.
extern const char kPolyModelExtension[];

// Descriptive name: loads the files of a course, or with -1 those of the front end's scene.
void loadCourse(cCourseData* obj, int course);

// Descriptive name: frees what loadCourse loaded. keepPaths is set for the front end's scene, which has neither paths nor
// sounds.
void freeCourse(cCourseData* obj, int keepPaths);

// Descriptive name: loads every image of a shape file as a texture, and hands back the table from its index to the texture.
int loadShapeTextures(cCourseRefMan* man, const char* name, int** textures);

// Descriptive name: Returns a patch by its group, node and number, 0 for group 0xFFFF.
tPatchRecord* getGroupPatch(cCourseRefMan* man, int group, int node, int patch);

#endif /* WORLD_COURSEDATA_H */
