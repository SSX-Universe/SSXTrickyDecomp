#ifdef SKIP_ASM
#pragma implementation "airefman.h"
#endif

#include "common.h"
#include "ai/aiworld.h"

INCLUDE_ASM("_Unknown/tu_00252220", _$_21cCourseResolve_Common);

INCLUDE_ASM("_Unknown/tu_00252220", cCourseResolve_Common__InitCopy_);

INCLUDE_ASM("_Unknown/tu_00252220", cCourseResolve_Common__Init_);

INCLUDE_ASM("_Unknown/tu_00252220", InitCopy2___21cCourseResolve_Common);

INCLUDE_ASM("_Unknown/tu_00252220", func_002522E0__21cCourseResolve_Commoni);

INCLUDE_ASM("_Unknown/tu_00252220", func_00252318__FP17cObjUnknown346488i);

INCLUDE_ASM("_Unknown/tu_00252220", cCourseResolve_Common__ResolveData_);

INCLUDE_ASM("_Unknown/tu_00252220", cCourseResolve_Common__ResolveGrouplessData_);

INCLUDE_ASM("_Unknown/tu_00252220", cCourseResolve_Common__ResolveTGroupHeader);

INCLUDE_ASM("_Unknown/tu_00252220", cCourseResolve_Common__ResolveTGroups);

INCLUDE_ASM("_Unknown/tu_00252220", cCourseResolve_Common__ResolveTGroup);

INCLUDE_ASM("_Unknown/tu_00252220", cCourseResolve_Common__ResolveINode);

INCLUDE_ASM("_Unknown/tu_00252220", cCourseResolve_Common__ResolveDataHeader);

INCLUDE_ASM("_Unknown/tu_00252220", cCourseResolve_Common__ResolveInstances);

INCLUDE_ASM("_Unknown/tu_00252220", cCourseResolve_Common__ResolveParticleInstances);

INCLUDE_ASM("_Unknown/tu_00252220", cCourseResolve_Common__ResolveModelPointers);

INCLUDE_ASM("_Unknown/tu_00252220", cCourseResolve_Common__ResolveModels);

INCLUDE_ASM("_Unknown/tu_00252220", cCourseResolve_Common__ResolveModel);

INCLUDE_ASM("_Unknown/tu_00252220", cCourseResolve_Common__ResolveModelHierarchies);

INCLUDE_ASM("_Unknown/tu_00252220", cCourseResolve_Common__ResolveMesh);

INCLUDE_ASM("_Unknown/tu_00252220", cCourseResolve_Common__ResolveUnknown_);

INCLUDE_ASM("_Unknown/tu_00252220", cCourseResolve_Common__ResolveParticleModelPointers);

INCLUDE_ASM("_Unknown/tu_00252220", cCourseResolve_Common__ResolveParticleModels);

INCLUDE_ASM("_Unknown/tu_00252220", cCourseResolve_Common__ResolveParticleModel);

INCLUDE_ASM("_Unknown/tu_00252220", cCourseResolve_Common__ResolveParticleModelHierarchies);

INCLUDE_ASM("_Unknown/tu_00252220", cCourseResolve_Common__ResolveParticleMesh);

INCLUDE_ASM("_Unknown/tu_00252220", cCourseResolve_Common__ResolveMaterialBlocks);

INCLUDE_ASM("_Unknown/tu_00252220", cCourseResolve_Common__ResolveAnimation);

INCLUDE_ASM("_Unknown/tu_00252220", cCourseResolve_Common__ResolveChannel);

INCLUDE_ASM("_Unknown/tu_00252220", cCourseResolve_Common__ResolveSplines);

INCLUDE_ASM("_Unknown/tu_00252220", cCourseResolve_Common__ResolveSplineSegments);

INCLUDE_ASM("_Unknown/tu_00252220", cCourseResolve_PS2__ResolveCameraPointers);

INCLUDE_ASM("_Unknown/tu_00252220", cCourseResolve_Common__ResolveCameras);

INCLUDE_ASM("_Unknown/tu_00252220", cCourseResolve_Common__ResolveCamera);

INCLUDE_ASM("_Unknown/tu_00252220", cCourseResolve_Common__ResolveMaterials);

INCLUDE_ASM("_Unknown/tu_00252220", cCourseResolve_Common__ResolveMaterial);

