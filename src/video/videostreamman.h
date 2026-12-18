#ifndef VIDEO_VIDEOSTREAMMAN_H
#define VIDEO_VIDEOSTREAMMAN_H

// The movie manager (retail's RTTI name), in _Unknown/tu_001FF6F0. Only what decompiled code uses is declared.
class cVideoStreamMan {
public:
    // Opens a movie file; returns its slot (the meaning of the four numbers is not known).
    int OpenFile(const char* path, int Unknown1, int Unknown2, int Unknown3, int Unknown4);
    // Gives a slot's movie up; stops it when nothing else holds it. Returns the count left (unnamed).
    int func_00200098(int slot);
    // The graphics memory a slot's movie draws from (unnamed; 0 when the slot is not in use).
    int func_002001C8(int slot);
};

#endif /* VIDEO_VIDEOSTREAMMAN_H */
