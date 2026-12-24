#include "common.h"
#ifdef SKIP_ASM
#include "gamedelete.h"
#include "bx/appman.h"
#include "math/eamath.h"
#include "bx/bxutil.h"
#include "ui/overlayman_callees.h"
#include "realmem.h"
#include "main/riderstats.h"

// Descriptive name: a board's number among all boards (12 for each rider). A type of its own, for the match.
enum tBoardNumber { BOARDNUMBER_NONE = -1, BOARDNUMBER_COUNT = 144 };

// Descriptive name: the numbers of an outfit's files.
struct tRiderOutfit {
    /* 0x00 */ tEntryValue SuitTexture;
    /* 0x04 */ int HeadTexture;
    /* 0x08 */ int BodyModel;
    /* 0x0C */ int HeadModel;
};

// Descriptive name: the files of each rider's seven outfits.
static tRiderOutfit gRiderOutfits[RIDER_COUNT][7];
// Descriptive name: The board numbers of each rider.
static tBoardNumber gRiderBoardNumbers[RIDER_COUNT][12];
// Descriptive name: whether the riders walk without a board; nothing sets it.
extern bool gRidersWalk;
extern bool D_003352A8;
extern int gCheatMallora;
extern int gCheatCharacters[1];
// Descriptive name: set until the tables of the riders and their files are filled in.
extern bool gRiderFilesPending;

#endif

// Which of a rider's sixteen values a stat averages. Size 0x10.
// Descriptive name: Which of a rider's sixteen abilities a stat averages.
struct tStatSources {
    /* 0x0 */ int Count;
    /* 0x4 */ int Indices[3];
};

#ifdef SKIP_ASM
extern tStatSources kStatAttributes[4];
#endif

#include "main/riderstats_data.inc"
#include "main/textids.h"

INCLUDE_ASM("main/riderstats", __13cRosterFiller);
#ifdef SKIP_ASM
// Descriptive name: the files of a rider's outfit.
#define SET_OUTFIT_FILES(rider, outfit, suitTexture, headTexture, bodyModel, headModel) \
    gRiderOutfits[rider][outfit].SuitTexture = static_cast<tEntryValue>(suitTexture);   \
    gRiderOutfits[rider][outfit].HeadTexture = (headTexture);                           \
    gRiderOutfits[rider][outfit].BodyModel = (bodyModel);                               \
    gRiderOutfits[rider][outfit].HeadModel = (headModel)

// Descriptive name: the files of a rider's seven outfits. Each has a suit of its own, but the last one has the sixth's.
#define SET_RIDER_FILES(rider)                                                  \
    SET_OUTFIT_FILES(rider, 0, (rider) * kNumOutfits + 0, rider, rider, rider); \
    SET_OUTFIT_FILES(rider, 1, (rider) * kNumOutfits + 1, rider, rider, rider); \
    SET_OUTFIT_FILES(rider, 2, (rider) * kNumOutfits + 2, rider, rider, rider); \
    SET_OUTFIT_FILES(rider, 3, (rider) * kNumOutfits + 3, rider, rider, rider); \
    SET_OUTFIT_FILES(rider, 4, (rider) * kNumOutfits + 4, rider, rider, rider); \
    SET_OUTFIT_FILES(rider, 5, (rider) * kNumOutfits + 5, rider, rider, rider); \
    SET_OUTFIT_FILES(rider, 6, (rider) * kNumOutfits + 5, rider, rider, rider)

// Descriptive names: the numbers of a rider's twelve boards, which follow those of the rider before.
#define SET_BOARD_NUMBER(rider, board) \
    gRiderBoardNumbers[rider][board] = static_cast<tBoardNumber>((rider) * kNumBoards + (board))
#define SET_BOARD_NUMBERS(rider) \
    SET_BOARD_NUMBER(rider, 0); \
    SET_BOARD_NUMBER(rider, 1); \
    SET_BOARD_NUMBER(rider, 2); \
    SET_BOARD_NUMBER(rider, 3); \
    SET_BOARD_NUMBER(rider, 4); \
    SET_BOARD_NUMBER(rider, 5); \
    SET_BOARD_NUMBER(rider, 6); \
    SET_BOARD_NUMBER(rider, 7); \
    SET_BOARD_NUMBER(rider, 8); \
    SET_BOARD_NUMBER(rider, 9); \
    SET_BOARD_NUMBER(rider, 10); \
    SET_BOARD_NUMBER(rider, 11)

