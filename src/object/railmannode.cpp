#include "common.h"
#include "object/railmannode.h"
#include "string.h"
#include "ai/aiworld.h"
#include "realmem.h"

INCLUDE_ASM("object/railmannode", func_0013E0B8);

INCLUDE_ASM("object/railmannode", func_0013E140);

INCLUDE_ASM("object/railmannode", func_0013E6A0);

INCLUDE_ASM("object/railmannode", func_0013E860);

INCLUDE_ASM("object/railmannode", func_0013E8A8);

INCLUDE_ASM("object/railmannode", func_0013ED30);

INCLUDE_ASM("object/railmannode", func_0013EDA8);

INCLUDE_ASM("object/railmannode", func_0013F330);

INCLUDE_ASM("object/railmannode", func_0013F448);

INCLUDE_ASM("object/railmannode", func_0013F5C8);

INCLUDE_ASM("object/railmannode", func_0013F9F8);

INCLUDE_ASM("object/railmannode", func_0013FB90);

INCLUDE_ASM("object/railmannode", func_0013FBF0);

INCLUDE_ASM("object/railmannode", func_0013FC58);

INCLUDE_ASM("object/railmannode", func_0013FCA8);

INCLUDE_ASM("object/railmannode", func_0013FCF0);

INCLUDE_ASM("object/railmannode", func_0013FD30);

INCLUDE_ASM("object/railmannode", func_0013FD90);

INCLUDE_ASM("object/railmannode", func_0013FDD0);

INCLUDE_ASM("object/railmannode", func_0013FE50);

INCLUDE_ASM("object/railmannode", func_0013FEA0);

INCLUDE_ASM("object/railmannode", func_0013FFA8);

INCLUDE_ASM("object/railmannode", func_0013FFE8);

INCLUDE_ASM("object/railmannode", func_00140048__13cUVScrollNodeif);
#ifdef SKIP_ASM
// 81%, see doc/problematic_functions.md
void cUVScrollNode::func_00140048(int select, float arg)
{
    if (select == 1) {
        Unknown38 = static_cast<int>(arg * 60.0f);
    } else {
        cControllerNode::signal(select, arg);
    }
}
#endif

INCLUDE_ASM("object/railmannode", func_00140080);

INCLUDE_ASM("object/railmannode", func_001400D8);

INCLUDE_ASM("object/railmannode", func_001401A0);

INCLUDE_ASM("object/railmannode", func_00140218);

INCLUDE_ASM("object/railmannode", func_001402B0);

INCLUDE_ASM("object/railmannode", loseFocus__13cUVScrollNode);
#ifdef SKIP_ASM
void cUVScrollNode::loseFocus()
{
    if (Unknown38 >= 0) {
        delete this;
    }
}
#endif

INCLUDE_ASM("object/railmannode", expire__13cUVScrollNodeb);
#ifdef SKIP_ASM
void cUVScrollNode::expire(const bool runscript)
{
    if (runscript && runExpireScript()) {
        return;
    }
    if (Unknown38 >= 0) {
        delete this;
    }
}
#endif

INCLUDE_ASM("object/railmannode", func_00140398__13cUVScrollNodeif);
#ifdef SKIP_ASM
void cUVScrollNode::func_00140398(int select, float arg)
{
    if (select == 0) {
        func_00140400();
    } else if (select == 1) {
        func_001403C0();
    } else {
        cControllerNode::signal(select, arg);
    }
}
#endif

INCLUDE_ASM("object/railmannode", func_001403C0__13cUVScrollNode);

INCLUDE_ASM("object/railmannode", func_00140400__13cUVScrollNode);

INCLUDE_ASM("object/railmannode", func_00140440);

INCLUDE_ASM("object/railmannode", func_00140498);

INCLUDE_ASM("object/railmannode", func_00140590);

INCLUDE_ASM("object/railmannode", func_00140630);

INCLUDE_ASM("object/railmannode", func_00140688);

INCLUDE_ASM("object/railmannode", func_00140838);

INCLUDE_ASM("object/railmannode", func_001408D0);

INCLUDE_ASM("object/railmannode", func_001408F0);

INCLUDE_ASM("object/railmannode", func_00140948);

INCLUDE_ASM("object/railmannode", func_00140A98);

INCLUDE_ASM("object/railmannode", func_00140B38);

INCLUDE_ASM("object/railmannode", func_00140B90);

void func_00141188()
{
}

void func_00141190()
{
}

