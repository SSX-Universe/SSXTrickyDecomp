#ifndef SPCH_INTERNAL_H
#define SPCH_INTERNAL_H

#include "spch.h"
#include "lib/spch/spchpriv.h"

struct EventDat;
struct EventKey;
struct EventSpec;
struct PhraseKey;
struct PhrasePickInfo;
struct RuleTable;
struct SampleRequest;
struct SentencePickInfo;
struct UnkEventRec;
struct UnkIdList;
struct UnkSlotRef;
struct VoxDat;
struct VoxPhrase;
struct VoxSentence;

extern "C" {
unsigned short* iSPCH_FindEvent(EventKey* key);
void SPCH_AddEventV(int first, int count, ...);
void SPCH_ClearEventQueue(void);
void SPCH_PlayLastEvent(int index);
int iSPCH_AddEvent(int* data);
int iSPCH_ChooseSingleSentence(int index);
int iSPCH_BindData(VoxDat* bank, int key);
int SPCH_AddEventDB(VoxDat* bank, unsigned int key);
int SPCH_ResolveData(VoxDat* bank);
void iSPCH_InitBanks(void);
void iSPCH_DisposeBanks(void);
VOXBANKHDR* SPCH_GetBankPtr(int index);
int func_002BB110(void);
int iSPCH_FindBank(unsigned short id);
int iSPCH_FindSubBank(unsigned short id, unsigned short subId);
int iSPCH_TestSubBankBounds(int index, unsigned int value);
void iSPCHBank_AddToQueue(VOXBANKHDR* slot, int value);
int iSPCHBank_GetSampleTimeInQueue(VOXBANKHDR* slot, int value);
int SPCH_Choose(int);
int iSPCH_PlayChosen(int);
int iSPCH_OneChosen(int a);
unsigned int SPCHEXT_gettick(void);
void iSPCH_ClearEvent(unsigned int index);
unsigned short* iSPCH_SearchEventDat(VoxDat* b, unsigned int id);
int iSPCH_FindEventDatInfo(EventKey* key, EventDat** out);
int func_002BB700(EventKey* key, int* out);
int iSPCH_GetDatID(EventKey* key, int* out);
int iSPCH_GetFilterLength(EventKey* key);
void iSPCH_InitEventQueue(void);
int iSPCH_FindEventSlot(unsigned int level, int slot, int flag);
int iSPCH_CheckLastEventIndex(int index);
void iSPCH_InitFollowData(UnkIdList* list);
int iSPCH_EventInFollowGroup(unsigned short id, UnkIdList* list);
int SPCH_GetEventCount(int index);
int iSPCH_Callback_EventRule(int a);
void SPCH_PlaySpeech(void);
int SPCH_ChooseSpeech(void);
void SPCH_SetFilter(int value, int index);
void SPCH_GetEventDatInfo(VoxDat* bank, int* a, int* b);
void func_002BC750(int key, int value);
int func_002BC768(int key);
void func_002BC788(void);
void iSPCH_InitEventDat(void);
void iSPCH_InitInGame(void);
void SPCH_InitRuleCallbacks(int a, int b);
void func_002BAEB8(void);
void func_002BAED0(void);
void SPCH_InitReparmCallback(int callback);
void SPCH_InitEventRuleCallback(int callback);
int iSPCH_Rand(int range, int tag);
int iSPCH_GetPhraseBank(PhraseKey* key, unsigned int* table, UnkSlotRef* out);
void iSPCH_ClearCycleBit(VOXBANKHDR* bank, int bit);
int iSPCH_TestBit(unsigned char* map, int bit);
int iSPCH_ConvertTime(int a);
int iSPCH_DecodeWeight(unsigned char a);
int iSPCH_RepeatEvent(UnkEventRec* rec, int channel);
int iSPCH_ShortRuleStatus(VoxSentence* r, int kind);
void func_002BD198(unsigned char* order, int count);
int iSPCH_IterateChoice(VoxSentence* r, PhrasePickInfo* entries);
void iSPCH_InitSentencePickInfo(SentencePickInfo* q);
void iSPCH_InitSentenceChoice(void);
void iSPCH_SaveChosenSentence(SentencePickInfo* q, int key, int w0, VoxSentence* rec, int b8, int* data);
int func_002BDDF0(unsigned int word, unsigned int v, int j);
void SPCH_SetPreLoadTicks(int value);
unsigned int iSPCH_EACrandom(void);
void func_002BE768(unsigned int seed);
int func_002BE7D8(unsigned short v, int n, unsigned short t);
void func_002BE880(unsigned short value, unsigned short tag);
void iSPCH_InitRandom(unsigned int seed);
int iSPCH_GetRuleID(RuleTable* table, unsigned int index);
int iSPCH_TestRuleBits(unsigned char value, unsigned char ignore, EventSpec* key);
void iSPCH_InitSampleRequest(SampleRequest* obj);
int iSPCH_GetSampleSizeData(VOXBANKHDR* bank, int index, SampleRequest* out);
void iSPCH_SetCycleBits(VOXBANKHDR* bank);
int iSPCH_ChooseEventSearch(UnkIdList* follow, int slot);
int iSPCH_ChooseEvent(int slot);
void iSPCH_ClearOldEvents(int index);
int iSPCH_SentenceUsesParm(VoxSentence* sentence, int id);
void iSPCH_RuleSet(EventKey* key, UnkEventRec* rec, int which, int* args);
int iSPCH_GetRuleSettings(EventKey* key, UnkEventRec* rec, int* args, unsigned char* missed);
int iSPCH_MatchSample(int bank, SampleRequest* sample, VoxPhrase* phrase, int* values);
int iSPCH_CheckTemplateSample(PhrasePickInfo* pick, VOXBANKHDR* bank, int sample);
int iSPCH_SampleExists(PhrasePickInfo* pick, VOXBANKHDR* bank, int sample);
int iSPCH_ChooseSamples(SentencePickInfo* q, PhrasePickInfo* pick, VoxPhrase* phrase, int* values);
int iSPCH_SentenceLength(VoxSentence* sentence, SentencePickInfo* q);
void iSPCH_OrderSentences(UnkEventRec* rec, unsigned char* order);
int func_002BCFD8(int bank, int column);
int iSPCH_SentenceGetChoices(SentencePickInfo* q, VoxSentence* sentence, int* values, int settings, int missed, int mode);
void iSPCH_RandomizeSentencePicks(VoxSentence* sentence, SentencePickInfo* q);
int iSPCH_ChooseSentenceIteratively(VoxSentence* sentence, SentencePickInfo* q, int limit);
int iSPCH_PickPhraseSample(SentencePickInfo* q, VoxPhrase* phrase, PhrasePickInfo* pick);
int iSPCH_SentenceMakeChoice(SentencePickInfo* q, VoxSentence* sentence, int mode, int limit);
void iSPCH_ConstantRuleSet(EventKey* key, RuleTable* table, VoxSentence* sentence, int first);
int iSPCH_MakeSampleRequests(VoxSentence* sentence, EventKey* key, int first);
int iSPCH_ChooseSentence(int* data);
}

extern unsigned int gLastTick;
extern unsigned short gLastSubTick;

#endif