cRosterFiller::cRosterFiller()
{
    if (!gRiderFilesPending) {
        return;
    }
    gRiderFilesPending = false;
    SET_RIDER_FILES(RIDER_EDDIE);
    SET_RIDER_FILES(RIDER_KAORI);
    SET_RIDER_FILES(RIDER_LUTHER);
    SET_RIDER_FILES(RIDER_MAC);
    SET_RIDER_FILES(RIDER_MOBY);
    SET_RIDER_FILES(RIDER_ZOE);
    SET_RIDER_FILES(RIDER_JP);
    SET_RIDER_FILES(RIDER_ELISE);
    SET_RIDER_FILES(RIDER_PSYMON);
    SET_RIDER_FILES(RIDER_SEEIAH);
    SET_RIDER_FILES(RIDER_BRODI);
    SET_RIDER_FILES(RIDER_MARISOL);
    SET_BOARD_NUMBERS(RIDER_EDDIE);
    SET_BOARD_NUMBERS(RIDER_KAORI);
    SET_BOARD_NUMBERS(RIDER_LUTHER);
    SET_BOARD_NUMBERS(RIDER_MAC);
    SET_BOARD_NUMBERS(RIDER_MOBY);
    SET_BOARD_NUMBERS(RIDER_ZOE);
    SET_BOARD_NUMBERS(RIDER_JP);
    SET_BOARD_NUMBERS(RIDER_ELISE);
    SET_BOARD_NUMBERS(RIDER_PSYMON);
    SET_BOARD_NUMBERS(RIDER_SEEIAH);
    SET_BOARD_NUMBERS(RIDER_BRODI);
    SET_BOARD_NUMBERS(RIDER_MARISOL);
    for (int i = 0; i < 1; i++) {
        gCheatCharacters[i] = 0;
    }
}
#endif

INCLUDE_ASM("main/riderstats", _$_13cRosterFiller);
#ifdef SKIP_ASM
cRosterFiller::~cRosterFiller()
{
}
#endif

INCLUDE_ASM("main/riderstats", toggleCharacterCheat__9cGameDatai);
#ifdef SKIP_ASM
// Flips the flag at index and clears the others.
void cGameData::toggleCharacterCheat(int index)
{
    gCheatCharacters[index] ^= 1;
    for (int i = 0; i < 1; i++) {
        if (i != index) {
            gCheatCharacters[i] = 0;
        }
    }
}
#endif

