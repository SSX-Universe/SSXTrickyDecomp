#ifndef SOUND_SPEECHEVENTS_H
#define SOUND_SPEECHEVENTS_H

// Descriptive names: the bits an event's parameter picks its lines with. The rider who speaks or is spoken of.
enum tSpeechRider {
    kSpeechRider_Mac = 0x1,
    kSpeechRider_Elise = 0x2,
    kSpeechRider_Zoe = 0x4,
    kSpeechRider_Seeiah = 0x8,
    kSpeechRider_Eddie = 0x10,
    kSpeechRider_JP = 0x20,
    kSpeechRider_Luther = 0x40,
    kSpeechRider_Brodi = 0x80,
    kSpeechRider_Kaori = 0x100,
    kSpeechRider_Marisol = 0x200,
    kSpeechRider_Psymon = 0x400,
    kSpeechRider_Moby = 0x800,
    kSpeechRider_None = 0x2000,
};

// The course.
enum tSpeechTrack {
    kSpeechTrack_MerquryCity = 0x1,
    kSpeechTrack_Snowdream = 0x2,
    kSpeechTrack_Mesablanca = 0x4,
    kSpeechTrack_ElysiumAlps = 0x8,
    kSpeechTrack_Garibaldi = 0x10,
    kSpeechTrack_TokyoMegaplex = 0x20,
    kSpeechTrack_AlohaIceJam = 0x40,
    kSpeechTrack_Pipedream = 0x80,
    kSpeechTrack_Alaska = 0x100,
    kSpeechTrack_Untracked = 0x200,
};

// The language of the line.
enum tSpeechLanguage {
    kSpeechLanguage_English = 0x1,
    kSpeechLanguage_German = 0x2,
    kSpeechLanguage_Japanese = 0x4,
    kSpeechLanguage_French = 0x8,
};

// The medal that was won.
enum tSpeechMedal {
    kSpeechMedal_None = 0x1,
    kSpeechMedal_Bronze = 0x2,
    kSpeechMedal_Silver = 0x4,
    kSpeechMedal_Gold = 0x8,
};

// How the others feel about the player: many means two or more of them, divided that both are many.
enum tSpeechMood {
    kSpeechMood_ManyCalm = 0x1,
    kSpeechMood_NoneAngry = 0x2,
    kSpeechMood_ManyAngry = 0x4,
    kSpeechMood_NoneCalm = 0x8,
    kSpeechMood_Divided = 0x10,
};

// Where the player finished.
enum tSpeechPlace {
    kSpeechPlace_First = 0x1,
    kSpeechPlace_Second = 0x2,
    kSpeechPlace_Third = 0x4,
    kSpeechPlace_Fourth = 0x8,
    kSpeechPlace_Fifth = 0x10,
    kSpeechPlace_Last = 0x20,
};

// What an event is: the bit for any event goes with the others.
enum tSpeechEvent {
    kSpeechEvent_Any = 0x1,
    kSpeechEvent_Single = 0x2,
    kSpeechEvent_Circuit = 0x4,
};

// Whether an event is a race or a showoff.
enum tSpeechEventType {
    kSpeechEventType_Race = 0x1,
    kSpeechEventType_Showoff = 0x2,
};

// The round an event is in: the bit for any round goes with the others.
enum tSpeechRound {
    kSpeechRound_Any = 0x1,
    kSpeechRound_First = 0x2, // a quarter-final, or a single event
    kSpeechRound_SemiFinal = 0x4,
    kSpeechRound_Final = 0x8,
    kSpeechRound_FinalAlohaIceJam = 0x10,
    kSpeechRound_Showoff = 0x20,
    kSpeechRound_ShowoffPipedream = 0x40,
    kSpeechRound_CircuitRace = 0x200, // with the round
    kSpeechRound_CircuitShowoff = 0x400,
};

// What brought points, a multiplier or time.
enum tSpeechScore {
    kSpeechScore_AirTime = 0x1,
    kSpeechScore_CheckpointTime = 0x4,
    kSpeechScore_Times2 = 0x8,
    kSpeechScore_Times3 = 0x10,
    kSpeechScore_Times5 = 0x20,
    kSpeechScore_Knockdown = 0x40,
};

// How a rider gets on with the one they run into.
enum tSpeechRelation {
    kSpeechRelation_Neutral = 0x1,
    kSpeechRelation_Rival = 0x2,
    kSpeechRelation_Friend = 0x4,
};

// The generated sentence functions: each fills in an event from its parameters, bit masks of the choices for a word,
// and returns what the speech library makes of it. The names of files in the comments
// are the sentence files' on the disc (data/audio/speech.big); its event tables (Events.evt) say which file an event's
// lines are from. Those without a name have no caller, in retail either, and their files have only numbers.
// Descriptive name: Sends the speech event 0.
// The one in sound/speechevents_fe.
int AddSpeechEvent0(const int& choice1, const int& choice2, const int& language);
// Descriptive name: queues the name of a trick, by its parts.
int addTrickNameEvent(const int& spin, const int& rail, const int& flip, const int& offAxisFlip,
    const int& flipCount, int grabLine, int specialLine, const int& side);
