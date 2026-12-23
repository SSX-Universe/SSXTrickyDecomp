#include "common.h"
#ifdef SKIP_ASM
#include "object/objunknown346488.h"
#endif

INCLUDE_ASM("_Unknown/tu_0025EC60", __14cUnknown25EC60);
#ifdef SKIP_ASM
cUnknown25EC60::cUnknown25EC60()
{
    func_0025EC88();
}
#endif

INCLUDE_ASM("_Unknown/tu_0025EC60", func_0025EC88__14cUnknown25EC60);
#ifdef SKIP_ASM
void cUnknown25EC60::func_0025EC88()
{
    for (int i = 0; i < 0xA2; i++) {
        Groups[i] = 0;
    }
    Count = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0025EC60", func_0025ECB8__14cUnknown25EC60i);
#ifdef SKIP_ASM
tPS2TGroup* cUnknown25EC60::func_0025ECB8(int index)
{
    return Groups[index];
}
#endif

INCLUDE_ASM("_Unknown/tu_0025EC60", func_0025ECC8__14cUnknown25EC60P10tPS2TGroup);
#ifdef SKIP_ASM
void cUnknown25EC60::func_0025ECC8(tPS2TGroup* group)
{
    Groups[Count++] = group;
}
#endif

INCLUDE_ASM("_Unknown/tu_0025EC60", __17cObjUnknown346488);
#ifdef SKIP_ASM
cObjUnknown346488::cObjUnknown346488()
{
    Scripts = 0;
    UnknownAC8 = 0;
    for (int i = 0; i < 512; i++) {
        Unknown2C8[i] = -1;
    }
    Resolver.unknownInit();
}
#endif

INCLUDE_ASM("_Unknown/tu_0025EC60", _$_17cObjUnknown346488);
#ifdef SKIP_ASM
cObjUnknown346488::~cObjUnknown346488()
{
    Resolver.unknownPurge();
}
#endif
