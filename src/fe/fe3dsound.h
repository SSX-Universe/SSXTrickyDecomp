#ifndef FE_FE3DSOUND_H
#define FE_FE3DSOUND_H

#include "sound/bxaudio.h"

// Descriptive names, after the screen or the entry that says each one: the announcer's lines in the menus, in kFrontEndLines'
// order. The numbers left out have no known meaning.
enum tFrontEndLineId {
    kFELine_None = -1,
    kFELine_Title = 0,
    kFELine_StartGame = 1,
    kFELine_DVDContent = 2,
    kFELine_SelectMode = 3,
    kFELine_SingleEvent = 4,
    kFELine_WorldCircuit = 5,
    kFELine_Practice = 6,
    kFELine_SelectEvent = 7,
    kFELine_Race = 8,
    kFELine_ShowOff = 9,
    kFELine_FreeRide = 10,
    kFELine_TrickTutorial = 11,
    kFELine_TimeChallenge = 12,
    kFELine_SelectNumPlayers = 13,
    kFELine_OnePlayer = 14,
    kFELine_TwoPlayers = 15,
    kFELine_SelectCharacter = 16,
    kFELine_Mac = 17,
    kFELine_Moby = 18,
    kFELine_Kaori = 19,
    kFELine_Luther = 20,
    kFELine_Eddie = 21,
    kFELine_JP = 22,
    kFELine_Marisol = 23,
    kFELine_Elise = 24,
    kFELine_Zoe = 25,
    kFELine_Psymon = 26,
    kFELine_Seeiah = 27,
    kFELine_Brodi = 28,
    kFELine_ModifyCharacter = 29,
    kFELine_Outfit = 30,
    kFELine_Board = 31,
    kFELine_RiderProfile = 32,
    kFELine_TrickBook = 34,
    kFELine_UserName = 35,
    kFELine_Options = 36,
    kFELine_GameOptions = 37,
    kFELine_SoundOptions = 38,
    kFELine_ControllerOptions = 39,
    kFELine_Credits = 41,
    kFELine_SelectDifficulty = 43,
    kFELine_Easy = 44,
    kFELine_Medium = 45,
    kFELine_Hard = 46,
    kFELine_SelectVenue = 47,
    kFELine_Garibaldi = 48,
    kFELine_Snowdream = 49,
    kFELine_ElysiumAlps = 50,
    kFELine_Mesablanca = 51,
    kFELine_MerquryCity = 52,
    kFELine_TokyoMegaplex = 53,
    kFELine_AlohaIceJam = 54,
    kFELine_Alaska = 55,
    kFELine_Untracked = 56,
    kFELine_Pipedream = 57,
    kFELine_DVDSSX = 58,
    kFELine_DVDTracks = 59,
    kFELine_DVDTricks = 60,
    kFELine_DVDCharacters = 61,
    kFELine_DVDVoices = 62,
    kFELine_DVDMusic = 63,
    kFELine_DVDAudio = 64,
    kFELine_DVDJukebox = 65,
    kFELine_DVDDemos = 66,
    kFELine_VoiceMac = 67,
    kFELine_VoiceMoby = 68,
    kFELine_VoiceLuther = 70,
    kFELine_VoiceEddie = 71,
    kFELine_VoiceMarisol = 73,
    kFELine_VoiceElise = 74,
    kFELine_VoiceZoe = 75,
    kFELine_VoicePsymon = 76,
    kFELine_VoiceSeeiah = 77,
    kFELine_VoiceBrodi = 78,
};