INCLUDE_ASM("object/railmannode", func_00141198__13cUVScrollNodei);
#ifdef SKIP_ASM
void cUVScrollNode::func_00141198(int arg)
{
    if (arg) {
        runExpireScript();
    }
}
#endif

INCLUDE_ASM("object/railmannode", func_001411B0);

INCLUDE_ASM("object/railmannode", func_00141208);

INCLUDE_ASM("object/railmannode", func_001412E8);

INCLUDE_ASM("object/railmannode", func_00141360);

INCLUDE_ASM("object/railmannode", func_001415A0__13cUVScrollNode);
#ifdef SKIP_ASM
void cUVScrollNode::func_001415A0()
{
    libc__memset(Unknown180, 0, 6);
}
#endif

INCLUDE_ASM("object/railmannode", func_001415B0);

INCLUDE_ASM("object/railmannode", func_00141630);

INCLUDE_ASM("object/railmannode", func_00141688);

INCLUDE_ASM("object/railmannode", func_00141800);

INCLUDE_ASM("object/railmannode", func_001418A8);

INCLUDE_ASM("object/railmannode", func_001419F8__13cUVScrollNode);
#ifdef SKIP_ASM
void cUVScrollNode::func_001419F8()
{
    libc__memset(Unknown1AC, 0, 6);
}
#endif

INCLUDE_ASM("object/railmannode", func_00141A08);

INCLUDE_ASM("object/railmannode", func_00141A88);

INCLUDE_ASM("object/railmannode", func_00141AF0);

INCLUDE_ASM("object/railmannode", func_00141BE0);

INCLUDE_ASM("object/railmannode", func_00141C80);

INCLUDE_ASM("object/railmannode", func_00141CD8);

INCLUDE_ASM("object/railmannode", func_00141F98);

INCLUDE_ASM("object/railmannode", func_00141FF0);

INCLUDE_ASM("object/railmannode", func_001420B8);

INCLUDE_ASM("object/railmannode", func_00142128);

INCLUDE_ASM("object/railmannode", func_001421A8);

INCLUDE_ASM("object/railmannode", func_00142220);

INCLUDE_ASM("object/railmannode", func_001422E0);

INCLUDE_ASM("object/railmannode", func_00142690);

INCLUDE_ASM("object/railmannode", func_001426D0);

INCLUDE_ASM("object/railmannode", func_001427B8);

INCLUDE_ASM("object/railmannode", func_00142948);

INCLUDE_ASM("object/railmannode", func_00142A60);

INCLUDE_ASM("object/railmannode", func_00142AC8);

INCLUDE_ASM("object/railmannode", func_00142AF0);

INCLUDE_ASM("object/railmannode", func_00142C78);

INCLUDE_ASM("object/railmannode", func_00142D40);

INCLUDE_ASM("object/railmannode", func_00142DA8__FPv);

INCLUDE_ASM("object/railmannode", func_00142E90);

INCLUDE_ASM("object/railmannode", func_00143040);

INCLUDE_ASM("object/railmannode", func_001430B8);

INCLUDE_ASM("object/railmannode", func_00143378);

INCLUDE_ASM("object/railmannode", func_001433B8__12cCrackedNode);
#ifdef SKIP_ASM
void cCrackedNode::func_001433B8()
{
    if (Unknown2D0) {
        func_00142DA8(Unknown58);
    }
}
#endif

INCLUDE_ASM("object/railmannode", func_001433D8);

INCLUDE_ASM("object/railmannode", func_001434F8);

INCLUDE_ASM("object/railmannode", func_00143550);

INCLUDE_ASM("object/railmannode", func_00143740);

INCLUDE_ASM("object/railmannode", func_00143800);

INCLUDE_ASM("object/railmannode", func_00143870);

INCLUDE_ASM("object/railmannode", func_00143928);

INCLUDE_ASM("object/railmannode", func_00143B08);

INCLUDE_ASM("object/railmannode", func_00143B68);

INCLUDE_ASM("object/railmannode", func_00143CD0);

INCLUDE_ASM("object/railmannode", func_00143FF8);

INCLUDE_ASM("object/railmannode", func_00144428);

INCLUDE_ASM("object/railmannode", func_001444D0);

INCLUDE_ASM("object/railmannode", func_00144578);

INCLUDE_ASM("object/railmannode", func_00144710);

INCLUDE_ASM("object/railmannode", func_00144778);

INCLUDE_ASM("object/railmannode", func_00144810);

INCLUDE_ASM("object/railmannode", func_001448C8);

INCLUDE_ASM("object/railmannode", func_00144938);