INCLUDE_ASM("main/riderstats", setupPlayer__13cRosterFillerP11tPlayerSlotP12tRosterEntry);
#ifdef SKIP_ASM
// Fills a roster entry for a player.
void cRosterFiller::setupPlayer(tPlayerSlot* slot, tRosterEntry* entry)
{
    tRiderSetup* setup = slot->Info;
    const tRiderRecord* record = &riderRecord(setup->Rider);
    const tBoardInfo* board = &riderBoard(setup->Rider, setup->Board);
    tRiderProgress* progress = slot->Progress;
    bool hasFullStats = false;

    libc__strcpy_newlib_(entry->Name, slot->Name);
    entry->Rider = record->Rider;
    entry->AnimRider = record->Rider;
    entry->Weight = record->Weight;
    entry->TrickSet = static_cast<tEntryValue>(record->TrickSet);
    entry->Scale = record->Scale;
    entry->Speaker = record->Speaker;
    entry->IsGoofy = setup->IsGoofy;
    entry->SlotId = slot->Id;
    entry->PadConfig = slot->PadConfig;
    entry->Slot = gGameData.findSlot(slot->Id);
    entry->BoardKind = board->Kind;
    entry->Unknown67 = entry->Unknown66 = -1;
    if (gGameData.Roster.Mode == kGameModeLesson) {
        entry->WalksWithoutBoard = false;
        entry->Unknown7C = false;
    } else {
        entry->WalksWithoutBoard = gRidersWalk;
        entry->Unknown7C = D_003352A8;
    }
    entry->StartBoost = 0.0f;
    entry->CheatCharacter = CHEAT_CHARACTER_NONE;
    entry->Rank = gGameData.getRank(slot->Id);
    entry->SuitTexture = getSuitTextureId(record->Rider, setup->Outfit);
    entry->BodyModel = getBodyModelId(record->Rider, setup->Outfit);
    entry->HeadTexture = getHeadTextureId(record->Rider, setup->Outfit);
    entry->HeadModel = getHeadModelId(record->Rider, setup->Outfit);
    entry->BoardTexture = getBoardTextureId(record->Rider, setup->Board);
    if (gCheatCharacters[0]) {
        entry->CheatCharacter = CHEAT_CHARACTER_HIDDEN;
        entry->BodyModel = BODY_FILE_HIDDEN;
        entry->HeadTexture = HEAD_FILE_HIDDEN;
        entry->SuitTexture = SUIT_FILE_HIDDEN;
        entry->HeadModel = HEAD_FILE_HIDDEN;
        entry->BoardTexture = BOARD_FILE_HIDDEN;
        if (gGameData.Roster.Mode != kGameModeLesson) {
            entry->AnimRider = RIDER_KAORI;
            entry->Scale = 0.8f;
        }
    }
    if (entry->CheatCharacter != CHEAT_CHARACTER_NONE) {
        hasFullStats = true;
        entry->Speaker = 12;
    }
    if (gCheatMallora && entry->Rider == RIDER_ELISE) {
        entry->SuitTexture = SUIT_FILE_MALLORA;
        entry->BoardTexture = BOARD_FILE_MALLORA;
        hasFullStats = true;
    }

    // The sixteen abilities: the rider's own, raised by the player's stats and the board.
    unsigned char stats[4];
    MEM_copy(entry->Stats, record->Stats, kNumAbilities);
    averageStats(stats, record->Stats);
    for (int i = 0; i < 4; i++) {
        float bonus = board->Bonuses[i] * 0.2f;
        float amount;
        if (stats[i] == 100) {
            amount = 0.0f;
        } else {
            amount = static_cast<float>(progress->ScaledStats[i] - stats[i]) / static_cast<float>(100 - stats[i]);
        }
        for (int j = 0; j < kStatAttributes[i].Count; j++) {
            int index = kStatAttributes[i].Indices[j];
            float value = record->Stats[index];
            if ((gCheatMaxAttrib || hasFullStats) && gGameData.getRoster()->Mode != kGameModeLesson) {
                entry->Stats[index] = record->StatScale[i];
            } else {
                entry->Stats[index] = EA::Math::floatToInt(bonus + (value + amount * (100.0f - value)) * 0.8f);
            }
        }
    }
    // From 0 to 100 into 0 to 255.
    for (int k = 0; k < kNumAbilities; k++) {
        entry->Stats[k] = EA::Math::floatToInt(entry->Stats[k]) * 255 / 100;
    }
}
#endif

INCLUDE_ASM("main/riderstats", setupComputer__13cRosterFillerP12tRiderRecordP14tRivalProgressP12tRosterEntry);
#ifdef SKIP_ASM
// Fills a roster entry for a rider of the computer, with a random outfit and board.
void cRosterFiller::setupComputer(tRiderRecord* record, tRivalProgress* rival, tRosterEntry* entry)
{
    libc__strcpy_newlib_(entry->Name, record->Name);
    int outfit = BXrand() % 5; // never one of the last two
    int board = BXrand() % kNumBoards;
    entry->Rider = record->Rider;
    entry->AnimRider = record->Rider;
    entry->Weight = record->Weight;
    entry->Scale = record->Scale;
    entry->IsGoofy = record->IsGoofy;
    entry->TrickSet = static_cast<tEntryValue>(record->TrickSet);
    entry->BoardKind = riderBoard(entry->Rider, board).Kind;
    entry->Speaker = record->Speaker;
    entry->SlotId = -1;
    entry->Unknown66 = -1;
    entry->Unknown67 = -1;
    entry->StartBoost = 0.0f;
    entry->Rank = 0;
    entry->WalksWithoutBoard = false;
    entry->Unknown7C = false;
    entry->PadConfig = -1;
    entry->Slot = -1;
    entry->CheatCharacter = CHEAT_CHARACTER_NONE;
    entry->SuitTexture = getSuitTextureId(record->Rider, outfit);
    entry->BodyModel = getBodyModelId(record->Rider, outfit);
    entry->HeadTexture = getHeadTextureId(record->Rider, outfit);
    entry->HeadModel = getHeadModelId(record->Rider, outfit);
    entry->BoardTexture = getBoardTextureId(record->Rider, board);
    MEM_copy(entry->Stats, record->Stats, kNumAbilities);
    if (rival) {
        unsigned char stats[4];
        averageStats(stats, record->Stats);
        float bonus = 0.0f;
        for (int i = 0; i < 4; i++) {
            float amount;
            if (stats[i] == 100) {
                amount = 0.0f;
            } else {
                amount = rival->PointsWon * 0.25f / static_cast<float>(100 - stats[i]);
            }
            if (amount > 1.0f) {
                amount = 1.0f;
            }
            for (int j = 0; j < kStatAttributes[i].Count; j++) {
                int index = kStatAttributes[i].Indices[j];
                float start = record->Stats[index];
                if (gCheatMaxAttrib) {
                    entry->Stats[index] = record->StatScale[i];
                } else {
                    entry->Stats[index] = EA::Math::floatToInt(bonus + start + amount * (100.0f - start));
                }
            }
        }
    }
    // From 0 to 100 into 0 to 255.
    for (int k = 0; k < kNumAbilities; k++) {
        entry->Stats[k] = EA::Math::floatToInt(entry->Stats[k]) * 255 / 100;
    }
}
#endif

