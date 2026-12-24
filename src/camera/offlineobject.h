#ifndef CAMERA_OFFLINEOBJECT_H
#define CAMERA_OFFLINEOBJECT_H

// What the camera code reads from the camera files.
class cOfflineObject {
public:
    virtual ~cOfflineObject() {}
    // Descriptive name: finds a record by name in the first of the three camera files that has it.
    void* find(const char* name, int kind);
    // Descriptive name: finds a record by name and node in the three camera files, or by its name alone.
    void* findOfNode(const char* name, const char* suffix, int kind);
};

#endif /* CAMERA_OFFLINEOBJECT_H */
