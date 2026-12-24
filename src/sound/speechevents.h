#ifndef SOUND_SPEECHEVENTS_H
#define SOUND_SPEECHEVENTS_H

// The generated sentence functions: each fills in an event from its parameters, bit masks of the choices for a word,
// and returns what the speech library makes of it.
// Descriptive name: Sends the speech event 0.
int AddSpeechEvent0(const int& a, const int& b, const int& c); // the same in sound/speechevents_fe, for event 0
// Descriptive name: queues the name of a trick, by its parts.
int addTrickNameEvent(const int& a, const int& b, const int& c, const int& d, const int& e, int f, int g, const int& h);
// Descriptive name: queues the late grab of a trick.
int addLateGrabEvent(int a);
int func_0022E7C0(const int& a, const int& b, const int& c);
int func_0022E838(const int& a, const int& b, const int& c, const int& d);
int func_0022E8C0();
int func_0022E8F8(const int& a, const int& b, const int& c, const int& d);
int func_0022E980();
// Descriptive name: queues the round an event is in.
int addRoundEvent(const int& a, const int& b, const int& c);
int func_0022EA30(const int& a, const int& b, const int& c);
int func_0022EAA8();
int func_0022EAE0(const int& a);
// Descriptive name: queues the line for a rider who is hit by another.
int addPunchEvent();
int func_0022EB68(const int& a);
// Descriptive name: queues the line for a wipeout.
int addWipeoutEvent(const int& a);
int func_0022EC08();
// Descriptive name: queues the line for a big jump.
int addBigJumpEvent(const int& a);
int func_0022EC90(const int& a);
// Descriptive name: queues the line for a boost that is refused.
int addTurboDenyEvent(const int& a);
// Descriptive name: queues the line for a checkpoint.
int addCheckpointEvent(const int& a, const int& b);
int func_0022ED90();
// Descriptive name: queues the line for the last ten seconds.
int addTenSecondsLeftEvent();
// Descriptive name: queues the line for the end of the time.
int addTimeUpEvent();
// Descriptive name: queues the line for a boost.
int addTurboUseEvent(const int& a);
int func_0022EE88(const int& a);
int func_0022EED8(const int& a);
// Descriptive name: queues a change of the ranking.
int addRankingEvent(const int& a, const int& b, const int& c);
// Descriptive name: queues the introduction of an event.
int addEventIntroEvent(const int& a, const int& b, const int& c);
int func_0022F018(const int& a);
// Descriptive name: queues the line for a full boost bar.
int addUberStartEvent();
// Descriptive name: queues the line for an uber trick that is landed.
int addUberTrickEvent();
int func_0022F0D8(const int& a);
// Descriptive name: queues the line for a rider who gets angry.
int addRiderAngryEvent();
// Descriptive name: queues the line for riders who collide.
int addRiderCollisionEvent(const int& a);
int func_0022F1B0(const int& a);
// Descriptive name: queues the line for the finish line.
int addFinishLineEvent();
int func_0022F238();
int func_0022F270(const int& a);
int func_0022F2C0();
int func_0022F2F8();
// Descriptive name: queues what a rider says to another.
int addRiderToRiderEvent(const int& a, const int& b);
// Descriptive name: queues what a rider says who passes one he is angry at.
int addAngryPassingEvent(const int& a, const int& b);
// Descriptive name: queues what a rider says who passes another.
int addPassingEvent(const int& a, const int& b);
// Descriptive name: queues what a rider says who is passed by one he is angry at.
int addAngryPassedEvent(const int& a, const int& b);
// Descriptive name: queues what a rider says who is passed by another.
int addPassedEvent(const int& a, const int& b);
int func_0022F510(const int& a, const int& b);
int func_0022F570(const int& a, const int& b);
int func_0022F5D0(const int& a);
int func_0022F620(const int& a, const int& b);
int func_0022F680(const int& a, const int& b);
int func_0022F6E0(const int& a);
int func_0022F730(const int& a);
// Descriptive name: queues a rider's good reaction.
int addGoodReactionEvent(const int& a);
// Descriptive name: queues a rider's good reaction, of 0.65 and more.
int addGreatReactionEvent(const int& a);
// Descriptive name: queues a rider's bad reaction.
int addBadReactionEvent(const int& a);
int func_0022F870(const int& a, const int& b);
int func_0022F8D0(const int& a, const int& b);
int func_0022F930(const int& a, const int& b);
int func_0022F990(const int& a);
int func_0022F9E0(const int& a);
// Descriptive name: queues what a rider says at a bump.
int addBumpEvent(const int& a, const int& b);
int func_0022FA90(const int& a);
int func_0022FAE0(const int& a);
int func_0022FB38(const int& a, const int& b);
int func_0022FB90(const int& a, const int& b);
int func_0022FBE8(const int& a, const int& b, const int& c);
int func_0022FC50(const int& a);
int func_0022FCA8(const int& a, const int& b);
// Descriptive name: queues a line that a script asks for.
int addScriptLineEvent(int a);
int func_0022FD48(const int& a, const int& b);
// Descriptive name: queues a line of the narrator, of the numbers from 1000.
int addNarratorLine1000Event(int line, const int& a);
// Descriptive name: queues a line of the narrator, of the numbers from 3000.
int addNarratorLine3000Event(int line, const int& a);
// Descriptive name: queues a line of the narrator, of the numbers from 2000.
int addNarratorLine2000Event(int line, const int& a);
// Descriptive name: queues a line of the narrator, of the numbers from 4000.
int addNarratorLine4000Event(int line, const int& a);
// Descriptive name: queues whom a rider likes or dislikes.
int addRelationsEvent(const int& a, const int& b, const int& c, const int& d);
// Descriptive name: queues the place in a race.
int addRaceResultEvent(const int& a, const int& b, const int& c, const int& d, const int& e);
int func_00230050(const int& a, const int& b, const int& c);
// Descriptive name: queues the medal of a race.
int addRaceMedalEvent(const int& a, const int& b, const int& c, const int& d, const int& e);
int func_00230168(const int& a, const int& b);
// Descriptive name: queues a new record.
int addNewRecordEvent(const int& a, const int& b, const int& c);
int func_00230240(const int& a, const int& b, const int& c, const int& d);
// Descriptive name: queues a track that is now open.
int addTrackUnlockedEvent(const int& a, const int& b);
int func_00230328(const int& a, const int& b);
// Descriptive name: queues a line of a lesson.
int addLessonLineEvent(const int& a, const int& b, const int& c);
// Descriptive name: queues a line on the points to give out.
int addPointDistributionEvent(const int& a, const int& b);
int func_00230460(const int& a);
int func_002304B0(const int& a);
// Descriptive name: queues the result of a showoff.
int addShowoffResultEvent(const int& a, const int& b, const int& c, const int& d, const int& e, const int& f);
int func_002305B0(const int& a, const int& b);
int func_00230610(const int& a);
// Descriptive name: queues a line of the narrator, of the numbers from 6000.
int addNarratorLine6000Event(int line, const int& a);
// Descriptive name: queues how the opponents feel about the player.
int addOpponentMoodEvent(const int& a, const int& b);

// Turn a number into the bit mask that the events above take.
int func_00230720(int value);
int func_00230788(int value);

#endif /* SOUND_SPEECHEVENTS_H */
