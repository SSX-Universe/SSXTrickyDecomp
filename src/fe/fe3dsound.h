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

// Descriptive names: the sounds the options screen plays for its entries. 0 to 15 are the widgets' own (Sounds).
enum tFrontEndSound {
    kFESound_SpeakerMode = 16,
    kFESound_SoundPreset = 17,
    kFESound_MasterVolume = 18,
    kFESound_MCSpeechVolume = 19,
    kFESound_CharacterSpeechVolume = 21,
    kFESound_SFXVolume = 22,
    kFESound_ArcadeSFX = 23,
};

// RTTI at 0x2711E8 and 0x271260. Both vtables have 55 slots.
class cFE3DSoundBase {
public:
    virtual ~cFE3DSoundBase() {}
    // Descriptive name: says a front end line (SayFrontEndLine).
    virtual void sayLine(int value) {} // slot 1
    // Descriptive name: says the line of a character.
    virtual void sayCharacterName(signed char value) {} // slot 2
    virtual void func_002714A8(int value) {} // slot 3
    // Descriptive name: says the line of a venue.
    virtual void sayVenueName(signed char value) {} // slot 4
    // Descriptive name: fades the music out over a second.
    virtual void fadeOutMusic() {} // slot 5
    // Descriptive name: goes to the next song.
    virtual void nextSong() {} // slot 6
    // Descriptive name: goes to the previous song.
    virtual void prevSong() {} // slot 7
    virtual void func_00271480() {} // slot 8
    // Descriptive name: plays the menu sound with this number.
    virtual void playSound(int value) {} // slot 9
    // Descriptive name: sets whether the animations' sound events play.
    virtual void enableScriptEvents(int value) {} // slot 10
    // Descriptive name: stops the characters' speech.
    virtual void stopSpeech() {} // slot 11
    virtual void func_00271460(int value) {} // slot 12
    // Descriptive name: the sound of leaving the title screen..
    virtual void playTitleTransition(int value) {} // slot 13
    // Descriptive name: the sound of moving to the character screens..
    virtual void playCharacterTransition(int value) {} // slot 14
    virtual void func_00271448(int value) {} // slot 15
    // Descriptive name: the sound of moving to the DVD content..
    virtual void playDVDContentTransition() {} // slot 16
    // Descriptive name: fades out the sound of a move through the front end..
    virtual void stopTransitionSound() {} // slot 17
    // Descriptive name: resumes the music with the title screen's part.
    virtual void playTitleMusic() {} // slot 18
    // Descriptive name: goes to the part of the music for the choice of the mode.
    virtual void playModeSelectMusic() {} // slot 19
    // Descriptive name: goes to the part of the music for the character screens.
    virtual void playCharacterMusic() {} // slot 20
    // Descriptive name: goes to the part of the music for the event and venue screens.
    virtual void playEventMusic() {} // slot 21
    // Descriptive name: goes to the options' part of the music.
    virtual void playOptionsMusic() {} // slot 22
    // Descriptive name: goes to the part of the music for the DVD content.
    virtual void playDVDContentMusic() {} // slot 23
    virtual void func_00271400() {} // slot 24
    // Descriptive name: plays the sound of the panels that close.
    virtual void playPanelCloseSound() {} // slot 25
    // Descriptive name: plays the sound of the panels that open.
    virtual void playPanelOpenSound() {} // slot 26
    // Descriptive name: starts the jukebox.
    virtual void startJukebox() {} // slot 27
    // Descriptive name: plays a song of the jukebox.
    virtual void playJukeboxSong(int value) {} // slot 28
    // Descriptive name: stops the jukebox's song.
    virtual void stopJukeboxSong() {} // slot 29
    // Descriptive name: whether the jukebox's song is over.
    virtual int isJukeboxSongDone() { return 0; } // slot 30
    // Descriptive name: ends the jukebox.
    virtual void endJukebox() {} // slot 31
    // Descriptive name: drops the music stream's requests and pauses the sound.
    virtual void pauseSound() {} // slot 32
    // Descriptive name: resumes the paused sound.
    virtual void resumeSound() {} // slot 33
    // Descriptive name: applies the player's sound options and starts the menu music.
    virtual void startMenuMusic() {} // slot 34
    // Descriptive name: stops the music and the speech.
    virtual void stopMusicAndSpeech() {} // slot 35
    // Descriptive name: whether the narrator has nothing left to say.
    virtual int isNarratorDone() { return 1; } // slot 36
    // Descriptive name: returns the audio mode, as GetAudioMode does.
    virtual int getAudioMode() { return 0; } // slot 37
    // Descriptive name: sets the audio mode, and restarts the sound system if the mode needs it.
    virtual void setAudioMode(int mode) {} // slot 38
    // Descriptive name: Returns the sound manager's preset.
    virtual int getPreset() { return 0; } // slot 39
    // Descriptive name: Sets the sound manager's preset.
    virtual void setPreset(int value) {} // slot 40
    // Descriptive name: returns the master volume (volume 0, the one given to SNDmastervol).
    virtual float getMasterVolume() { return 0.0f; } // slot 41
    // Descriptive name: sets the master volume (volume 0, the one given to SNDmastervol).
    virtual void setMasterVolume(float value) {} // slot 42
    // Descriptive name: returns the music volume (volume 1, scaled by gMusicScaling).
    virtual float getMusicVolume() { return 0.0f; } // slot 43
    // Descriptive name: sets the music volume (volume 1, scaled by gMusicScaling).
    virtual void setMusicVolume(float value) {} // slot 44
    // Descriptive name: returns the announcer's volume (volume 2, scaled by gPASpchScaling).
    virtual float getAnnouncerVolume() { return 0.0f; } // slot 45
    // Descriptive name: sets the announcer's volume (volume 2, scaled by gPASpchScaling).
    virtual void setAnnouncerVolume(float value) {} // slot 46
    // Descriptive name: returns how much the announcer says.
    virtual float getSpeechAmount() { return 0.0f; } // slot 47
    // Descriptive name: sets how much the announcer says.
    virtual void setSpeechAmount(float value) {} // slot 48
    // Descriptive name: returns the characters' speech volume (volume 3, scaled by gCharSpchScaling).
    virtual float getCharSpeechVolume() { return 0.0f; } // slot 49
    // Descriptive name: sets the characters' speech volume (volume 3, scaled by gCharSpchScaling).
    virtual void setCharSpeechVolume(float value) {} // slot 50
    // Descriptive name: returns the volume of the sound effects (volume 4, scaled by gSFXScaling).
    virtual float getSFXVolume() { return 0.0f; } // slot 51
    // Descriptive name: sets the volume of the sound effects (volume 4, scaled by gSFXScaling).
    virtual void setSFXVolume(float value) {} // slot 52
    // Descriptive name: whether the arcade sounds are on..
    virtual int getArcadeSFX() { return 0; } // slot 53
    // Descriptive name: turns the arcade sounds on or off..
    virtual void setArcadeSFX(int value) {} // slot 54
};

