#ifndef VIDEO_VIDEOPLAYER_H
#define VIDEO_VIDEOPLAYER_H

class cVideoPlayer {
public:
    virtual ~cVideoPlayer();
    virtual void unknownSlot1(const char* name, int value) = 0;
    virtual void unknownSlot2() = 0;
    virtual void unknownSlot3(int value) = 0;
    virtual int unknownSlot4() = 0;
    virtual int unknownSlot5() = 0;
};

cVideoPlayer* func_002B9FD8();

#endif /* VIDEO_VIDEOPLAYER_H */
