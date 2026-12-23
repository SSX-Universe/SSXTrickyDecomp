#include "common.h"
#ifdef SKIP_ASM
#include "object/railmannode.h"
#endif

INCLUDE_ASM("_Unknown/tu_001D8BC8", func_001D8BC8__11tNodeEffect);

INCLUDE_ASM("_Unknown/tu_001D8BC8", writeToReplayFrame__11tNodeEffectP14cBxReplayFrame);
#ifdef SKIP_ASM
void tNodeEffect::writeToReplayFrame(cBxReplayFrame* data)
{
    float values[2];
    values[0] = Unknown00;
    values[1] = Unknown18;
    data->write(reinterpret_cast<const char*>(values), sizeof(values));
}
#endif

INCLUDE_ASM("_Unknown/tu_001D8BC8", readFromReplayFrame__11tNodeEffectP14cBxReplayFrame);
#ifdef SKIP_ASM
void tNodeEffect::readFromReplayFrame(cBxReplayFrame* data)
{
    float values[2];
    data->read(reinterpret_cast<char*>(values), sizeof(values));
    Unknown00 = values[0];
    Unknown18 = values[1];
}
#endif

INCLUDE_ASM("_Unknown/tu_001D8BC8", func_001D8DC0);

INCLUDE_ASM("_Unknown/tu_001D8BC8", func_001D8DF0);

INCLUDE_ASM("_Unknown/tu_001D8BC8", func_001D8E30);

INCLUDE_ASM("_Unknown/tu_001D8BC8", func_001D8F50);

INCLUDE_ASM("_Unknown/tu_001D8BC8", func_001D8FD8);

INCLUDE_ASM("_Unknown/tu_001D8BC8", func_001D9018);

INCLUDE_ASM("_Unknown/tu_001D8BC8", func_001D9060);

INCLUDE_ASM("_Unknown/tu_001D8BC8", func_001D9108);

INCLUDE_ASM("_Unknown/tu_001D8BC8", func_001D9138);

INCLUDE_ASM("_Unknown/tu_001D8BC8", func_001D9208);

INCLUDE_ASM("_Unknown/tu_001D8BC8", func_001D9700);

void func_001D98F8()
{
}

INCLUDE_ASM("_Unknown/tu_001D8BC8", func_001D9900);