INCLUDE_ASM("_Unknown/tu_00252220", cCourseResolve_Common__ResolveHashTable);

INCLUDE_ASM("_Unknown/tu_00252220", func_00254970__16cAIUnknownRefMani);
#ifdef SKIP_ASM
tAIUnknownRefEntry* cAIUnknownRefMan::func_00254970(int index)
{
    if (index >= Table->Count) {
        return 0;
    }
    return &Table->Entries[index];
}
#endif

INCLUDE_ASM("_Unknown/tu_00252220", func_002549A0__16cAIUnknownRefMani);
#ifdef SKIP_ASM
void** cAIUnknownRefMan::func_002549A0(int index)
{
    if (index >= Table->Count) {
        return 0;
    }
    return &Table->Objects[index];
}
#endif

INCLUDE_ASM("_Unknown/tu_00252220", func_002549C8__16cAIUnknownRefMani);
#ifdef SKIP_ASM
tAIUnknownRef0C* cAIUnknownRefMan::func_002549C8(int index)
{
    if (index >= Header->Unknown04) {
        return 0;
    }
    return &Header->Unknown40[index];
}
#endif

INCLUDE_ASM("_Unknown/tu_00252220", func_002549F8__16cAIUnknownRefMani);
#ifdef SKIP_ASM
tAIUnknownRef1C0* cAIUnknownRefMan::func_002549F8(int index)
{
    if (index >= Header->Unknown08) {
        return 0;
    }
    return &Header->Unknown44[index];
}
#endif

INCLUDE_ASM("_Unknown/tu_00252220", func_00254A28__16cAIUnknownRefMani);
#ifdef SKIP_ASM
cAIUnknownRefItem* cAIUnknownRefMan::func_00254A28(int index)
{
    if (index >= Header->Count) {
        return 0;
    }
    return &Header->Items[index];
}
#endif

INCLUDE_ASM("_Unknown/tu_00252220", func_00254A50__16cAIUnknownRefMani);
#ifdef SKIP_ASM
tAIUnknownRef70* cAIUnknownRefMan::func_00254A50(int index)
{
    if (index >= Header->Unknown10) {
        return 0;
    }
    return &Header->Unknown4C[index];
}
#endif

INCLUDE_ASM("_Unknown/tu_00252220", func_00254A80__16cAIUnknownRefMani);
#ifdef SKIP_ASM
tAIUnknownRef5C* cAIUnknownRefMan::func_00254A80(int index)
{
    if (index >= Header->Unknown1C) {
        return 0;
    }
    return &Header->Unknown58[index];
}
#endif

INCLUDE_ASM("_Unknown/tu_00252220", func_00254AB0__16cAIUnknownRefMan);
#ifdef SKIP_ASM
tAIUnknownRef5C* cAIUnknownRefMan::func_00254AB0()
{
    if (Header->Unknown1C < 0) {
        return 0;
    }
    return Header->Unknown58;
}
#endif

INCLUDE_ASM("_Unknown/tu_00252220", func_00254AD0__16cAIUnknownRefMan);
#ifdef SKIP_ASM
tAIUnknownRef5C* cAIUnknownRefMan::func_00254AD0()
{
    if (Header->Unknown1C <= 0) {
        return 0;
    }
    return &Header->Unknown58[1];
}
#endif

INCLUDE_ASM("_Unknown/tu_00252220", func_00254AF0__16cAIUnknownRefMani);
#ifdef SKIP_ASM
tAIUnknownRef48* cAIUnknownRefMan::func_00254AF0(int index)
{
    if (index >= Header->Unknown14) {
        return 0;
    }
    return &Header->Unknown50[index];
}
#endif

INCLUDE_ASM("_Unknown/tu_00252220", func_00254B20__16cAIUnknownRefMani);
#ifdef SKIP_ASM
tAIUnknownRef28* cAIUnknownRefMan::func_00254B20(int index)
{
    if (index >= Header->Unknown20) {
        return 0;
    }
    return &Header->Unknown5C[index];
}
#endif

INCLUDE_ASM("_Unknown/tu_00252220", func_00254B50__16cAIUnknownRefMani);
#ifdef SKIP_ASM
tAIUnknownRef80* cAIUnknownRefMan::func_00254B50(int index)
{
    if (index >= Header->Unknown24) {
        return 0;
    }
    return &Header->Unknown60[index];
}
#endif

