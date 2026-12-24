#ifndef FE_FE3DANIM_H
#define FE_FE3DANIM_H

#include "bx/bxobjnode.h"
#include "ui/uidef.h"
#include "math/vector.h"

class cRenderView;
class cCameraNode;
struct tInstanceRecord;

// The front end's animation, camera and geometry things (unit `fe/fe3danim`). The class names, bases and
// the 28 or 29 vtable slots come from the RTTI; SSX 3 has no 3D front end, so the member names are placeholders.
// Every virtual an override replaces keeps the base slot's name (cFE3DThing's `unknownSlotN`). Inline functions have
// out-of-line copies in the unit; GCC writes the classes and their inline functions in the reverse of the order here.

// An animation that drives another thing. Size 0xB0. The time (0xA0) steps by the rate (0xA8) in slot 12; the
// A thing that draws a model. Size 0xB0.
class cFE3DGeometry : public cFE3DThing {
public:
    cFE3DGeometry() : Instance(0) {}
    virtual ~cFE3DGeometry() {}
    virtual void render(int value);

    // Descriptive name: Looks up the course instance to draw by its name.
    void setInstanceByName(char* name); // finds the instance of that name
    // Descriptive name: Returns the position of the instance.
    void getInstancePosition(t4Vector* out); // the instance's position

    /* 0xA0 */ tInstanceRecord* Instance; // the instance it draws
};

// A geometry thing that plays a movie; 0xB0 is the stream handle (-1 when closed). Size 0xB0 or more.
class cFE3DMovieGeometry : public cFE3DGeometry {
public:
    cFE3DMovieGeometry() : Stream(-1) {}
    virtual ~cFE3DMovieGeometry();
    virtual void render(int value);

    // Descriptive name: Opens the movie file that is played on the instance.
    void openMovie(const char* file);
    // Descriptive name: Closes the movie file.
    void closeMovie();

    /* 0xB0 */ int Stream;
};

// rate is the reciprocal of the length (0xA4) in frames.
class cFE3DAnim : public cFE3DThing {
public:
    cFE3DAnim()
        : Progress(0.0f),
          Duration(0.0f),
          Step(0.0f),
          Target(0)
    {
    }
    virtual ~cFE3DAnim() {}
    virtual void update();

    // Descriptive name: Works out the progress per frame from the duration.
    void updateStep();
    // Descriptive name: Stores the animation's duration.
    void setDuration(float value) { Duration = value; }
    // Descriptive name: Returns how far the animation is.
    float getProgress() { return Progress; }
    // Descriptive name: Stores how far the animation is.
    void setProgress(float value) { Progress = value; }
    // Descriptive name: Stores the thing that the animation moves.
    void setTarget(cFE3DThing* value) { Target = value; }

    // Descriptive name: How far the animation has got.
    /* 0xA0 */ float Progress;
    // Descriptive name: How long the animation takes.
    /* 0xA4 */ float Duration;
    /* 0xA8 */ float Step; // the progress per frame
    // Descriptive name: The thing the animation moves.
    /* 0xAC */ cFE3DThing* Target;
};

// Turns its target between two rotations. Size 0xD0.
class cFE3DAnimRotate : public cFE3DAnim {
public:
    cFE3DAnimRotate() {}
    virtual ~cFE3DAnimRotate() {}
    virtual void render(int value);
    virtual void update();

    // Descriptive name: Stores the rotations that the animation moves between.
    void setRange(const t3Vector& from, const t3Vector& to)
    {
        From = from;
        To = to;
    }

    /* 0xB0 */ t3Vector From;
    /* 0xBC */ t3Vector To;
};

// Moves its target between two positions. Size 0xD0.
class cFE3DAnimTranslate : public cFE3DAnim {
public:
    cFE3DAnimTranslate() {}
    virtual ~cFE3DAnimTranslate() {}
    virtual void render(int value);

    // Descriptive name: Stores the positions that the animation moves between.
    void setRange(const t4Vector& from, const t4Vector& to)
    {
        From = from;
        To = to;
    }

    /* 0xB0 */ t4Vector From;
    /* 0xC0 */ t4Vector To;
};

