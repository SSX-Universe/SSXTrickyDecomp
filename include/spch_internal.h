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
struct VoxSentence;

extern "C" {
unsigned short* func_002BB6B0(EventKey* key);
void SPCH_AddEventV(int first, int count, ...);
void func_002BC170(void);
void func_002BC4C0(int index);
int func_002BBA80(int* data);
int func_002BE140(int index);
int func_002BAC78(VoxDat* bank, int key);
int func_002BAD70(VoxDat* bank, unsigned int key);
int func_002BADA0(VoxDat* bank);
void func_002BB060(void);
void func_002BB078(void);
VOXBANKHDR* SPCH_GetBankPtr(int index);
int func_002BB110(void);
int iSPCH_FindBank(unsigned short id);
int iSPCH_FindSubBank(unsigned short id, unsigned short subId);
int iSPCH_TestSubBankBounds(int index, unsigned int value);
void iSPCHBank_AddToQueue(VOXBANKHDR* slot, int value);
int iSPCHBank_GetSampleTimeInQueue(VOXBANKHDR* slot, int value);
int func_002BC5E0(int);
int func_002BDC98(int);
int iSPCH_OneChosen(int a);
unsigned int func_002BEBB0(void);
void iSPCH_ClearEvent(unsigned int index);
unsigned short* iSPCH_SearchEventDat(VoxDat* b, unsigned int id);
int iSPCH_FindEventDatInfo(EventKey* key, EventDat** out);
int func_002BB700(EventKey* key, int* out);
int func_002BB750(EventKey* key, int* out);
int func_002BB7D0(EventKey* key);
void iSPCH_InitEventQueue(void);
int iSPCH_FindEventSlot(unsigned int level, int slot, int flag);
int iSPCH_CheckLastEventIndex(int index);
void func_002BBD68(EventDat* entry);
int iSPCH_EventInFollowGroup(unsigned short id, UnkIdList* list);
int func_002BC1E8(int index);
int func_002BC490(int a);
void func_002BC5D8(void);
int func_002BC700(void);
void func_002BC720(int value, int index);
void func_002BC738(VoxDat* bank, int* a, int* b);
void func_002BC750(int key, int value);
int func_002BC768(int key);
void func_002BC788(void);
void iSPCH_InitEventDat(void);
void iSPCH_InitInGame(void);
void SPCH_InitRuleCallbacks(int a, int b);
void func_002BAEB8(void);
void func_002BAED0(void);
void func_002BAEE8(int callback);
void func_002BAF10(int callback);
int func_002BE908(int range, int tag);
int iSPCH_GetPhraseBank(PhraseKey* key, unsigned int* table, UnkSlotRef* out);
void iSPCH_ClearCycleBit(VOXBANKHDR* bank, int bit);
int iSPCH_TestBit(unsigned char* map, int bit);
int func_002BCCD0(int a);
int iSPCH_DecodeWeight(unsigned char a);
int iSPCH_RepeatEvent(UnkEventRec* rec, int channel);
int func_002BCF90(VoxSentence* r, int kind);
void func_002BD198(unsigned char* order, int count);
int iSPCH_IterateChoice(VoxSentence* r, PhrasePickInfo* entries);
void func_002BDAD0(SentencePickInfo* q);
void iSPCH_InitSentenceChoice(void);
void iSPCH_SaveChosenSentence(SentencePickInfo* q, int key, int w0, VoxSentence* rec, int b8, int* data);
int func_002BDDF0(unsigned int word, unsigned int v, int j);
void func_002BE208(int value);
unsigned int iSPCH_EACrandom(void);
void func_002BE768(unsigned int seed);
int func_002BE7D8(unsigned short v, int n, unsigned short t);
void func_002BE880(unsigned short value, unsigned short tag);
void func_002BE8C8(unsigned int seed);
int iSPCH_GetRuleID(RuleTable* table, unsigned int index);
int iSPCH_TestRuleBits(unsigned char value, unsigned char ignore, EventSpec* key);
void iSPCH_InitSampleRequest(SampleRequest* obj);
}

#endif