INCLUDE_ASM("_Unknown/tu_00252220", func_00254B78__16cAIUnknownRefMani);
#ifdef SKIP_ASM
void* cAIUnknownRefMan::func_00254B78(int index)
{
    if (!Header) {
        return 0;
    }
    void** table = Header->Unknown78;
    if (!table) {
        return 0;
    }
    return table[index];
}
#endif

INCLUDE_ASM("_Unknown/tu_00252220", func_00254BA8__16cAIUnknownRefMan);
#ifdef SKIP_ASM
tAIUnknownRefHashBlock* cAIUnknownRefMan::func_00254BA8()
{
    return Header->HashBlock;
}
#endif

INCLUDE_ASM("_Unknown/tu_00252220", func_00254BB8__16cAIUnknownRefMan);
#ifdef SKIP_ASM
int cAIUnknownRefMan::func_00254BB8()
{
    if (func_00254BA8()) {
        return func_00254BA8()->Count1C;
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00252220", func_00254BF0__16cAIUnknownRefMan);
#ifdef SKIP_ASM
tAIUnknownRefHash* cAIUnknownRefMan::func_00254BF0()
{
    if (func_00254BA8()) {
        return func_00254BA8()->Hashes20;
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00252220", func_00254C28__16cAIUnknownRefMan);
#ifdef SKIP_ASM
int cAIUnknownRefMan::func_00254C28()
{
    if (func_00254BA8()) {
        return func_00254BA8()->Count04;
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00252220", func_00254C60__16cAIUnknownRefMan);
#ifdef SKIP_ASM
tAIUnknownRefHash* cAIUnknownRefMan::func_00254C60()
{
    if (func_00254BA8()) {
        return func_00254BA8()->Hashes08;
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00252220", func_00254C98__16cAIUnknownRefMan);
#ifdef SKIP_ASM
int cAIUnknownRefMan::func_00254C98()
{
    if (func_00254BA8()) {
        return func_00254BA8()->Count14;
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00252220", func_00254CD0__16cAIUnknownRefMan);
#ifdef SKIP_ASM
tAIUnknownRefHash* cAIUnknownRefMan::func_00254CD0()
{
    if (func_00254BA8()) {
        return func_00254BA8()->Hashes18;
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00252220", func_00254D08__16cAIUnknownRefMan);
#ifdef SKIP_ASM
int cAIUnknownRefMan::func_00254D08()
{
    if (func_00254BA8()) {
        return func_00254BA8()->Count0C;
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00252220", func_00254D40__16cAIUnknownRefMan);
#ifdef SKIP_ASM
tAIUnknownRefHash* cAIUnknownRefMan::func_00254D40()
{
    if (func_00254BA8()) {
        return func_00254BA8()->Hashes10;
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00252220", func_00254D78__16cAIUnknownRefMan);
#ifdef SKIP_ASM
int cAIUnknownRefMan::func_00254D78()
{
    if (func_00254BA8()) {
        return func_00254BA8()->Count2C;
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00252220", func_00254DB0__16cAIUnknownRefMan);
#ifdef SKIP_ASM
tAIUnknownRefHash* cAIUnknownRefMan::func_00254DB0()
{
    if (func_00254BA8()) {
        return func_00254BA8()->Hashes30;
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00252220", func_00254DE8__16cAIUnknownRefMan);
#ifdef SKIP_ASM
int cAIUnknownRefMan::func_00254DE8()
{
    if (func_00254BA8()) {
        return func_00254BA8()->Count24;
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00252220", func_00254E20__16cAIUnknownRefMan);
#ifdef SKIP_ASM
tAIUnknownRefHash* cAIUnknownRefMan::func_00254E20()
{
    if (func_00254BA8()) {
        return func_00254BA8()->Hashes28;
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00252220", func_00254E58__16cAIUnknownRefMan);
#ifdef SKIP_ASM
int cAIUnknownRefMan::func_00254E58()
{
    int count = Header->Unknown18;
    void** out = Unknown08;
    int* data = Header->Unknown54;
    for (int i = 0; i < count; i++) {
        *out = data;
        out++;
        data += *data + 1;
    }
    return 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00252220", func_00254E98__16cAIUnknownRefMan);
#ifdef SKIP_ASM
int cAIUnknownRefMan::func_00254E98()
{
    int count = Header->Unknown28;
    void** out = Unknown0C;
    int* data = Header->Unknown64;
    for (int i = 0; i < count; i++) {
        *out = data;
        out++;
        data += *data + 1;
    }
    return 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00252220", func_00254ED8__FiiUiP17tAIUnknownRefHash);
#ifdef SKIP_ASM
// 53%, see doc/problematic_functions.md
int func_00254ED8(int low, int high, unsigned int key, tAIUnknownRefHash* table)
{
    for (;;) {
        if (high - low < 0) {
            return -1;
        }
        int mid = (high + low) >> 1;
        if (table[mid].Key == key) {
            return mid;
        }
        if (table[mid].Key < key) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00252220", func_00254F30__16cAIUnknownRefManUi);
#ifdef SKIP_ASM
int cAIUnknownRefMan::func_00254F30(unsigned int key)
{
    if (!func_00254BF0()) {
        return 0;
    }
    int index = func_00254ED8(0, func_00254BB8() - 1, key, func_00254BF0());
    if (index < 0) {
        return 0;
    }
    return func_00254BF0()[index].Value;
}
#endif

INCLUDE_ASM("_Unknown/tu_00252220", func_00254FB8__16cAIUnknownRefManUi);
#ifdef SKIP_ASM
int cAIUnknownRefMan::func_00254FB8(unsigned int key)
{
    if (!func_00254C60()) {
        return 0;
    }
    int index = func_00254ED8(0, func_00254C28() - 1, key, func_00254C60());
    if (index < 0) {
        return 0;
    }
    return func_00254C60()[index].Value;
}
#endif

INCLUDE_ASM("_Unknown/tu_00252220", func_00255040__16cAIUnknownRefManUi);
#ifdef SKIP_ASM
int cAIUnknownRefMan::func_00255040(unsigned int key)
{
    if (!func_00254CD0()) {
        return 0;
    }
    int index = func_00254ED8(0, func_00254C98() - 1, key, func_00254CD0());
    if (index < 0) {
        return 0;
    }
    return func_00254CD0()[index].Value;
}
#endif

INCLUDE_ASM("_Unknown/tu_00252220", func_002550C8__16cAIUnknownRefManUi);
#ifdef SKIP_ASM
int cAIUnknownRefMan::func_002550C8(unsigned int key)
{
    if (!func_00254D40()) {
        return 0;
    }
    int index = func_00254ED8(0, func_00254D08() - 1, key, func_00254D40());
    if (index < 0) {
        return 0;
    }
    return func_00254D40()[index].Value;
}
#endif

INCLUDE_ASM("_Unknown/tu_00252220", func_00255150__16cAIUnknownRefManUi);
#ifdef SKIP_ASM
int cAIUnknownRefMan::func_00255150(unsigned int key)
{
    if (!func_00254DB0()) {
        return 0;
    }
    int index = func_00254ED8(0, func_00254D78() - 1, key, func_00254DB0());
    if (index < 0) {
        return 0;
    }
    return func_00254DB0()[index].Value;
}
#endif

INCLUDE_ASM("_Unknown/tu_00252220", func_002551D8__16cAIUnknownRefManUi);
#ifdef SKIP_ASM
int cAIUnknownRefMan::func_002551D8(unsigned int key)
{
    if (!func_00254E20()) {
        return 0;
    }
    int index = func_00254ED8(0, func_00254DE8() - 1, key, func_00254E20());
    if (index < 0) {
        return 0;
    }
    return func_00254E20()[index].Value;
}
#endif

INCLUDE_ASM("_Unknown/tu_00252220", func_00255260__16cAIUnknownRefManUiPi);
#ifdef SKIP_ASM
// 99%, see doc/problematic_functions.md
int cAIUnknownRefMan::func_00255260(unsigned int key, int* type)
{
    if (func_00254E20()) {
        int result = func_00254FB8(key);
        if (result) {
            *type = 1;
            return result;
        }
        result = func_002550C8(key);
        if (result) {
            *type = 2;
            return result;
        }
        result = func_00254F30(key);
        if (result) {
            *type = 4;
            return result;
        }
        result = func_002551D8(key);
        if (result) {
            *type = 5;
            return result;
        }
        result = func_00255150(key);
        if (result) {
            *type = 6;
            return result;
        }
    }
    *type = -1;
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00252220", ResolveDebugPrint__FPCce);

INCLUDE_ASM("_Unknown/tu_00252220", func_00255338__16cAIUnknownRefManP19cAIUnknownRefHeader);

INCLUDE_ASM("_Unknown/tu_00252220", func_00255340__16cAIUnknownRefManP18cAIUnknownRefTable);

INCLUDE_ASM("_Unknown/tu_00252220", func_00255348__16cAIUnknownRefMani);

INCLUDE_ASM("_Unknown/tu_00252220", func_00255360__16cAIUnknownRefMan);

INCLUDE_ASM("_Unknown/tu_00252220", func_00255368__16cAIUnknownRefManPPv);

INCLUDE_ASM("_Unknown/tu_00252220", func_00255370__16cAIUnknownRefMani);

INCLUDE_ASM("_Unknown/tu_00252220", func_00255388__16cAIUnknownRefMan);

INCLUDE_ASM("_Unknown/tu_00252220", func_00255390__16cAIUnknownRefManPPv);

INCLUDE_ASM("_Unknown/tu_00252220", func_00255398__16cAIUnknownRefMan);

INCLUDE_ASM("_Unknown/tu_00252220", func_002553A8__16cAIUnknownRefMan);

INCLUDE_ASM("_Unknown/tu_00252220", func_002553B8__16cAIUnknownRefMan);

INCLUDE_ASM("_Unknown/tu_00252220", func_002553C8__16cAIUnknownRefMan);

INCLUDE_ASM("_Unknown/tu_00252220", func_002553D8__16cAIUnknownRefMan);

INCLUDE_ASM("_Unknown/tu_00252220", func_002553E8__16cAIUnknownRefMan);

INCLUDE_ASM("_Unknown/tu_00252220", func_002553F8__16cAIUnknownRefMan);

INCLUDE_ASM("_Unknown/tu_00252220", func_00255408__16cAIUnknownRefMan);

INCLUDE_ASM("_Unknown/tu_00252220", func_00255418__16cAIUnknownRefMan);

INCLUDE_ASM("_Unknown/tu_00252220", func_00255428__16cAIUnknownRefMan);

INCLUDE_ASM("_Unknown/tu_00252220", func_00255438__16cAIUnknownRefMan);

INCLUDE_ASM("_Unknown/tu_00252220", func_00255448__16cAIUnknownRefMan);

INCLUDE_ASM("_Unknown/tu_00252220", func_00255458__16cAIUnknownRefMan);

INCLUDE_ASM("_Unknown/tu_00252220", func_00255468__16cAIUnknownRefMan);

INCLUDE_ASM("_Unknown/tu_00252220", func_00255478__16cAIUnknownRefMan);

INCLUDE_ASM("_Unknown/tu_00252220", func_00255488__16cAIUnknownRefMan);

INCLUDE_ASM("_Unknown/tu_00252220", func_00255498__16cAIUnknownRefMan);

INCLUDE_ASM("_Unknown/tu_00252220", func_002554A8__16cAIUnknownRefMan);

INCLUDE_ASM("_Unknown/tu_00252220", func_002554B8__16cAIUnknownRefMan);

INCLUDE_ASM("_Unknown/tu_00252220", func_002554C8__16cAIUnknownRefMan);

INCLUDE_ASM("_Unknown/tu_00252220", func_002554D8__16cAIUnknownRefMan);

INCLUDE_ASM("_Unknown/tu_00252220", func_002554E8__16cAIUnknownRefMan);

INCLUDE_ASM("_Unknown/tu_00252220", func_002554F8__16cAIUnknownRefMan);

INCLUDE_ASM("_Unknown/tu_00252220", func_00255508__16cAIUnknownRefMan);

INCLUDE_ASM("_Unknown/tu_00252220", func_00255518__16cAIUnknownRefMan);

INCLUDE_ASM("_Unknown/tu_00252220", func_00255528__16cAIUnknownRefMan);

INCLUDE_ASM("_Unknown/tu_00252220", func_00255538__16cAIUnknownRefMan);

INCLUDE_ASM("_Unknown/tu_00252220", func_00255548__16cAIUnknownRefMan);

INCLUDE_ASM("_Unknown/tu_00252220", func_00255558__16cAIUnknownRefMan);

INCLUDE_ASM("_Unknown/tu_00252220", func_00255560__16cAIUnknownRefMan);

INCLUDE_ASM("_Unknown/tu_00252220", cCourseResolve_Common___rtti_init);