INCLUDE_ASM("object/railmannode", func_00144E48);

INCLUDE_ASM("object/railmannode", func_00144EC8);

INCLUDE_ASM("object/railmannode", func_00145258);

INCLUDE_ASM("object/railmannode", func_001453F0);

INCLUDE_ASM("object/railmannode", func_00145458);

INCLUDE_ASM("object/railmannode", func_00145528);

INCLUDE_ASM("object/railmannode", func_001455A0);

INCLUDE_ASM("object/railmannode", expire__12cCrackedNodeb);
#ifdef SKIP_ASM
void cCrackedNode::expire(const bool runscript)
{
    if (runscript && runExpireScript()) {
        return;
    }
    if (StateUnknown08 >= 0) {
        Instance->m_iFlags &= 0xFFFF0100;
        Instance->m_iFlags |= Instance->m_iFlags >> 16;
        Instance->m_iFlags |= 2;
        delete this;
    }
}
#endif

INCLUDE_ASM("object/railmannode", loseFocus__12cCrackedNode);
#ifdef SKIP_ASM
void cCrackedNode::loseFocus()
{
    if (StateUnknown08 >= 0) {
        Instance->m_iFlags &= 0xFFFF0000;
        Instance->m_iFlags |= Instance->m_iFlags >> 16;
        Instance->m_iFlags |= 2;
        delete this;
    }
}
#endif

INCLUDE_ASM("object/railmannode", func_001457A0__12cCrackedNode);
#ifdef SKIP_ASM
void cCrackedNode::func_001457A0()
{
    func_00142DA8(Unknown40);
}
#endif

INCLUDE_ASM("object/railmannode", signal__12cCrackedNodeif);
#ifdef SKIP_ASM
// 79%, see doc/problematic_functions.md
void cCrackedNode::signal(int signal, float arg)
{
    if (signal == 1) {
        StateUnknown08 = static_cast<int>(arg * 60.0f);
    } else if (signal == 2) {
        StateUnknown10 = arg;
    }
}
#endif

INCLUDE_ASM("object/railmannode", func_001457E8__12cCrackedNodeiPv);
#ifdef SKIP_ASM
void cCrackedNode::func_001457E8(int unused, void* arg)
{
    if (StateUnknown0C == 0) {
        func_00145808(arg);
    }
}
#endif

INCLUDE_ASM("object/railmannode", func_00145808__12cCrackedNodePv);

INCLUDE_ASM("object/railmannode", writeToReplayFrame__12cCrackedNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cCrackedNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cControllerNode::writeToReplayFrame(data);
    cCrackedNodeState* state = this;
    state->StateSize = 0x14;
    state->StateMarker = 0xDEADBEFF;
    data->write(reinterpret_cast<const char*>(state), sizeof(cCrackedNodeState));
}
#endif

INCLUDE_ASM("object/railmannode", func_001458E0);

INCLUDE_ASM("object/railmannode", func_00145AE8__Fv);
#ifdef SKIP_ASM
// Clears the first half-word of each of the 16 entries of an unnamed table.
void func_00145AE8()
{
    D_0031D370 = 0;
    for (int i = 0; i < 16; i++) {
        D_0031D4B8[i].Unknown0 = 0;
    }
}
#endif

INCLUDE_ASM("object/railmannode", func_00145B28);

INCLUDE_ASM("object/railmannode", func_00145BA8);

INCLUDE_ASM("object/railmannode", func_00145C00);

INCLUDE_ASM("object/railmannode", func_00145C88);

INCLUDE_ASM("object/railmannode", func_00145E08);

INCLUDE_ASM("object/railmannode", func_00145FC0);

INCLUDE_ASM("object/railmannode", func_00146098);

INCLUDE_ASM("object/railmannode", func_001460F0);

INCLUDE_ASM("object/railmannode", func_00146258);

INCLUDE_ASM("object/railmannode", func_001462D0);

INCLUDE_ASM("object/railmannode", func_00146550);

INCLUDE_ASM("object/railmannode", func_00146588);

INCLUDE_ASM("object/railmannode", func_00146660);

INCLUDE_ASM("object/railmannode", func_001466B8);

INCLUDE_ASM("object/railmannode", func_00146E10);

INCLUDE_ASM("object/railmannode", func_00146EF0);

INCLUDE_ASM("object/railmannode", func_00146F40);

INCLUDE_ASM("object/railmannode", func_00147230);

INCLUDE_ASM("object/railmannode", func_001474A0);

INCLUDE_ASM("object/railmannode", func_00147518);

