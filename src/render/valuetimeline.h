#ifndef RENDER_VALUETIMELINE_H
#define RENDER_VALUETIMELINE_H

#include "math/vector.h"
#include "render/graphicstypes.h"

// A colour or another group of four floats (descriptive name).
struct tBoarderRenderVector {
    tBoarderRenderVector() {}
    tBoarderRenderVector(float x, float y, float z, float w)
    {
        Values[0] = x;
        Values[1] = y;
        Values[2] = z;
        Values[3] = w;
    }
    // A colour, alpha first.
    tBoarderRenderVector(float alpha, const tRGB& colour)
    {
        Values[0] = alpha;
        Values[1] = colour.R;
        Values[2] = colour.G;
        Values[3] = colour.B;
    }
    tBoarderRenderVector& operator+=(const tBoarderRenderVector& v)
    {
        Values[0] += v.Values[0];
        Values[1] += v.Values[1];
        Values[2] += v.Values[2];
        Values[3] += v.Values[3];
        return *this;
    }

    /* 0x00 */ float Values[4];
};

// Descriptive name: a matrix kept as four vectors.
struct tBoarderRenderMatrix {
    /* 0x00 */ t4Vector Row0;
    /* 0x10 */ t4Vector Row1;
    /* 0x20 */ t4Vector Row2;
    /* 0x30 */ t4Vector Row3;
};

// The rings of up to seven matrices at 0x20 and 0x200 of the rider's drawing side. Size 0x1E0.
// descriptive name
struct tBoarderRenderRecord {
    tBoarderRenderRecord()
    {
        Unknown1C4 = 0;
        Unknown1C0 = 0;
    }
    void clear()
    {
        Unknown1C4 = 0;
        Unknown1C0 = 0;
    }
    // Descriptive name: draws the trail as two strips.
    void draw(tBoarderRenderMatrix* newest); // draws it
    bool isDrawable() const { return Unknown1C4 >= 2; } // descriptive name
    tBoarderRenderMatrix* next() { return &Matrices[Unknown1C0]; }
    void add()
    {
        Unknown1C0 = (Unknown1C0 + 1) % 7;
        if (Unknown1C4 < 7) {
            Unknown1C4++;
        }
    }
    void remove()
    {
        if (Unknown1C4 > 0) {
            Unknown1C4--;
        }
    }

    /* 0x000 */ tBoarderRenderMatrix Matrices[7];
    /* 0x1C0 */ int Unknown1C0; // the slot the next matrix goes to
    /* 0x1C4 */ int Unknown1C4; // the number of matrices in use
    /* 0x1C8 */ tBoarderRenderVector Unknown1C8; // the colour, alpha first
    /* 0x1D8 */ char Unknown1D8[8];
};

// Embedded objects the loading screens construct with out-of-line constructors (no RTTI, no other evidence of
// their names; named after the address of their constructor).
// How a record of the object below turns its count into a value (descriptive names).
// Descriptive name: How a value changes over time.
enum eValueTimelineType {
    RECORDTYPE_UP = 0,
    RECORDTYPE_DOWN = 1,
    RECORDTYPE_WAVE = 2, // a sine wave
    RECORDTYPE_LINE = 3, // from one value to the other, then stays
};

// One value that changes over time (named after the address of its constructor). Size 0x20.
// Descriptive name: One value that changes over time.
class cValueTimeline {
public:
    cValueTimeline();
    ~cValueTimeline();
    // Descriptive name: Advances the counter and tells whether it has reached its end.
    bool update(); // steps it; true once its count has reached the end
    // Descriptive name: Returns the counter's current value.
    float getValue(); // its value

    /* 0x00 */ int Id; // -1 when free
    /* 0x04 */ int Start; // the step it starts in
    /* 0x08 */ int Frames; // how often it has been stepped
    /* 0x0C */ int End; // the count it ends at; in thousandths, the second value of the wave and the line
    /* 0x10 */ float Rate; // the frames for one count when above 1, otherwise the counts for a frame are 1 / Rate
    /* 0x14 */ int Count;
    /* 0x18 */ int Base; // the first value, in thousandths for the wave and the line
    /* 0x1C */ eValueTimelineType Type;
};

// Size 0x294: an object that takes its parameters in six ints (addRecord) and is stepped each frame.
class cUnknown1F10C0 {
public:
    cUnknown1F10C0();
    ~cUnknown1F10C0();
    // Descriptive name: Adds a record.
    void addRecord(int a, int b, int c, int d, int e, int f);
    // Descriptive name: updates the records of the present step.
    void update(); // update
    // Descriptive name: Empties the records.
    void reset(); // removes every record
    // Descriptive name: goes on to the next step once every record of this one is over.
    void advanceStep(); // goes to the next step once every record of this one is over
    // Descriptive name: Returns the count of the record with this id.
    int getCount(int id); // the word at 0x14 of the record with that id, 0 if there is none
    // Descriptive name: Returns the value of the record with this id.
    float getValue(int id); // the value of the record with that id, 0 if there is none

    /* 0x000 */ int Step;
    /* 0x004 */ int NumActive; // the records of this step that are not over
    /* 0x008 */ int NumRecords;
    /* 0x00C */ int Finished;
    /* 0x010 */ int LastStep;
    /* 0x014 */ cValueTimeline Records[20];
};

#endif /* RENDER_VALUETIMELINE_H */
