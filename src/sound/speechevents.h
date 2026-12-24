#ifndef SOUND_SPEECHEVENTS_H
#define SOUND_SPEECHEVENTS_H

// The generated sentence functions: each fills in an event from its parameters, bit masks of the choices for a word,
// and returns what the speech library makes of it.
// Descriptive name: Sends the speech event 0.
int AddSpeechEvent0(const int& a, const int& b, const int& c); // the same in sound/speechevents_fe, for event 0
int func_0022E6A8(const int& a, const int& b, const int& c, const int& d, const int& e, int f, int g, const int& h);
int func_0022E778(int a);
int func_0022E7C0(const int& a, const int& b, const int& c);
int func_0022E838(const int& a, const int& b, const int& c, const int& d);
int func_0022E8C0();
int func_0022E8F8(const int& a, const int& b, const int& c, const int& d);
int func_0022E980();
int func_0022E9B8(const int& a, const int& b, const int& c);
int func_0022EA30(const int& a, const int& b, const int& c);
int func_0022EAA8();
int func_0022EAE0(const int& a);
int func_0022EB30();
int func_0022EB68(const int& a);
int func_0022EBB8(const int& a);
int func_0022EC08();
int func_0022EC40(const int& a);
int func_0022EC90(const int& a);
int func_0022ECE0(const int& a);
int func_0022ED30(const int& a, const int& b);
int func_0022ED90();
int func_0022EDC8();
int func_0022EE00();
int func_0022EE38(const int& a);
int func_0022EE88(const int& a);
int func_0022EED8(const int& a);
int func_0022EF28(const int& a, const int& b, const int& c);
int func_0022EFA0(const int& a, const int& b, const int& c);
int func_0022F018(const int& a);
int func_0022F068();
int func_0022F0A0();
int func_0022F0D8(const int& a);
int func_0022F128();
int func_0022F160(const int& a);
int func_0022F1B0(const int& a);
int func_0022F200();
int func_0022F238();
int func_0022F270(const int& a);
int func_0022F2C0();
int func_0022F2F8();
int func_0022F330(const int& a, const int& b);
int func_0022F390(const int& a, const int& b);
int func_0022F3F0(const int& a, const int& b);
int func_0022F450(const int& a, const int& b);
int func_0022F4B0(const int& a, const int& b);
int func_0022F510(const int& a, const int& b);
int func_0022F570(const int& a, const int& b);
int func_0022F5D0(const int& a);
int func_0022F620(const int& a, const int& b);
int func_0022F680(const int& a, const int& b);
int func_0022F6E0(const int& a);
int func_0022F730(const int& a);
int func_0022F780(const int& a);
int func_0022F7D0(const int& a);
int func_0022F820(const int& a);
int func_0022F870(const int& a, const int& b);
int func_0022F8D0(const int& a, const int& b);
int func_0022F930(const int& a, const int& b);
int func_0022F990(const int& a);
int func_0022F9E0(const int& a);
int func_0022FA30(const int& a, const int& b);
int func_0022FA90(const int& a);
int func_0022FAE0(const int& a);
int func_0022FB38(const int& a, const int& b);
int func_0022FB90(const int& a, const int& b);
int func_0022FBE8(const int& a, const int& b, const int& c);
int func_0022FC50(const int& a);
int func_0022FCA8(const int& a, const int& b);
int func_0022FD00(int a);
int func_0022FD48(const int& a, const int& b);
int func_0022FDA8(int line, const int& a);
int func_0022FE08(int line, const int& a);
int func_0022FE68(int line, const int& a);
int func_0022FEC8(int line, const int& a);
int func_0022FF28(const int& a, const int& b, const int& c, const int& d);
int func_0022FFB0(const int& a, const int& b, const int& c, const int& d, const int& e);
int func_00230050(const int& a, const int& b, const int& c);
int func_002300C8(const int& a, const int& b, const int& c, const int& d, const int& e);
int func_00230168(const int& a, const int& b);
int func_002301C8(const int& a, const int& b, const int& c);
int func_00230240(const int& a, const int& b, const int& c, const int& d);
int func_002302C8(const int& a, const int& b);
int func_00230328(const int& a, const int& b);
int func_00230388(const int& a, const int& b, const int& c);
int func_00230400(const int& a, const int& b);
int func_00230460(const int& a);
int func_002304B0(const int& a);
int func_00230500(const int& a, const int& b, const int& c, const int& d, const int& e, const int& f);
int func_002305B0(const int& a, const int& b);
int func_00230610(const int& a);
int func_00230660(int line, const int& a);
int func_002306C0(const int& a, const int& b);

// Turn a number into the bit mask that the events above take.
int func_00230720(int value);
int func_00230788(int value);

#endif /* SOUND_SPEECHEVENTS_H */