INCLUDE_ASM("object/railmannode", func_00147898);

INCLUDE_ASM("object/railmannode", func_001478F0);

INCLUDE_ASM("object/railmannode", func_001479D0);

INCLUDE_ASM("object/railmannode", func_00147A80);

INCLUDE_ASM("object/railmannode", func_00147AD8);

INCLUDE_ASM("object/railmannode", func_00147CA0);

INCLUDE_ASM("object/railmannode", func_00147CF8);

INCLUDE_ASM("object/railmannode", func_00147D78);

INCLUDE_ASM("object/railmannode", func_00147E10);

INCLUDE_ASM("object/railmannode", func_00147E60);

INCLUDE_ASM("object/railmannode", func_00147F28__12cEmitterNode);
#ifdef SKIP_ASM
void cEmitterNode::func_00147F28()
{
    func_001D8BC8(Unknown20);
}
#endif

INCLUDE_ASM("object/railmannode", func_00147F30);

INCLUDE_ASM("object/railmannode", func_00147F88);

INCLUDE_ASM("object/railmannode", func_00148028);

INCLUDE_ASM("object/railmannode", func_001480B0);

INCLUDE_ASM("object/railmannode", func_00148100);

INCLUDE_ASM("object/railmannode", func_00148188);

INCLUDE_ASM("object/railmannode", func_001481C8);

INCLUDE_ASM("object/railmannode", func_001481D0);

INCLUDE_ASM("object/railmannode", func_00148218);

INCLUDE_ASM("object/railmannode", func_001482C0);

INCLUDE_ASM("object/railmannode", func_00148350);

INCLUDE_ASM("object/railmannode", func_00148478);

INCLUDE_ASM("object/railmannode", func_001484C8);

INCLUDE_ASM("object/railmannode", func_00148550__14cCamAnimPlayer);
#ifdef SKIP_ASM
void cCamAnimPlayer::func_00148550()
{
    Frame.update(Time);
}
#endif

INCLUDE_ASM("object/railmannode", func_00148560);

INCLUDE_ASM("object/railmannode", func_00148680);

INCLUDE_ASM("object/railmannode", func_00148748);

INCLUDE_ASM("object/railmannode", func_00148890);

INCLUDE_ASM("object/railmannode", func_00148900);

INCLUDE_ASM("object/railmannode", func_00148948);

INCLUDE_ASM("object/railmannode", func_001489E8);

INCLUDE_ASM("object/railmannode", func_001489F0);

INCLUDE_ASM("object/railmannode", func_00148A70);

INCLUDE_ASM("object/railmannode", func_00148AD0);

INCLUDE_ASM("object/railmannode", func_00148B28);

INCLUDE_ASM("object/railmannode", func_00148CC8);

void func_00148D20()
{
}

INCLUDE_ASM("object/railmannode", func_00148D28);

INCLUDE_ASM("object/railmannode", func_00148DC0);

INCLUDE_ASM("object/railmannode", __12cRailManNodei);
#ifdef SKIP_ASM
// 84%, see doc/problematic_functions.md
cRailManNode::cRailManNode(const int bucket) : cBxSortObjNode(bucket, 0x3ED)
{
    ActiveNode = this;
    for (int i = 0; i < 128; i++) {
        RailInfo[i].Unknown2 = 0;
        RailInfo[i].Unknown0 = -1;
    }
}
#endif

