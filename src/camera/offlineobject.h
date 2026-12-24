#ifndef CAMERA_OFFLINEOBJECT_H
#define CAMERA_OFFLINEOBJECT_H

// What the camera code reads from the camera files (RTTI name; type-info function 0x16DCE8, vtable 0x37F350).
class cOfflineObject {
public:
    virtual ~cOfflineObject() {}
    // The record with this name and kind of the first camera file that has it; the second adds a suffix to the name.
    // Descriptive name: finds a record by name in the three camera files.
    void* find(const char* name, int kind);
    // Descriptive name: finds a record by name and node in the three camera files, or by its name alone.
    void* findOfNode(const char* name, const char* suffix, int kind);
};

#endif /* CAMERA_OFFLINEOBJECT_H */