// Descriptive name: queues the late grab of a trick.
int addLateGrabEvent(int line);
// Descriptive name: queues a line of Sweet and Takeoff. No caller found.
int addSweetTakeoffEvent(const int& choice1, const int& choice2, const int& choice3);
// Descriptive name: queues a line of Land. No caller found.
int addLandEvent(const int& choice1, const int& choice2, const int& choice3, const int& choice4);
// Descriptive name: the line for a trick done before.
int addRepeatedTrickEvent();
// Descriptive name: the remark before a trick's name.
int addTrickRemarkEvent(const int& choice1, const int& choice2, const int& choice3, const int& choice4);
// Descriptive name: queues a line of Go. No caller found.
int addGoEvent();
// Descriptive name: queues the round an event is in.
int addRoundEvent(const int& eventKind, const int& kind, const int& round);
// Descriptive name: introduces the first round of a circuit's event.
int addFirstRoundEvent(const int& eventKind, const int& track, const int& kind);
// Descriptive name: queues a line of Pass. No caller found.
int addPassEvent();
// Descriptive name: queues a line of Positioning. No caller found.
int addPositioningEvent(const int& choice);
// Descriptive name: queues the line for a rider who is hit by another.
int addPunchEvent();
// Descriptive name: queues a line of RideAproach. No caller found.
int addRideApproachEvent(const int& choice);
// Descriptive name: queues the line for a wipeout.
int addWipeoutEvent(const int& rank);
// Descriptive name: queues a line of Slow. No caller found.
int addSlowEvent();
// Descriptive name: queues the line for a big jump.
int addBigJumpEvent(const int& choice);
// Descriptive name: the line for a combo, by its size.
int addComboEvent(const int& choice);
// Descriptive name: queues the line for a boost that is refused.
int addTurboDenyEvent(const int& choice);
// Descriptive name: queues the line for a checkpoint.
int addCheckpointEvent(const int& choice1, const int& choice2);
// Descriptive name: queues a line of CheckPoint_Record. No caller found.
int addCheckpointRecordEvent();
// Descriptive name: queues the line for the last ten seconds.
int addTenSecondsLeftEvent();
// Descriptive name: queues the line for the end of the time.
int addTimeUpEvent();
// Descriptive name: queues the line for a boost.
int addTurboUseEvent(const int& choice);
// Descriptive name: queues the line for a speed boost.
int addSpeedBoostEvent(const int& choice);
// Descriptive name: queues a line of Boost_Icon, as addSpeedBoostEvent does.
int addBoostIconEvent(const int& choice);
// Descriptive name: queues a change of the ranking.
int addRankingEvent(const int& player, const int& ranking, const int& size);
// Descriptive name: queues the introduction of an event.
int addEventIntroEvent(const int& eventKind, const int& track, const int& kind);
// Descriptive name: queues a line of Checkpoint_TimeAttack. No caller found.
int addCheckpointTimeAttackEvent(const int& choice);
// Descriptive name: queues the line for a full boost bar.
int addUberStartEvent();
// Descriptive name: queues the line for an uber trick that is landed.
int addUberTrickEvent();
// Descriptive name: the line for a multiplier, a time or other points.
int addScoreLineEvent(const int& choice);
// Descriptive name: queues the line for a rider who gets angry.
int addRiderAngryEvent();
// Descriptive name: queues the line for riders who collide.
int addRiderCollisionEvent(const int& relation);
// Descriptive name: queues the line for the start of a shortcut, path event 19 (choice 1) or 20 (choice 2).
int addShortcutStartEvent(const int& choice);
// Descriptive name: queues the line for a rider who is put back on the path, of MS_Shortcut_Reset.
int addResetEvent();
// Descriptive name: queues the line for a shortcut that is done, path event 21.
int addShortcutCompleteEvent();
// Descriptive name: a remark in a show-off, after a trick or a wipeout.
int addShowoffRemarkEvent(const int& choice);
// Descriptive name: queues a line of Land_TrickAttack. No caller found.
int addLandTrickAttackEvent();
// Descriptive name: queues the line for a big jump of the path, path event 22.
int addPathBigJumpEvent();
// Descriptive name: queues what a rider says to another.
int addRiderToRiderEvent(const int& speaker, const int& listener);
// Descriptive name: queues what a rider says who passes one they are angry at.
int addAngryPassingEvent(const int& speaker, const int& listener);
// Descriptive name: queues what a rider says who passes another.
int addPassingEvent(const int& speaker, const int& listener);
// Descriptive name: queues what a rider says who is passed by one they are angry at.
int addAngryPassedEvent(const int& speaker, const int& listener);
// Descriptive name: queues what a rider says who is passed by another.
int addPassedEvent(const int& speaker, const int& listener);
int func_0022F510(const int& choice1, const int& choice2);
int func_0022F570(const int& choice1, const int& choice2);
// Descriptive name: a rider's words when bumped into a spin.
int addBumpedEvent(const int& speaker);
// Descriptive name: a rider's words when hurt.
int addHurtEvent(const int& speaker, const int& line);
// Descriptive name: the other words of a rider who is hurt.
int addHurtEvent2(const int& speaker, const int& line);
// Descriptive name: queues a rider's remark on a long flight they didn't jump for.
int addNaturalAirEvent(const int& speaker);
// Descriptive name: queues a rider's remark on their long jump.
int addLongJumpEvent(const int& speaker);
// Descriptive name: queues a rider's good reaction.
int addGoodReactionEvent(const int& speaker);
// Descriptive name: queues a rider's good reaction, of 0.65 and more.
int addGreatReactionEvent(const int& speaker);
// Descriptive name: queues a rider's bad reaction.
int addBadReactionEvent(const int& speaker);
int func_0022F870(const int& choice1, const int& choice2);
int func_0022F8D0(const int& choice1, const int& choice2);
int func_0022F930(const int& choice1, const int& choice2);
int func_0022F990(const int& choice);
int func_0022F9E0(const int& choice);
// Descriptive name: queues what a rider says at a bump.
int addBumpEvent(const int& speaker, const int& line);
int func_0022FA90(const int& choice);
int func_0022FAE0(const int& choice);
int func_0022FB38(const int& choice1, const int& choice2);
int func_0022FB90(const int& choice1, const int& choice2);
int func_0022FBE8(const int& choice1, const int& choice2, const int& choice3);
int func_0022FC50(const int& choice);
int func_0022FCA8(const int& choice1, const int& choice2);
// Descriptive name: queues a line that a script asks for.
int addScriptLineEvent(int line);
// Descriptive name: queues a line of Championship_Intro_01. No caller found.
int addChampionshipIntroEvent(const int& choice1, const int& choice2);
// Descriptive name: queues a line of the narrator, of the numbers from 1000.
int addNarratorLine1000Event(int line, const int& language);
// Descriptive name: queues a line of the narrator, of the numbers from 3000.
int addNarratorLine3000Event(int line, const int& language);
// Descriptive name: queues a line of the narrator, of the numbers from 2000.
int addNarratorLine2000Event(int line, const int& language);
// Descriptive name: queues a line of the narrator, of the numbers from 4000.
int addNarratorLine4000Event(int line, const int& language);
// Descriptive name: queues whom a rider likes or dislikes.
int addRelationsEvent(const int& track, const int& others, const int& speaker, const int& language);
// Descriptive name: queues the place in a race.
int addRaceResultEvent(const int& position, const int& choice2, const int& language, const int& record,
    const int& choice5);