// An entry of the table of camera scripts (0x00347208). Size 0x14.
struct tFE3DCameraScriptEntry {
    /* 0x00 */ char* Name;
    /* 0x04 */ float Start;
    /* 0x08 */ float End;
    /* 0x0C */ float Speed;
    /* 0x10 */ char Reverse;
};

// The places of the character select screen: kCharacterOrder gives the rider at each.
enum tCharacterPlace {
    kCharacterPlace_Mac,
    kCharacterPlace_Kaori,
    kCharacterPlace_Psymon,
    kCharacterPlace_Brodi,
    kCharacterPlace_Eddie,
    kCharacterPlace_Elise,
    kCharacterPlace_Marisol,
    kCharacterPlace_Seeiah,
    kCharacterPlace_Luther,
    kCharacterPlace_JP,
    kCharacterPlace_Zoe,
    kCharacterPlace_Moby,
    kNumCharacterPlaces,
};

// The places of the venue select screen, in the order of kFrontEndVenueOrder (fe/fe3dscene).
enum tVenuePlace {
    kVenuePlace_Garibaldi,
    kVenuePlace_Snowdream,
    kVenuePlace_ElysiumAlps,
    kVenuePlace_Mesablanca,
    kVenuePlace_MerquryCity,
    kVenuePlace_TokyoMegaplex,
    kVenuePlace_AlohaIceJam,
    kVenuePlace_Alaska,
    kVenuePlace_Untracked,
    kVenuePlace_Pipedream,
    kNumVenuePlaces,
};

// The numbers of kFrontEndCameraScripts, after the names of their shapes. A script for each character or venue has the number of
// the first here, to which its place is added; Start and End stand still on the shape's first or last frame.
enum tFE3DCameraScript {
    kFECam_ModeSelectIntroStart = 0,
    kFECam_ModeSelectIntro = 1,
    kFECam_WorldCircuit = 2,
    kFECam_SingleEvent = 3,
    kFECam_Practice = 4,
    kFECam_SingleEventToWorldCircuit = 5,
    kFECam_SingleEventToPractice = 6,
    kFECam_WorldCircuitToSingleEvent = 7,
    kFECam_PracticeToSingleEvent = 8,
    kFECam_WorldCircuitToCharacters = 9,
    kFECam_SingleEventToCharacters = 10,
    kFECam_PracticeToCharacters = 11,
    kFECam_WorldCircuitToCharactersJP = 12,
    kFECam_SingleEventToCharactersJP = 13,
    kFECam_PracticeToCharactersJP = 14,
    kFECam_CharacterCycleRight = 15,
    kFECam_CharacterCycleLeft = 27,
    kFECam_CharacterSelectStart = 39,
    kFECam_CharacterSelect = 51,
    kFECam_CharacterSelectEnd = 63,
    kFECam_ModifyBoard = 75,
    kFECam_ModifyBoardBack = 87,
    kFECam_ModifyOutfit = 99,
    kFECam_ModifyOutfitBack = 111,
    kFECam_VenueIntro = 123,
    kFECam_VenueCycleRight = 124,
    kFECam_VenueCycleLeft = 134,
    kFECam_VenueChoose = 144,
    kNumFECam = 154,
};

// Where the front end's camera is or goes to (goToPlace; descriptive names).
enum tFE3DCameraPlace {
    kFECamPlace_Title = 1,
    kFECamPlace_ModeSelect = 2,
    kFECamPlace_WorldCircuit = 3,
    kFECamPlace_Practice = 4,
    kFECamPlace_SingleEvent = 5,
    kFECamPlace_CharacterSelect = 6,
    kFECamPlace_CharacterCycle = 7,
    kFECamPlace_CharacterSelectStart = 8,
    kFECamPlace_CharacterChosen = 9,
    kFECamPlace_CharacterModify = 10,
    kFECamPlace_VenueSelect = 11,
};

// Base of the cameras: the field of view and the near and far planes. Size 0xB0 (29 slots; slot 28 is new).
class cFE3DCamera : public cFE3DThing {
public:
    cFE3DCamera();
    virtual ~cFE3DCamera() { destroyListNode(); }
    virtual void render(int value);
    // Descriptive name: Returns the field of view.
    float getFieldOfView() { return FieldOfView; }

