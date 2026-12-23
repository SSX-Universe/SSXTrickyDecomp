// Descriptive file name (the real one isn't known).
#include "common.h"
#ifdef SKIP_ASM
#include "ai/ai.h"

// The effects object at 0x3E0 of cBoarderRender (unnamed, 0xC360 bytes; allocated by the constructor at 0x135278).
class cAIUnknown3E0 {
public:
    void func_00135200();
    void func_00135268(cBoarder* boarder);
};
#endif

INCLUDE_ASM("ai/boarderrender", func_00132648);

INCLUDE_ASM("ai/boarderrender", func_001331A8);

INCLUDE_ASM("ai/boarderrender", func_001333C0);

INCLUDE_ASM("ai/boarderrender", func_00133808);

INCLUDE_ASM("ai/boarderrender", func_00133890);

INCLUDE_ASM("ai/boarderrender", func_00133940);

INCLUDE_ASM("ai/boarderrender", func_00133C20);

INCLUDE_ASM("ai/boarderrender", func_00134288);

INCLUDE_ASM("ai/boarderrender", func_001343D0);

INCLUDE_ASM("ai/boarderrender", func_00134830);

INCLUDE_ASM("ai/boarderrender", func_001350C0);

INCLUDE_ASM("ai/boarderrender", func_00135170);

INCLUDE_ASM("ai/boarderrender", func_00135200__13cAIUnknown3E0);

INCLUDE_ASM("ai/boarderrender", func_00135258);

INCLUDE_ASM("ai/boarderrender", func_00135268__13cAIUnknown3E0P8cBoarder);

INCLUDE_ASM("ai/boarderrender", __14cBoarderRenderi);

INCLUDE_ASM("ai/boarderrender", _$_14cBoarderRender);

INCLUDE_ASM("ai/boarderrender", update__14cBoarderRender);

INCLUDE_ASM("ai/boarderrender", func_00135EB8);

INCLUDE_ASM("ai/boarderrender", func_00136148);

INCLUDE_ASM("ai/boarderrender", func_00136370);

INCLUDE_ASM("ai/boarderrender", func_001364D0__15cBoarderHandler);

INCLUDE_ASM("ai/boarderrender", func_00136C48);

INCLUDE_ASM("ai/boarderrender", func_00136E38__15cBoarderHandlerP8t4Matrix);
#ifdef SKIP_ASM
// 68.2%, see doc/problematic_functions.md
void cBoarderHandler::func_00136E38(t4Matrix* out)
{
    *out = Unknown5760;
}
#endif

INCLUDE_ASM("ai/boarderrender", func_00136E70__FP15cBoarderHandler);

INCLUDE_ASM("ai/boarderrender", func_00136E90__15cBoarderHandler);
#ifdef SKIP_ASM
void cBoarderHandler::func_00136E90()
{
    Unknown3E0->func_00135268(this);
}
#endif

INCLUDE_ASM("ai/boarderrender", func_00136EA0__FP15cBoarderHandler);
#ifdef SKIP_ASM
void func_00136EA0(cBoarderHandler* object)
{
    object->Unknown3E0->func_00135200();
    object->Unknown020[0].clear();
    object->Unknown020[1].clear();
}
#endif

INCLUDE_ASM("ai/boarderrender", func_00136EE0);

INCLUDE_ASM("ai/boarderrender", func_00136F88);

INCLUDE_ASM("ai/boarderrender", func_00136FF0__15cBoarderHandleri);
#ifdef SKIP_ASM
tBoarderRenderVector* cBoarderHandler::func_00136FF0(int index)
{
    return &Unknown440[index];
}
#endif

INCLUDE_ASM("ai/boarderrender", func_00137000__15cBoarderHandleri);
#ifdef SKIP_ASM
tBoarderRenderVector* cBoarderHandler::func_00137000(int index)
{
    return &Unknown410[index];
}
#endif

INCLUDE_ASM("ai/boarderrender", func_00137010__15cBoarderHandler);
#ifdef SKIP_ASM
tBoarderRenderVector* cBoarderHandler::func_00137010()
{
    return &Unknown400;
}
#endif

INCLUDE_ASM("ai/boarderrender", func_00137018__15cBoarderHandler);
#ifdef SKIP_ASM
tBoarderRenderVector* cBoarderHandler::func_00137018()
{
    return &Unknown470;
}
#endif

INCLUDE_ASM("ai/boarderrender", func_00137020__15cBoarderHandler);
#ifdef SKIP_ASM
void cBoarderHandler::func_00137020()
{
    Unknown020[0].clear();
    Unknown020[1].clear();
}
#endif

INCLUDE_ASM("ai/boarderrender", __tf14cBoarderRender);