INCLUDE_ASM("object/railmannode", __12cRailManNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
// Restores the tracked rails from the replay and applies each one's state again.
cRailManNode::cRailManNode(const int bucket, cBxReplayFrame* data) : cBxSortObjNode(bucket, data)
{
    ActiveNode = this;
    data->read(reinterpret_cast<char*>(RailInfo), sizeof(RailInfo));
    for (int i = 0; i < 128; i++) {
        if (RailInfo[i].Unknown0 != -1) {
            func_00148ED8(i);
        }
    }
}
#endif

INCLUDE_ASM("object/railmannode", func_00148ED8__12cRailManNodei);
#ifdef SKIP_ASM
// Sets or clears the flag of the rail's resource that says whether the rail is on.
void cRailManNode::func_00148ED8(int index)
{
    func_002609B0(&D_00346488, RailInfo[index].Unknown0);
    if (RailInfo[index].Unknown2) {
        func_002609B0(&D_00346488, RailInfo[index].Unknown0)->Flags |= 1;
    } else {
        func_002609B0(&D_00346488, RailInfo[index].Unknown0)->Flags &= ~1;
    }
}
#endif

INCLUDE_ASM("object/railmannode", _$_12cRailManNode);
#ifdef SKIP_ASM
// 95%, see doc/problematic_functions.md
cRailManNode::~cRailManNode()
{
    for (int i = 0; i < 128; i++) {
        if (RailInfo[i].Unknown0 != -1) {
            tRailResource* rail = func_002609B0(&D_00346488, RailInfo[i].Unknown0);
            unsigned int flags = rail->Flags;
            rail->Flags = (flags & 0xFFFF0000) | (flags >> 16);
        }
    }
    ActiveNode = 0;
}
#endif

INCLUDE_ASM("object/railmannode", addRail__12cRailManNodeii);
#ifdef SKIP_ASM
// 91%, see doc/problematic_functions.md
// Sets whether a rail is on, listing it first if the manager doesn't track it yet. SSX 3 name.
void cRailManNode::addRail(int id, int enable)
{
    if (ActiveNode == 0) {
        new ("RailMan", 0x40000000) cRailManNode(3);
    }
    int slot = -1;
    for (int i = 0; i < 128; i++) {
        if (slot == -1) {
            if (ActiveNode->RailInfo[i].Unknown0 == -1) {
                slot = i;
            }
        }
        if (ActiveNode->RailInfo[i].Unknown0 == id) {
            ActiveNode->RailInfo[i].Unknown2 = enable;
            ActiveNode->func_00148ED8(i);
            return;
        }
    }
    if (slot != -1) {
        ActiveNode->RailInfo[slot].Unknown0 = id;
        ActiveNode->RailInfo[slot].Unknown2 = enable;
        ActiveNode->func_00148ED8(slot);
    }
}
#endif

INCLUDE_ASM("object/railmannode", writeToReplayFrame__12cRailManNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cRailManNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cBxSortObjNode::writeToReplayFrame(data);
    data->write(reinterpret_cast<const char*>(RailInfo), sizeof(RailInfo));
}
#endif

INCLUDE_ASM("object/railmannode", func_00149198__Fv);
#ifdef SKIP_ASM
// 93.75%, see doc/problematic_functions.md
// Sets three tables of three floats (unnamed globals).
void func_00149198()
{
    D_003BC340.Unknown0 = 1.0f;
    D_003BC340.Unknown4 = 0.0758f;
    D_003BC340.Unknown8 = 0.002f;
    D_003BC330.Unknown0 = 1.0f;
    D_003BC330.Unknown4 = 0.4746f;
    D_003BC330.Unknown8 = 0;
    D_003BC320.Unknown0 = 1.0f;
    D_003BC320.Unknown4 = 0.9645f;
    D_003BC320.Unknown8 = 0;
}
#endif

INCLUDE_ASM("object/railmannode", __tf12cRailManNode);

INCLUDE_ASM("object/railmannode", func_00149270);

INCLUDE_ASM("object/railmannode", func_001492C8);

void func_00149328()
{
}

void func_00149330()
{
}

INCLUDE_ASM("object/railmannode", func_00149338__C14cCamAnimPlayerRf);
#ifdef SKIP_ASM
void cCamAnimPlayer::func_00149338(float& focalLength) const
{
    focalLength = Frame.Vals[11];
}
#endif

INCLUDE_ASM("object/railmannode", func_00149348__C14cCamAnimPlayerR8t3Vector);
#ifdef SKIP_ASM
// 71%, see doc/problematic_functions.md
void cCamAnimPlayer::func_00149348(t3Vector& angles) const
{
    angles = t3Vector(Frame.Vals[3], Frame.Vals[4], Frame.Vals[5]);
}
#endif

INCLUDE_ASM("object/railmannode", func_00149380__C14cCamAnimPlayerR8t4Vector);
#ifdef SKIP_ASM
// 49%, see doc/problematic_functions.md
void cCamAnimPlayer::func_00149380(t4Vector& position) const
{
    position = t4Vector(Frame.Vals[0], Frame.Vals[1], Frame.Vals[2], 1.0f);
}
#endif

void func_001493C0()
{
}

void func_001493C8()
{
}

void func_001493D0()
{
}

void func_001493D8()
{
}

void func_001493E0()
{
}

INCLUDE_ASM("object/railmannode", func_001493E8);

INCLUDE_ASM("object/railmannode", _$_14cCamAnimPlayer);
#ifdef SKIP_ASM
cCamAnimPlayer::~cCamAnimPlayer() {}
#endif

INCLUDE_ASM("object/railmannode", func_001494A0);