// Descriptive name: queues a line of End_Race_Repeat_Win_01. No caller found.
int addRepeatWinEvent(const int& choice1, const int& choice2, const int& choice3);
// Descriptive name: queues the medal of a race.
int addRaceMedalEvent(const int& medal, const int& choice2, const int& language, const int& record, const int& choice5);
// Descriptive name: queues the rider who attacked the player most in the race.
int addTopAttackerEvent(const int& rider, const int& language);
// Descriptive name: queues a new record.
int addNewRecordEvent(const int& eventKind, const int& list, const int& language);
// Descriptive name: queues a line of Proceed_Next_Level_01, for the results of a circuit's race or showoff.
int addNextLevelEvent(const int& choice1, const int& choice2, const int& language, const int& choice4);
// Descriptive name: queues a track that is now open.
int addTrackUnlockedEvent(const int& track, const int& language);
// Descriptive name: queues a line of Championship_Win_01. No caller found.
int addChampionshipWinEvent(const int& choice1, const int& choice2);
// Descriptive name: queues a line of a lesson.
int addLessonLineEvent(const int& eventKind, const int& language, const int& choice3);
// Descriptive name: queues a line on the points to give out.
int addPointDistributionEvent(const int& stat, const int& language);
// Descriptive name: queues a line of Game_Finish_01. No caller found.
int addGameFinishEvent(const int& choice);
// Descriptive name: queues a line of Final_Showdown_01. No caller found.
int addFinalShowdownEvent(const int& choice);
// Descriptive name: queues the result of a showoff.
int addShowoffResultEvent(const int& medal, const int& choice2, const int& language, const int& record,
    const int& choice5, const int& choice6);
// Descriptive name: queues a line of End_Race_Followup_01. No caller found.
int addRaceFollowupEvent(const int& choice1, const int& choice2);
// Descriptive name: a line of the narrator's fifth thousand.
int addNarratorLine5000Event(const int& choice);
// Descriptive name: queues a line of the narrator, of the numbers from 6000.
int addNarratorLine6000Event(int line, const int& language);
// Descriptive name: queues how the opponents feel about the player.
int addOpponentMoodEvent(const int& mood, const int& language);

// Turn a number into the bit mask that the events above take.
int func_00230720(int value);
// Descriptive name: the bit of a choice from 0 to 3, 0 for others. No caller found.
int getChoiceBit(int value);

#endif /* SOUND_SPEECHEVENTS_H */
