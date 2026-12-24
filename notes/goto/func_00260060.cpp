// func_00260060__FP16cAIUnknownRefManPv (0x260060, w11), for src/_Unknown/tu_0025EDF0.cpp: 95.2% with a goto as the outer loop,
// 56.3% without (144 loop forms tried). Not a full match. Retail keeps the constants 0x4C, 3 and 5 and the mode's lui inside
// the outer loop; GCC moves them out of every real loop.
INCLUDE_ASM("_Unknown/tu_0025EDF0", func_00260060__FP16cAIUnknownRefManPv);
#ifdef SKIP_ASM
void func_00260060(cAIUnknownRefMan* man, void* object)
{
    tPS2TGroup* group = static_cast<tPS2TGroup*>(object);
    int i = 0;
    if (man->Table->NumINodes > 0) {
again:
        tPS2INode* inode = &group->Unknown38INodes[i];
        if (inode->NumModelsAndGemsInside) {
            tInstanceRecord** inst = inode->Models;
            int count = inode->NumModelsInside;
            if (D_0032B390.Roster.Unknown320 == 3 || D_0032B390.Roster.Unknown320 == 5) {
                count = inode->NumModelsAndGemsInside;
            }
            for (int j = 0; j < count; j++) {
                (*inst)->m_iFlags |= 0x100;
                inst++;
            }
        }
        i++;
        if (i < man->Table->NumINodes) goto again;
    }
}
#endif