class cFE3DSound : public cFE3DSoundBase {
public:
    cFE3DSound(int value);
    virtual ~cFE3DSound();
    // Descriptive name: says a front end line (SayFrontEndLine).
    virtual void sayLine(int value); // slot 1
    // Descriptive name: says the line of a character.
    virtual void sayCharacterName(signed char value); // slot 2
    virtual void func_002714A8(int value); // slot 3
    // Descriptive name: says the line of a venue.
    virtual void sayVenueName(signed char value); // slot 4
    // Descriptive name: fades the music out over a second.
    virtual void fadeOutMusic(); // slot 5
    // Descriptive name: goes to the next song.
    virtual void nextSong(); // slot 6
    // Descriptive name: goes to the previous song.
    virtual void prevSong(); // slot 7
    virtual void func_00271480(); // slot 8
    // Descriptive name: plays the menu sound with this number.
    virtual void playSound(int value); // slot 9
    // Descriptive name: sets whether the animations' sound events play.
    virtual void enableScriptEvents(int value); // slot 10
    // Descriptive name: stops the characters' speech.
    virtual void stopSpeech(); // slot 11
    virtual void func_00271460(int value); // slot 12
    // Descriptive name: the sound of leaving the title screen..
    virtual void playTitleTransition(int value); // slot 13
    // Descriptive name: the sound of moving to the character screens..
    virtual void playCharacterTransition(int value); // slot 14
    virtual void func_00271448(int value); // slot 15
    // Descriptive name: the sound of moving to the DVD content..
    virtual void playDVDContentTransition(); // slot 16
    // Descriptive name: fades out the sound of a move through the front end..
    virtual void stopTransitionSound(); // slot 17
    // Descriptive name: resumes the music with the title screen's part.
    virtual void playTitleMusic(); // slot 18
    // Descriptive name: goes to the part of the music for the choice of the mode.
    virtual void playModeSelectMusic(); // slot 19
    // Descriptive name: goes to the part of the music for the character screens.
    virtual void playCharacterMusic(); // slot 20
    // Descriptive name: goes to the part of the music for the event and venue screens.
    virtual void playEventMusic(); // slot 21
    // Descriptive name: goes to the options' part of the music.
    virtual void playOptionsMusic(); // slot 22
    // Descriptive name: goes to the part of the music for the DVD content.
    virtual void playDVDContentMusic(); // slot 23
    virtual void func_00271400(); // slot 24
    // Descriptive name: plays the sound of the panels that close.
    virtual void playPanelCloseSound(); // slot 25
    // Descriptive name: plays the sound of the panels that open.
    virtual void playPanelOpenSound(); // slot 26
    // Descriptive name: starts the jukebox.
    virtual void startJukebox(); // slot 27
    // Descriptive name: plays a song of the jukebox.
    virtual void playJukeboxSong(int value); // slot 28
    // Descriptive name: stops the jukebox's song.
    virtual void stopJukeboxSong(); // slot 29
    // Descriptive name: whether the jukebox's song is over.
    virtual int isJukeboxSongDone(); // slot 30
    // Descriptive name: ends the jukebox.
    virtual void endJukebox(); // slot 31
    // Descriptive name: drops the music stream's requests and pauses the sound.
    virtual void pauseSound(); // slot 32
    // Descriptive name: resumes the paused sound.
    virtual void resumeSound(); // slot 33
    // Descriptive name: applies the player's sound options and starts the menu music.
    virtual void startMenuMusic(); // slot 34
    // Descriptive name: stops the music and the speech.
    virtual void stopMusicAndSpeech(); // slot 35
    // Descriptive name: whether the narrator has nothing left to say.
    virtual int isNarratorDone(); // slot 36
    // Descriptive name: returns the audio mode, as GetAudioMode does.
    virtual int getAudioMode(); // slot 37
    // Descriptive name: sets the audio mode, and restarts the sound system if the mode needs it.
    virtual void setAudioMode(int mode); // slot 38
    // Descriptive name: Returns the sound manager's preset.
    virtual int getPreset(); // slot 39
    // Descriptive name: Sets the sound manager's preset.
    virtual void setPreset(int value); // slot 40
    // Descriptive name: returns the master volume (volume 0, the one given to SNDmastervol).
    virtual float getMasterVolume(); // slot 41
    // Descriptive name: sets the master volume (volume 0, the one given to SNDmastervol).
    virtual void setMasterVolume(float value); // slot 42
    // Descriptive name: returns the music volume (volume 1, scaled by gMusicScaling).
    virtual float getMusicVolume(); // slot 43
    // Descriptive name: sets the music volume (volume 1, scaled by gMusicScaling).
    virtual void setMusicVolume(float value); // slot 44
    // Descriptive name: returns the announcer's volume (volume 2, scaled by gPASpchScaling).
    virtual float getAnnouncerVolume(); // slot 45
    // Descriptive name: sets the announcer's volume (volume 2, scaled by gPASpchScaling).
    virtual void setAnnouncerVolume(float value); // slot 46
    // Descriptive name: returns how much the announcer says.
    virtual float getSpeechAmount(); // slot 47
    // Descriptive name: sets how much the announcer says.
    virtual void setSpeechAmount(float value); // slot 48
    // Descriptive name: returns the characters' speech volume (volume 3, scaled by gCharSpchScaling).
    virtual float getCharSpeechVolume(); // slot 49
    // Descriptive name: sets the characters' speech volume (volume 3, scaled by gCharSpchScaling).
    virtual void setCharSpeechVolume(float value); // slot 50
    // Descriptive name: returns the volume of the sound effects (volume 4, scaled by gSFXScaling).
    virtual float getSFXVolume(); // slot 51
    // Descriptive name: sets the volume of the sound effects (volume 4, scaled by gSFXScaling).
    virtual void setSFXVolume(float value); // slot 52
    // Descriptive name: whether the arcade sounds are on..
    virtual int getArcadeSFX(); // slot 53
    // Descriptive name: turns the arcade sounds on or off..
    virtual void setArcadeSFX(int value); // slot 54

    /* 0x04 */ int Unknown04;
};

#endif
