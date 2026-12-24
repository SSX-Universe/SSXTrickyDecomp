#ifndef AI_BOARDSPRAY_H
#define AI_BOARDSPRAY_H

// Descriptive file name: the rider's effects object, whose allocation is called "BoardSpray" (ai/boarderrender),
// and its parts (ai/boarderrender).

#include "ai/boarderhandler.h"
#include "ai/ai.h"
#include "math/vector.h"
#include "math/vector2.h"
#include "render/bxps2tex.h"
#include "render/particle.h"

class cBoarder;
class cBoarderHandler;

// The parts of the rider's effects object below. Unnamed; each is called after its offset in the object.
// One particle of the first ring (unnamed). Size 0x70.
struct tBoardSprayParticle0 {
    // Descriptive name: the size at its age, growing to Unknown64 at the end of its life, but at least Unknown60.
    float getSize()
    {
        float size = Unknown64 / Unknown5C * Unknown00;
        if (size < Unknown60) {
            return Unknown60;
        }
        return size;
    }

    /* 0x00 */ float Unknown00; // its age
    /* 0x04 */ t2Vector Unknown04[2]; // the texture corners
    /* 0x14 */ char Unknown14[0xC];
    /* 0x20 */ t4Vector Unknown20; // where it started
    /* 0x30 */ t4Vector Unknown30; // its velocity
    /* 0x40 */ int Unknown40; // the texture, from 24 on
    /* 0x44 */ float Unknown44; // the most opaque it gets
    /* 0x48 */ tBoarderRenderVector Unknown48; // the colour, alpha first
    /* 0x58 */ float Unknown58; // the age it has faded in at
    /* 0x5C */ float Unknown5C; // the age it ends at
    /* 0x60 */ float Unknown60; // its smallest size
    /* 0x64 */ float Unknown64; // its size at the end
    /* 0x68 */ char Unknown68[8];
};

class cAIUnknown3E0Part0 {
public:
    cAIUnknown3E0Part0();
    ~cAIUnknown3E0Part0();
    // Descriptive name: forgets all particles.
    void reset(); // empties the ring
    // Descriptive name: ages the particles and adds one where the board has moved far enough.
    void update(cBoarder* boarder);
    // Descriptive name: draws the particles.
    void render();

    /* 0x0000 */ t4Vector Unknown0000; // where the last particle was made
    /* 0x0010 */ tBoardSprayParticle0 Unknown0010[64];
    /* 0x1C10 */ int Unknown1C10; // the particles in use
    /* 0x1C14 */ int Unknown1C14; // the oldest one
    /* 0x1C18 */ char Unknown1C18[8];
};

// One particle of the second ring (unnamed). Size 0xA0.
struct tBoardSprayParticle1C20 {
    /* 0x00 */ t4Vector Unknown00[4]; // the points across the trail
    /* 0x40 */ t4Vector Unknown40[4]; // their velocities
    /* 0x80 */ tBoarderRenderVector Unknown80; // the colour, alpha first
    /* 0x90 */ float Unknown90; // where its texture is along the trail
    /* 0x94 */ float Unknown94; // its age
    /* 0x98 */ char Unknown98[4];
    /* 0x9C */ bool Unknown9C; // the trail stops here
};

class cAIUnknown3E0Part1C20 {
public:
    cAIUnknown3E0Part1C20();
    // Descriptive name: forgets the trail.
    void reset(); // empties the ring
    // Descriptive name: moves the trail's particles and adds to it while he carves through the snow.
    void update(cBoarder* boarder);
    // Descriptive name: draws the trail.
    void render();
    // Adds a particle of about this colour; the trail stops at it when isEnd is set.
    // Descriptive name: adds a particle of about this colour at the start of the trail.
    void addParticle(const tBoarderRenderVector& colour, bool isEnd);
    // Lays out the points and velocities of the next particle.
    // Descriptive name: sets the place, the speed and the opacity of the trail's newest particle.
    void placeNewest(const t4Vector& position, const t4Vector& across, const t4Vector& direction,
                       const t4Vector& velocity, float width, float alpha);

    /* 0x0000 */ bool Unknown0000; // whether the trail is being made
    /* 0x0004 */ int Unknown0004;
    /* 0x0008 */ char Unknown0008[8];
    /* 0x0010 */ t4Vector Unknown0010; // where the last particle was added
    /* 0x0020 */ t4Vector Unknown0020;
    /* 0x0030 */ float Unknown0030; // wanders between -0.3 and 0.3
    /* 0x0034 */ float Unknown0034; // the trail's width
    /* 0x0038 */ float Unknown0038; // and its strength
    /* 0x003C */ char Unknown003C[4];
    /* 0x0040 */ t4Vector Unknown0040; // the way the spray goes
    /* 0x0050 */ int Unknown0050;
    /* 0x0054 */ int Unknown0054;
    /* 0x0058 */ char Unknown0058[8];
    /* 0x0060 */ tBoardSprayParticle1C20 Unknown0060[75];
};

