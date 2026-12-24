int PATH_destroy(int trackhandle)
{
    PATHTRACK* track = 0;
    int left;
    if (D_003495D0 == 0 || D_003495D3 >= 0) {
        return 0;
    }
    for (int i = 0; i < 4; i++) {
        if ((trackhandle & (0x1000000 << i)) && PATHI_switchproject(i) >= 0) {
            for (int j = 0; j < 24; j++) {
                track = D_003495C8->Tracks[j];
                if (track && ((trackhandle >> j) & 1)) {
                    int player = track->Sound;
                    D_003495C8->Tracks[j] = 0;
                    func_00223450(player);
                    if (PATH_numtracks(0x1000000 << i) == 0) {
                        D_003495C8->Map = 0;
                    }
                    goto done;
                }
            }
        }
    }
done:
    left = PATH_numtracks(0x0F000000);
    if (D_003495D0 != 0 && left == 0) {
        func_00223710();
    }
    D_003495C8 = 0;
    D_003495D3 = -1;
    return reinterpret_cast<int>(track);
}
