#ifndef VIDEO_VIDEOPLAYER_H
#define VIDEO_VIDEOPLAYER_H

// Plays a film with its sound (RTTI name). The functions' names are descriptive.
class cVideoPlayer {
public:
    virtual ~cVideoPlayer() {}
    virtual void play(const char* name, int canSkip) = 0;
    virtual void readInput() = 0; // a button may skip the film
    virtual void showNextPicture(int) = 0; // finishes once the pictures and the sound are over
    virtual int isFinished() = 0;
    virtual int wasSkipped() = 0;
};

// Descriptive name: creates the PS2's video player.
cVideoPlayer* createVideoPlayer();

#endif /* VIDEO_VIDEOPLAYER_H */