INCLUDE_ASM("main/riderstats", getBoardTextureId__13cRosterFillerii);
#ifdef SKIP_ASM
tEntryValue cRosterFiller::getBoardTextureId(int rider, int board)
{
    return static_cast<tEntryValue>(static_cast<int>(gRiderBoardNumbers[rider][board])); // no direct cast between enums
}
#endif

INCLUDE_ASM("main/riderstats", getSuitTextureId__13cRosterFillerii);
#ifdef SKIP_ASM
tEntryValue cRosterFiller::getSuitTextureId(int rider, int outfit)
{
    return gRiderOutfits[rider][outfit].SuitTexture;
}
#endif

INCLUDE_ASM("main/riderstats", getBodyModelId__13cRosterFillerii);
#ifdef SKIP_ASM
tEntryValue cRosterFiller::getBodyModelId(int rider, int outfit)
{
    return static_cast<tEntryValue>(gRiderOutfits[rider][outfit].BodyModel);
}
#endif

INCLUDE_ASM("main/riderstats", getHeadTextureId__13cRosterFillerii);
#ifdef SKIP_ASM
tEntryValue cRosterFiller::getHeadTextureId(int rider, int outfit)
{
    return static_cast<tEntryValue>(gRiderOutfits[rider][outfit].HeadTexture);
}
#endif

INCLUDE_ASM("main/riderstats", getHeadModelId__13cRosterFillerii);
#ifdef SKIP_ASM
tEntryValue cRosterFiller::getHeadModelId(int rider, int outfit)
{
    return static_cast<tEntryValue>(gRiderOutfits[rider][outfit].HeadModel);
}
#endif

INCLUDE_ASM("main/riderstats", averageStats__13cRosterFillerPUcPCUc);
#ifdef SKIP_ASM
void cRosterFiller::averageStats(unsigned char* out, const unsigned char* values)
{
    for (int i = 0; i < 4; i++) {
        int count = kStatAttributes[i].Count;
        int sum = 0;
        for (int j = 0; j < count; j++) {
            sum += values[kStatAttributes[i].Indices[j]];
        }
        out[i] = sum / count;
    }
}
#endif

INCLUDE_ASM("main/riderstats", getDifficultyText__9cGameDatai);
#ifdef SKIP_ASM
const unsigned short* cGameData::getDifficultyText(int course)
{
    switch (course) {
    case kVenueGaribaldi:
        return appText(kGaribaldi_difficulty);
    case kVenueSnowdream:
        return appText(kSnowdream_difficulty);
    case kVenueElysiumAlps:
        return appText(kElysium_difficulty);
    case kVenueMesablanca:
        return appText(kMesablanca_difficulty);
    case kVenueMerquryCity:
        return appText(kMerqueryCity_difficulty);
    case kVenueAlohaIceJam:
        return appText(kAlohaIcejam_difficulty);
    case kVenuePipedream:
    case kVenueBigAirDome:
        return appText(kPipedream_difficulty);
    case kVenueTokyoMegaplex:
        return appText(kTokyoMegaplex_difficulty);
    case kVenueUntracked:
        return appText(kUntracked_difficulty);
    case kVenueAlaska:
        return appText(kAlaska_difficulty);
    case kVenueTrickTutorial:
    default:
        return appText(kInvalid_difficulty);
    }
}
#endif

