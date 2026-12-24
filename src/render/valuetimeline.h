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

// Descriptive name.
#define TRAIL_LENGTH 7

// Descriptive name: the trail behind a rider, a ring of the last seven places.
struct tBoarderRenderRecord {
    tBoarderRenderRecord()
    {
        Count = 0;
        NextSlot = 0;
    }
    void clear()
    {
        Count = 0;
        NextSlot = 0;
    }
    // Descriptive name: draws the trail as two strips.
    void draw(tBoarderRenderMatrix* newest);
    bool isDrawable() const { return Count >= 2; } // descriptive name
    tBoarderRenderMatrix* next() { return &Matrices[NextSlot]; }
    void add()
    {
        NextSlot = (NextSlot + 1) % TRAIL_LENGTH;
        if (Count < TRAIL_LENGTH) {
            Count++;
        }
    }
    void remove()
    {
        if (Count > 0) {
            Count--;
        }
    }

    /* 0x000 */ tBoarderRenderMatrix Matrices[TRAIL_LENGTH];
    /* 0x1C0 */ int NextSlot; // the slot the next matrix goes to
    /* 0x1C4 */ int Count; // the number of matrices in use
    /* 0x1C8 */ tBoarderRenderVector Colour; // alpha first
    /* 0x1D8 */ char Unknown1D8[8];
};

// How a value changes over time (our names).
enum eValueTimelineType {
    TIMELINE_UP = 0,
    TIMELINE_DOWN = 1,
    TIMELINE_WAVE = 2, // a sine wave
    TIMELINE_LINE = 3, // from one value to the other, then stays
};

// Descriptive name: one value that changes over time.
class cValueTimeline {
public:
    cValueTimeline();
    ~cValueTimeline();
    // Descriptive name: Advances the counter and tells whether it has reached its end.
    bool update();
    // Descriptive name: Returns the counter's current value.
    float getValue();

    /* 0x00 */ int Id; // -1 when free
    /* 0x04 */ int Start; // the step it starts in
    /* 0x08 */ int Frames; // how often it has been stepped
    /* 0x0C */ int End; // the count it ends at; in thousandths, the second value of the wave and the line
    /* 0x10 */ float Rate; // the frames for one count when above 1, otherwise the counts for a frame are 1 / Rate
    /* 0x14 */ int Count;
    /* 0x18 */ int Base; // the first value, in thousandths for the wave and the line
    /* 0x1C */ eValueTimelineType Type;
};

// Descriptive name.
#define MAX_VALUE_TIMELINES 20

// Descriptive name: values that change over time in steps. A step starts its values and is over when all of them are.
class cValueSequence {
public:
    cValueSequence();
    ~cValueSequence();
    // Descriptive name: Adds a record.
    void addRecord(int id, int start, int rate, int type, int base, int end);
    // Descriptive name: updates the records of the present step.
    void update();
    // Descriptive name: Empties the records.
    void reset();
    // Descriptive name: goes on to the next step once every record of this one is over.
    void advanceStep();
    // Descriptive name: Returns the count of the record with this id.
    int getCount(int id); // 0 if there is none
    // Descriptive name: Returns the value of the record with this id.
    float getValue(int id); // 0 if there is none

    /* 0x000 */ int Step;
    /* 0x004 */ int NumActive; // the records of this step that are not over
    /* 0x008 */ int NumRecords;
    /* 0x00C */ int Finished;
    /* 0x010 */ int LastStep;
    /* 0x014 */ cValueTimeline Records[MAX_VALUE_TIMELINES];
};

#endif /* RENDER_VALUETIMELINE_H */