// Descriptive name: how a particle is blended (the number goes to SetBlendMode). Retail's store of it doesn't alias the
// ints beside it, so it is an enum.
enum tBoardSprayBlend { tBoardSprayBlend_0, tBoardSprayBlend_5 = 5 };

// One particle of the third ring (unnamed). Size 0x150.
struct tBoardSprayParticle4B60 {
    tBoardSprayParticle4B60() {}

    /* 0x000 */ tParticleEmitter Unknown000; // drawn while it has particles
    /* 0x140 */ int Unknown140;              // the texture
    /* 0x144 */ tBoardSprayBlend Unknown144; // for SetBlendMode
    /* 0x148 */ char Unknown148[8];
};

class cAIUnknown3E0Part4B60 {
public:
    cAIUnknown3E0Part4B60();
    // Descriptive name: forgets all emitters.
    void reset(); // empties the ring
    // Descriptive name: steps the emitters and starts a new one behind the board, by the ground he is on.
    void update(cBoarder* boarder);
    // Descriptive name: draws the emitters.
    void render();

    /* 0x0000 */ int Unknown0000;
    /* 0x0004 */ int Unknown0004;
    /* 0x0008 */ bool Unknown0008;
    /* 0x000C */ float Unknown000C; // the particles a second thrown in the air
    /* 0x0010 */ t4Vector Unknown0010; // where the last sparks were thrown from
    /* 0x0020 */ bool Unknown0020;      // set while sparks are being thrown
    /* 0x0024 */ tBoarderRenderVector Unknown0024; // the colour, alpha first
    /* 0x0034 */ char Unknown0034[0xC];
    /* 0x0040 */ tBoardSprayParticle4B60 Unknown0040[40];
};

// A record of the trail (unnamed): the two edges of the board. Size 0x40.
// The rider's surface type; retail's stores of it don't alias the ints beside it, so it is an enum.
enum tAIUnknownSurface { tAIUnknownSurface_0, tAIUnknownSurface_19 = 19 };

// Descriptive name: A record of the board's trail: its two edges.
struct tBoardTrailRecord {
    tBoardTrailRecord() {}

    /* 0x00 */ t4Vector Left;
    /* 0x10 */ t4Vector Right;
    /* 0x20 */ float Unknown20; // the left edge's share of the light
    /* 0x24 */ float Unknown24; // the right edge's
    /* 0x28 */ float Unknown28; // fades the record in and out
    /* 0x2C */ float LeftAlpha;
    /* 0x30 */ float RightAlpha;
    /* 0x34 */ tAIUnknownSurface Unknown34; // the rider's Unknown290
    /* 0x38 */ bool IsEnd; // the strip stops here
    /* 0x3C */ float Width; // of the texture
};

// The trail: a ring of up to 100 records.
// Descriptive name: The trail the board leaves in the snow.
class cBoardTrailRing {
public:
    // Descriptive name: fades the oldest records.
    void fadeEnd(int count)
    {
        if (count > 0) {
            int index = NextRecord - NumRecords + count;
            for (int i = 0; i < count; i++, index--) {
                if (index < 0) {
                    index += 100;
                }
                Records[index].Unknown28 -= 0.1f;
                if (Records[index].Unknown28 < 0.0f) {
                    Records[index].Unknown28 = 0.0f;
                }
                Records[index].LeftAlpha = Records[index].Unknown20 * Records[index].Unknown28;
                Records[index].RightAlpha = Records[index].Unknown24 * Records[index].Unknown28;
            }
        }
    }
    cBoardTrailRing();
    // Descriptive name: forgets the trail of the board.
    void reset();
    // Descriptive name: how much light the rider gets from a direction.
    float getLight(cBoarderHandler* handler, const t4Vector& direction);
    // Descriptive name: makes the trail of the board, a new record when he has moved or turned far enough.
    void update(cBoarder* boarder);
    // Descriptive name: draws both sides of the trail.
    void render();
    // Descriptive name: draws one side of the trail as strips.
    void renderSide(int side);

