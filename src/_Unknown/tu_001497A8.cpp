#include "common.h"
#ifdef SKIP_ASM
#include "object/railmannode.h"
#include "string.h"
#endif

INCLUDE_ASM("_Unknown/tu_001497A8", _$_12cCrackedNode);
#ifdef SKIP_ASM
cCrackedNode::~cCrackedNode()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_001497A8", __tf12cCrackedNode);

INCLUDE_ASM("_Unknown/tu_001497A8", __tf9cFlagNode);

INCLUDE_ASM("_Unknown/tu_001497A8", __tf10cFenceNode);

INCLUDE_ASM("_Unknown/tu_001497A8", _$_20cUVScrollTexFlipNode);
#ifdef SKIP_ASM
cUVScrollTexFlipNode::~cUVScrollTexFlipNode()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_001497A8", __tf20cUVScrollTexFlipNode);

INCLUDE_ASM("_Unknown/tu_001497A8", _$_12cTexFlipNode);
#ifdef SKIP_ASM
cTexFlipNode::~cTexFlipNode()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_001497A8", __tf12cTexFlipNode);

INCLUDE_ASM("_Unknown/tu_001497A8", _$_8cTexFlip);
#ifdef SKIP_ASM
cTexFlip::~cTexFlip()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_001497A8", __tf8cTexFlip);

INCLUDE_ASM("_Unknown/tu_001497A8", func_00149A50__Fv);
#ifdef SKIP_ASM
void func_00149A50()
{
    for (int i = 0; i < 128; i++) {
        D_0031D938[i].Unknown8 = kUVScrollNotDrawn;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001497A8", func_00149A88__Fv);
#ifdef SKIP_ASM
void func_00149A88()
{
    MEM_fill(D_0031D938, 0, sizeof(D_0031D938));
}
#endif

INCLUDE_ASM("_Unknown/tu_001497A8", __tf13cUVScrollNode);