// The front end's sound as the screens see it (RTTI name).
class cFE3DSoundBase {
public:
    virtual ~cFE3DSoundBase() {}
    // Descriptive name: says a front end line (SayFrontEndLine).
    virtual void sayLine(int line) {}
    // Descriptive name: says the line of a character.
    virtual void sayCharacterName(signed char rider) {}
    // Descriptive name: ends the music when the player has chosen a venue. The argument isn't used.
    virtual void playVenueChosen(int unused) {}
    // Descriptive name: says the line of a venue.
    virtual void sayVenueName(signed char venue) {}
    // Descriptive name: fades the music out over a second.
    virtual void fadeOutMusic() {}
    // Descriptive name: goes to the next song.
    virtual void nextSong() {}
    // Descriptive name: goes to the previous song.
    virtual void prevSong() {}
    // Calls an empty function of the audio manager. No screen uses it.
    virtual void func_00271480() {}
    // Descriptive name: plays the menu sound with this number.
    virtual void playSound(int sound) {}
    // Descriptive name: sets whether the animations' sound events play.
    virtual void enableScriptEvents(int on) {}
    // Descriptive name: stops the characters' speech.
    virtual void stopSpeech() {}
    // Descriptive names: the sounds of a move between the screens, forward or back. Those of the ways back are empty in retail.
    // The one to the title screen, which has a way back only.
    virtual void playReturnToTitle(int forward) {}
    // From the title screen to the choice of the mode.
    virtual void playTitleTransition(int forward) {}
    // To the character screens.
    virtual void playCharacterTransition(int forward) {}
    // To the choice of the venue.
    virtual void playVenueTransition(int forward) {}
    // Descriptive name: the sound of moving to the DVD content.
    virtual void playDVDContentTransition() {}
    // Descriptive name: fades out the sound of a move through the front end.
    virtual void stopTransitionSound() {}
    // Descriptive name: resumes the music with the title screen's part.
    virtual void playTitleMusic() {}
    // Descriptive name: goes to the part of the music for the choice of the mode.
    virtual void playModeSelectMusic() {}
    // Descriptive name: goes to the part of the music for the character screens.
    virtual void playCharacterMusic() {}
    // Descriptive name: goes to the part of the music for the event and venue screens.
    virtual void playEventMusic() {}
    // Descriptive name: goes to the options' part of the music.
    virtual void playOptionsMusic() {}
    // Descriptive name: goes to the part of the music for the DVD content.
    virtual void playDVDContentMusic() {}
    // Descriptive name: fades the song out, with a sound.
    virtual void fadeOutWithSound() {}
    // Descriptive name: plays the sound of the panels that close.
    virtual void playPanelCloseSound() {}
    // Descriptive name: plays the sound of the panels that open.
    virtual void playPanelOpenSound() {}
    // Descriptive name: starts the jukebox.
    virtual void startJukebox() {}
    // Descriptive name: plays a song of the jukebox.
    virtual void playJukeboxSong(int song) {}
    // Descriptive name: stops the jukebox's song.
    virtual void stopJukeboxSong() {}
    // Descriptive name: whether the jukebox's song is over.
    virtual int isJukeboxSongDone() { return 0; }
    // Descriptive name: ends the jukebox.
    virtual void endJukebox() {}
    // Descriptive name: drops the music stream's requests and pauses the sound.
    virtual void pauseSound() {}
    // Descriptive name: resumes the paused sound.
    virtual void resumeSound() {}
    // Descriptive name: applies the player's sound options and starts the menu music.
    virtual void startMenuMusic() {}
    // Descriptive name: stops the music and the speech.
    virtual void stopMusicAndSpeech() {}
    // Descriptive name: whether the narrator has nothing left to say.
    virtual int isNarratorDone() { return 1; }
    // Descriptive name: returns the audio mode, as GetAudioMode does.
    virtual int getAudioMode() { return 0; }
    // Descriptive name: sets the audio mode, and restarts the sound system if the mode needs it.
    virtual void setAudioMode(int mode) {}
    // Descriptive name: Returns the sound manager's preset.
    virtual int getPreset() { return 0; }
    // Descriptive name: Sets the sound manager's preset.
    virtual void setPreset(int preset) {}
    // Descriptive name: returns the master volume (volume 0, the one given to SNDmastervol).
    virtual float getMasterVolume() { return 0.0f; }
    // Descriptive name: sets the master volume (volume 0, the one given to SNDmastervol).
    virtual void setMasterVolume(float volume) {}
    // Descriptive name: returns the music volume (volume 1, scaled by gMusicScaling).
    virtual float getMusicVolume() { return 0.0f; }
    // Descriptive name: sets the music volume (volume 1, scaled by gMusicScaling).
    virtual void setMusicVolume(float volume) {}
    // Descriptive name: returns the announcer's volume (volume 2, scaled by gPASpchScaling).
    virtual float getAnnouncerVolume() { return 0.0f; }
    // Descriptive name: sets the announcer's volume (volume 2, scaled by gPASpchScaling).
    virtual void setAnnouncerVolume(float volume) {}
    // Descriptive name: returns how much the announcer says.
    virtual float getSpeechAmount() { return 0.0f; }
    // Descriptive name: sets how much the announcer says.
    virtual void setSpeechAmount(float amount) {}
    // Descriptive name: returns the characters' speech volume (volume 3, scaled by gCharSpchScaling).
    virtual float getCharSpeechVolume() { return 0.0f; }
    // Descriptive name: sets the characters' speech volume (volume 3, scaled by gCharSpchScaling).
    virtual void setCharSpeechVolume(float volume) {}
    // Descriptive name: returns the volume of the sound effects (volume 4, scaled by gSFXScaling).
    virtual float getSFXVolume() { return 0.0f; }
    // Descriptive name: sets the volume of the sound effects (volume 4, scaled by gSFXScaling).
    virtual void setSFXVolume(float volume) {}
    // Descriptive name: whether the arcade sounds are on.
    virtual int getArcadeSFX() { return 0; }
    // Descriptive name: turns the arcade sounds on or off.
    virtual void setArcadeSFX(int on) {}
};