INCLUDE_ASM("main/riderstats", getLocationText__9cGameDatai);
#ifdef SKIP_ASM
const unsigned short* cGameData::getLocationText(int course)
{
    switch (course) {
    case kVenueGaribaldi:
        return appText(kGaribaldi_location);
    case kVenueSnowdream:
        return appText(kSnowdream_location);
    case kVenueElysiumAlps:
        return appText(kElysium_location);
    case kVenueMesablanca:
        return appText(kMesablanca_location);
    case kVenueMerquryCity:
        return appText(kMerqueryCity_location);
    case kVenueAlohaIceJam:
        return appText(kAlohaIcejam_location);
    case kVenuePipedream:
    case kVenueBigAirDome:
        return appText(kPipedream_location);
    case kVenueTokyoMegaplex:
        return appText(kTokyoMegaplex_location);
    case kVenueUntracked:
        return appText(kUntracked_location);
    case kVenueAlaska:
        return appText(kAlaska_location);
    case kVenueTrickTutorial:
    default:
        return appText(kInvalid_location);
    }
}
#endif

INCLUDE_ASM("main/riderstats", getVerticalDropText__9cGameDatai);
#ifdef SKIP_ASM
const unsigned short* cGameData::getVerticalDropText(int course)
{
    switch (course) {
    case kVenueGaribaldi:
        return appText(kGaribaldi_verticaldrop);
    case kVenueSnowdream:
        return appText(kSnowdream_verticaldrop);
    case kVenueElysiumAlps:
        return appText(kElysium_verticaldrop);
    case kVenueMesablanca:
        return appText(kMesablanca_verticaldrop);
    case kVenueMerquryCity:
        return appText(kMerqueryCity_verticaldrop);
    case kVenueAlohaIceJam:
        return appText(kAlohaIcejam_verticaldrop);
    case kVenuePipedream:
    case kVenueBigAirDome:
        return appText(kPipedream_verticaldrop);
    case kVenueTokyoMegaplex:
        return appText(kTokyoMegaplex_verticaldrop);
    case kVenueUntracked:
        return appText(kUntracked_verticaldrop);
    case kVenueAlaska:
        return appText(kAlaska_verticaldrop);
    case kVenueTrickTutorial:
    default:
        return appText(kInvalid_verticaldrop);
    }
}
#endif

INCLUDE_ASM("main/riderstats", getLengthText__9cGameDatai);
#ifdef SKIP_ASM
const unsigned short* cGameData::getLengthText(int course)
{
    switch (course) {
    case kVenueGaribaldi:
        return appText(kGaribaldi_length);
    case kVenueSnowdream:
        return appText(kSnowdream_length);
    case kVenueElysiumAlps:
        return appText(kElysium_length);
    case kVenueMesablanca:
        return appText(kMesablanca_length);
    case kVenueMerquryCity:
        return appText(kMerqueryCity_length);
    case kVenueAlohaIceJam:
        return appText(kAlohaIcejam_length);
    case kVenuePipedream:
    case kVenueBigAirDome:
        return appText(kPipedream_length);
    case kVenueTokyoMegaplex:
        return appText(kTokyoMegaplex_length);
    case kVenueUntracked:
        return appText(kUntracked_length);
    case kVenueAlaska:
        return appText(kAlaska_length);
    case kVenueTrickTutorial:
    default:
        return appText(kInvalid_length);
    }
}
#endif

INCLUDE_ASM("main/riderstats", getTrackNameId__9cGameDatai);
#ifdef SKIP_ASM
int cGameData::getTrackNameId(int course)
{
    switch (course) {
    case kVenueGaribaldi:
        return kGaribaldi_namenocaps;
    case kVenueSnowdream:
        return kSnowdream_namenocaps;
    case kVenueElysiumAlps:
        return kElysium_namenocaps;
    case kVenueMesablanca:
        return kMesablanca_namenocaps;
    case kVenueMerquryCity:
        return kMerqueryCity_namenocaps;
    case kVenueAlohaIceJam:
        return kAlohaIcejam_namenocaps;
    case kVenuePipedream:
    case kVenueBigAirDome:
        return kPipedream_namenocaps;
    case kVenueTokyoMegaplex:
        return kTokyoMegaplex_namenocaps;
    case kVenueUntracked:
        return kUntracked_namenocaps;
    case kVenueAlaska:
        return kAlaska_namenocaps;
    case kVenueTrickTutorial:
        return kFETrickBook;
    }
    return kGaribaldi_namenocaps;
}
#endif

