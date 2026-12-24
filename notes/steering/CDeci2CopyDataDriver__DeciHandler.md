# CDeci2CopyDataDriver__DeciHandler (_Unknown/tu_002B71D0), from w11

Main: 90.4%. It MATCHES when tDeci2State::Unknown08 (bytes received so far) is declared volatile:

    /* 0x08 */ volatile int Unknown08; // bytes received so far (only the handler uses it)

unknownSlot1, unknownSlot2, unknownSlot5 and func_002B7718 still match with it.

For: retail loads the member again for each use and keeps its store after the one to Unknown18, which is volatile. The five
int members beside it (0x04, 0x14, 0x18, 0x1C, 0x20) are already volatile on main. Making Unknown00 or Unknown0C volatile breaks matches.
Against: apart from the memset in unknownSlot1 only the handler uses it, and the rule allows volatile for hardware registers only.