// The front end's sound (RTTI name): it hands everything on to the audio manager. The functions are described above.
class cFE3DSound : public cFE3DSoundBase {
public:
    cFE3DSound(int soundSet);
    virtual ~cFE3DSound();
    virtual void sayLine(int line);
    virtual void sayCharacterName(signed char rider);
    virtual void playVenueChosen(int unused);
    virtual void sayVenueName(signed char venue);
    virtual void fadeOutMusic();
    virtual void nextSong();
    virtual void prevSong();
    virtual void func_00271480();
    virtual void playSound(int sound);
    virtual void enableScriptEvents(int on);
    virtual void stopSpeech();
    virtual void playReturnToTitle(int forward);
    virtual void playTitleTransition(int forward);
    virtual void playCharacterTransition(int forward);
    virtual void playVenueTransition(int forward);
    virtual void playDVDContentTransition();
    virtual void stopTransitionSound();
    virtual void playTitleMusic();
    virtual void playModeSelectMusic();
    virtual void playCharacterMusic();
    virtual void playEventMusic();
    virtual void playOptionsMusic();
    virtual void playDVDContentMusic();
    virtual void fadeOutWithSound();
    virtual void playPanelCloseSound();
    virtual void playPanelOpenSound();
    virtual void startJukebox();
    virtual void playJukeboxSong(int song);
    virtual void stopJukeboxSong();
    virtual int isJukeboxSongDone();
    virtual void endJukebox();
    virtual void pauseSound();
    virtual void resumeSound();
    virtual void startMenuMusic();
    virtual void stopMusicAndSpeech();
    virtual int isNarratorDone();
    virtual int getAudioMode();
    virtual void setAudioMode(int mode);
    virtual int getPreset();
    virtual void setPreset(int preset);
    virtual float getMasterVolume();
    virtual void setMasterVolume(float volume);
    virtual float getMusicVolume();
    virtual void setMusicVolume(float volume);
    virtual float getAnnouncerVolume();
    virtual void setAnnouncerVolume(float volume);
    virtual float getSpeechAmount();
    virtual void setSpeechAmount(float amount);
    virtual float getCharSpeechVolume();
    virtual void setCharSpeechVolume(float volume);
    virtual float getSFXVolume();
    virtual void setSFXVolume(float volume);
    virtual int getArcadeSFX();
    virtual void setArcadeSFX(int on);

    /* 0x04 */ int SoundSet; // which of the two sets of the characters' lines is loaded
};

#endif