INCLUDE_ASM("main/riderstats", getMapX__9cGameDatai);
#ifdef SKIP_ASM
float cGameData::getMapX(int course)
{
    switch (course) {
    case kVenueGaribaldi:
        return 0.092f;
    case kVenueSnowdream:
    case kVenueTokyoMegaplex:
        return 0.92f;
    case kVenueElysiumAlps:
        return 0.47f;
    case kVenueMesablanca:
        return 0.12f;
    case kVenueMerquryCity:
        return 0.22f;
    case kVenueAlohaIceJam:
        return 0.035f;
    case kVenuePipedream:
    case kVenueBigAirDome:
        return 0.46f;
    case kVenueUntracked:
    case kVenueAlaska:
        return 0.08f;
    case kVenueTrickTutorial:
    default:
        return 0.05f;
    }
}
#endif

INCLUDE_ASM("main/riderstats", getMapY__9cGameDatai);
#ifdef SKIP_ASM
float cGameData::getMapY(int course)
{
    switch (course) {
    case kVenueGaribaldi:
        return 0.25f;
    case kVenueSnowdream:
    case kVenueMesablanca:
    case kVenueTokyoMegaplex:
        return 0.38f;
    case kVenueElysiumAlps:
    case kVenuePipedream:
    case kVenueBigAirDome:
        return 0.29f;
    case kVenueMerquryCity:
        return 0.34f;
    case kVenueAlohaIceJam:
        return 0.37f;
    case kVenueUntracked:
    case kVenueAlaska:
        return 0.2f;
    case kVenueTrickTutorial:
    default:
        return 0.05f;
    }
}
#endif

INCLUDE_ASM("main/riderstats", getLockedVenueTextId__9cGameDatai);
#ifdef SKIP_ASM
int cGameData::getLockedVenueTextId(int course)
{
    switch (course) {
    case kVenueGaribaldi:
        return kGaribaldi_howtounlock;
    case kVenueSnowdream:
        return kSnowdream_howtounlock;
    case kVenueElysiumAlps:
        return kElysium_howtounlock;
    case kVenueMesablanca:
        return kMesablanca_howtounlock;
    case kVenueMerquryCity:
        return kMerqueryCity_howtounlock;
    case kVenueAlohaIceJam:
        return kAlohaIcejam_howtounlock;
    case kVenuePipedream:
    case kVenueBigAirDome:
        return kPipedream_howtounlock;
    case kVenueTokyoMegaplex:
        return kTokyoMegaplex_howtounlock;
    case kVenueUntracked:
        return kUntracked_howtounlock;
    case kVenueAlaska:
        return kAlaska_howtounlock;
    }
    return kUntracked_howtounlock;
}
#endif

INCLUDE_ASM("main/riderstats", getVenueHelpTextId__9cGameDatai);
#ifdef SKIP_ASM
int cGameData::getVenueHelpTextId(int course)
{
    switch (course) {
    case kVenueGaribaldi:
        return kFEHelp_Garibaldi;
    case kVenueSnowdream:
        return kFEHelp_Snowdream;
    case kVenueElysiumAlps:
        return kFEHelp_Elysium;
    case kVenueMesablanca:
        return kFEHelp_MesaBlanca;
    case kVenueMerquryCity:
        return kFEHelp_Merquery;
    case kVenueAlohaIceJam:
        return kFEHelp_Aloha;
    case kVenuePipedream:
    case kVenueBigAirDome:
        return kFEHelp_PipeDream;
    case kVenueTokyoMegaplex:
        return kFEHelp_Tokyo;
    case kVenueUntracked:
        return kFEHelp_Untracked;
    case kVenueAlaska:
        return kFEHelp_Alaska;
    }
    return kUntracked_description;
}
#endif

INCLUDE_ASM("main/riderstats", func_0016B960__FPv);