    /* 0x0000 */ tBoardTrailRecord Current;
    /* 0x0040 */ tBoardTrailRecord Records[100];
    // Descriptive name: The next record to write.
    /* 0x1940 */ int NextRecord; // the next record to write
    // Descriptive name: The number of records in use.
    /* 0x1944 */ int NumRecords; // the number of records in use
    // Descriptive name: Goes up to 1 while the trail is made.
    /* 0x1948 */ float TrailFade; // goes up to 1 while the trail is made
    // Descriptive name: The side the light is on, -1 to 1.
    /* 0x194C */ float LightSide; // the side the light is on, from -1 to 1
    // Descriptive name: Whether the current record is drawn.
    /* 0x1950 */ bool RecordDrawn; // whether the current record is drawn
    /* 0x1954 */ char Unknown1954[0xC];
    // Descriptive name: Where the last record was made.
    /* 0x1960 */ t4Vector LastPosition; // where the last record was made
    // Descriptive name: The direction of travel at the last record.
    /* 0x1970 */ t4Vector LastDirection; // the direction of travel then
    // Descriptive name: The trail's width at the last record.
    /* 0x1980 */ float LastWidth; // the trail's width then
    /* 0x1984 */ char Unknown1984[0xC];
};

// A strip of 25 points along each of the board's edges, five of them (unnamed). Size 0x3C0.
struct tBoardSprayStrip {
    tBoardSprayStrip() {}

    /* 0x000 */ t4Vector Unknown000[25]; // where the points started, from Unknown320
    /* 0x190 */ t4Vector Unknown190[25]; // their velocities
    /* 0x320 */ t4Vector Unknown320;
    /* 0x330 */ t4Vector Unknown330; // the velocity of the whole strip
    /* 0x340 */ float Unknown340[25]; // the alpha of each point
    /* 0x3A4 */ tBoarderRenderVector Unknown3A4; // the colour, alpha first
    /* 0x3B4 */ int Unknown3B4; // the points in use
    /* 0x3B8 */ float Unknown3B8; // the strip's age
    /* 0x3BC */ float Unknown3BC; // the age it ends at
};

// The object at 0x970 of the fifth part, named after its place in the effects object. Size 0x12E0.
class cAIUnknown3E0PartA320 {
public:
    cAIUnknown3E0PartA320();
    // Descriptive name: forgets all strips.
    void reset(); // empties it
    // Descriptive name: lays a strip where the rider is, when he has moved far enough.
    void addTrail(cBoarder* boarder, const t4Vector& position, const t4Vector& a, const t4Vector& b);
    // Descriptive name: draws every strip that is alive and in view.
    void render();
    // Descriptive name: throws up a strip from a landing, by the speed of it.
    void addLanding(cBoarder* boarder, float amount);
    // Two shapes of a strip: an arch and a fan.
    // Descriptive name: shapes a strip as an arch of uneven radius, leaning along the velocity.
    void shapeArch(tBoardSprayStrip& strip, float size, const t4Vector& lean, const t4Vector& side, const t4Vector& up,
                       float jitter, float alpha, float along);
    // Descriptive name: shapes a strip as a fan that tapers to its two ends.
    void shapeFan(tBoardSprayStrip& strip, float size, const t4Vector& lean, const t4Vector& side, const t4Vector& up,
                       const t4Vector& across, float width, float alpha, float along);
    // Where a point of a strip is, a time after the strip's age.
    // Descriptive name: where a point of a strip is at its age, for a share of its flight.
    t4Vector getPoint(const tBoardSprayStrip* strip, int index, float time);
    // Descriptive name: throws up a strip when the rider digs an edge in, and moves the old ones.
    void update(cBoarder* boarder);

    // Descriptive name: Where the last strip was laid.
    /* 0x0000 */ t4Vector LastPosition; // where the last strip was laid
    /* 0x0010 */ float Unknown0010;
    // Descriptive name: The time to the next strip.
    /* 0x0014 */ float NextStripTime; // the time to the next strip
    // Descriptive name: The strips in use.
    /* 0x0018 */ int NumStrips;   // the strips in use
    // Descriptive name: The newest strip.
    /* 0x001C */ int NewestStrip;   // the newest one
    /* 0x0020 */ tBoardSprayStrip Unknown0020[5];
};

// One particle of the fifth ring (unnamed). Size 0x50.
struct tBoardSprayParticle99B0 {
    /* 0x00 */ t4Vector Unknown00; // where it started
    /* 0x10 */ t4Vector Unknown10; // its velocity
    /* 0x20 */ tBoarderRenderVector Unknown20; // the colour, alpha first
    /* 0x30 */ t2Vector Unknown30[2]; // the texture corners
    /* 0x40 */ float Unknown40;       // its age
    /* 0x44 */ int Unknown44;         // the texture, from 24 on
    /* 0x48 */ float Unknown48;       // the most opaque it gets
    /* 0x4C */ char Unknown4C[4];
};