    // Descriptive name: Collects the course's patch groups in view and draws them.
    void drawWorld(const cRenderView* view);
    // Descriptive name: Sets the field of view.
    void setFieldOfView(float value) { FieldOfView = value; }
    // Descriptive name: Returns the distance of the near plane.
    float getNearPlane() { return NearPlane; }
    // Descriptive name: Sets the distance of the near plane.
    void setNearPlane(float value) { NearPlane = value; }
    // Descriptive name: Returns the distance of the far plane.
    float getFarPlane() { return FarPlane; }
    // Descriptive name: Sets the distance of the far plane.
    void setFarPlane(float value) { FarPlane = value; }
    // Descriptive name: Whether the camera has finished moving; the plain camera always has.
    virtual int isFinished() { return 1; }

    // Descriptive name: The field of view, in radians.
    /* 0xA0 */ float FieldOfView;
    // Descriptive name: The distance of the near plane.
    /* 0xA4 */ float NearPlane;
    // Descriptive name: The distance of the far plane.
    /* 0xA8 */ float FarPlane;
};

// A camera that plays a script. Size 0xC0.
class cFE3DCameraScripted : public cFE3DCamera {
public:
    cFE3DCameraScripted();
    virtual ~cFE3DCameraScripted() { destroyListNode(); }
    virtual void destroyListNode();
    virtual void render(int value);
    virtual void update();
    // Descriptive name: Returns the index of the current camera script.
    int getScript() { return Script; }

    // Descriptive name: Makes the camera script run 100 times faster, so it ends at once.
    void rushScript();
    // Descriptive name: Starts the camera script with the index, unless it is the current one.
    void startScript(int index);
    // Descriptive name: Whether the camera has finished moving; the plain camera always has.
    virtual int isFinished() { return Finished; }

    /* 0xB0 */ cCameraNode* Node;
    // Descriptive name: The number of the camera script.
    /* 0xB4 */ int Script;
    // Descriptive name: Whether the script has ended.
    /* 0xB8 */ int Finished;
};

// A camera that holds a scripted camera (at 0xC0) and forwards to the one it is using. Size 0x190.
class cFE3DCameraCombined : public cFE3DCamera {
public:
    cFE3DCameraCombined();
    virtual ~cFE3DCameraCombined() { destroyListNode(); }
    virtual void render(int value);
    virtual void update();
    // Descriptive name: Whether the camera has finished moving; the plain camera always has.
    virtual int isFinished();

    // Descriptive name: moves the camera to the next or previous rider.
    void moveToCharacter(char index);
    // Descriptive name: moves the camera to the rider that the select screen opens with.
    void showCharacter(char index);
    // Descriptive name: moves the camera to the rider the player has chosen.
    void showChosenCharacter(char index);
    // Descriptive name: moves the camera to the rider for their menu.
    void showCharacterToModify(char index);
    // Descriptive name: moves the camera for the choice of a board, or back.
    void moveForBoard(int back);
    // Descriptive name: moves the camera for the choice of an outfit, or back.
    void moveForBody(int back);
    // Descriptive name: moves the camera to one of the front end's places.
    int goToPlace(int value); // tFE3DCameraPlace
    // Descriptive name: moves the camera left to the venue.
    void moveToPreviousVenue(char index);
    // Descriptive name: moves the camera right to the venue.
    void moveToNextVenue(char index);
    // Descriptive name: moves the camera to the venue the player has chosen. It takes VenuePlace, not the argument.
    void showChosenVenue(char index);
    // Descriptive name: Switches to the scripted camera and starts a camera script.
    void startScript(int index);
    // Descriptive name: Whether the scripted camera is the current one.
    int isScripted() { return Current == &Scripted; }
    // Descriptive name: Makes the scripted camera's script end at once.
    void rushScript() { Scripted.rushScript(); }
    // Descriptive name: Returns the place of the venue the camera is at.
    char getVenuePlace() { return VenuePlace; }

    /* 0xB0 */ cFE3DCamera* Current;
    /* 0xC0 */ cFE3DCameraScripted Scripted;
    /* 0x180 */ int Place; // a tFE3DCameraPlace
    /* 0x184 */ char CharacterPlace; // a tCharacterPlace
    /* 0x185 */ char VenuePlace; // a tVenuePlace
};

#endif /* FE_FE3DANIM_H */
