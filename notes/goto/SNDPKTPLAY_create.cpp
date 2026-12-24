int SNDPKTPLAY_create(void (*preleasefunc)(void* data, void* clientdata),
                      void (*pframesfunc)(int chan, int frames, void* clientdata), void* pclientdata, void* mem,
                      int memsize)
{
    int handle;

    SNDSYS_entercritical();
    for (int i = 0; i < D_00350FB8.sso.set.maxstreams; i++) {
        if (D_00358C38[i] == 0) {
            handle = i;
            goto found;
        }
    }
    SNDSYS_leavecritical();
    return -9;
found:
    if (SNDPLATFORM_packetplaycreate(handle, mem) < 0) {
        SNDSYS_leavecritical();
        return -6;
    }
    void* platformmem = mem;
    mem = static_cast<char*>(mem) + SNDPLATFORM_packetoverhead();
    memsize -= SNDPLATFORM_packetoverhead();
    SNDPACKETCHAN* pc = static_cast<SNDPACKETCHAN*>(mem);
    pc->maxpackets = static_cast<unsigned int>(memsize - 0x7C) >> 5;
    pc->pplatformmem = platformmem;
    pc->preleasefunc = preleasefunc;
    pc->pframesfunc = pframesfunc;
    pc->pclientdata = pclientdata;
    pc->shandle = -1;
    D_00358C38[handle] = pc;
    SNDSYS_leavecritical();
    return handle;
}