class cAIUnknown3E0Part99B0 {
public:
    cAIUnknown3E0Part99B0();
    // Descriptive name: forgets all particles and strips.
    void reset(); // empties it
    // Descriptive name: adds a strip and a particle where the rider is.
    void addTrail(cBoarder* boarder, const t4Vector& position, const t4Vector& a, const t4Vector& b);
    // Descriptive name: throws up spray around the board, more of it the harder the landing.
    void addLanding(cBoarder* boarder, float speed);
    // Descriptive name: throws up spray while the rider digs an edge in, and moves the old particles.
    void update(cBoarder* boarder);
    // Descriptive name: draws the landing marks and the particles.
    void render();
    // Descriptive name: adds one particle in the light's colour, moving over the surface.
    void addParticle(const tBoarderRenderVector& colour, const t4Vector& position, const t4Vector& a,
                       const t4Vector& b, float amount);

    /* 0x0000 */ tBoardSprayParticle99B0 Unknown0000[30];
    /* 0x0960 */ int Unknown0960;
    /* 0x0964 */ int Unknown0964;
    /* 0x0968 */ float Unknown0968;
    /* 0x096C */ float Unknown096C;
    /* 0x0970 */ cAIUnknown3E0PartA320 Unknown0970;
};

// One particle of the sixth ring (unnamed). Size 0x34.
struct tBoardSprayParticleB600 {
    // Descriptive name: the size at its age, growing to Unknown30 at the end of its life, but at least Unknown2C.
    float getSize()
    {
        float size = Unknown30 / Unknown28 * Unknown00;
        if (size < Unknown2C) {
            return Unknown2C;
        }
        return size;
    }

    /* 0x00 */ float Unknown00; // its age
    /* 0x04 */ t2Vector Unknown04[2]; // the texture corners
    /* 0x14 */ float Unknown14; // how far along Unknown10 of the ring it starts
    /* 0x18 */ float Unknown18; // and along Unknown20
    /* 0x1C */ int Unknown1C; // the texture, from 24 on
    /* 0x20 */ float Unknown20; // the most opaque it gets
    /* 0x24 */ float Unknown24; // the age it has faded in at
    /* 0x28 */ float Unknown28; // the age it ends at
    /* 0x2C */ float Unknown2C; // its smallest size
    /* 0x30 */ float Unknown30; // its size at the end
};

class cAIUnknown3E0PartB600 {
public:
    cAIUnknown3E0PartB600();
    ~cAIUnknown3E0PartB600();
    // Descriptive name: forgets all particles.
    void reset(); // empties the ring
    // Descriptive name: ages the particles and adds some along the board on powder, more the faster he goes.
    void update(cBoarder* boarder);
    // Descriptive name: draws the particles.
    void render();

    /* 0x0000 */ t4Vector Unknown0000; // where the particles come from
    /* 0x0010 */ t4Vector Unknown0010;
    /* 0x0020 */ t4Vector Unknown0020;
    /* 0x0030 */ t4Vector Unknown0030;
    /* 0x0040 */ tBoarderRenderVector Unknown0040; // the colour, alpha first
    /* 0x0050 */ tBoardSprayParticleB600 Unknown0050[64];
    /* 0x0D50 */ int Unknown0D50; // the particles in use
    /* 0x0D54 */ int Unknown0D54; // the oldest one
    /* 0x0D58 */ char Unknown0D58[8];
};

// The effects object at 0x3E0 of cBoarderRender (its allocation is called "BoardSpray"). Size 0xC360.
class cBoardSpray {
public:
    // Descriptive name: updates all sprays and trails of the rider.
    void update(cBoarder* boarder);
    // Descriptive name: draws all sprays and trails of the rider.
    void render();
    // Descriptive name: forgets all sprays and trails of the rider.
    void reset();
    // Descriptive name: hands a trail to the landing spray.
    void addTrail(cBoarder* boarder, const t4Vector& position, const t4Vector& a, const t4Vector& b);
    // Descriptive name: hands a landing to the spray.
    void addLanding(cBoarder* boarder, float speed);

    /* 0x0000 */ cAIUnknown3E0Part0 Unknown0000;
    /* 0x1C20 */ cAIUnknown3E0Part1C20 Unknown1C20;
    /* 0x4B60 */ cAIUnknown3E0Part4B60 Unknown4B60;
    /* 0x8020 */ cBoardTrailRing Unknown8020;
    /* 0x99B0 */ cAIUnknown3E0Part99B0 Unknown99B0;
    /* 0xB600 */ cAIUnknown3E0PartB600 UnknownB600;
};

#endif /* AI_BOARDSPRAY_H */
