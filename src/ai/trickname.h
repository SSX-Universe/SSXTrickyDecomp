#ifndef AI_TRICKNAME_H
#define AI_TRICKNAME_H

// The parts of a trick's name. The names are the texts of the game's own tables (gStrTrickNameTakeoff and the others in
// ai/ridermetrix); the types' names and prefixes are SSX 3's way to write them.
enum eTrickNameTakeoff {
    kTakeoff_None = 0, kTakeoff_Switch, kTakeoff_RailTo, kTakeoff_RailToSwitch, kTakeoff_Late,
};
enum eTrickNameOrient {
    kOrient_None = 0, kOrient_FS, kOrient_BS,
};
enum eTrickNameFlip {
    kFlip_None = 0, kFlip_Front, kFlip_Back, kFlip_Rodeo, kFlip_Misty,
};
enum eTrickNameRail {
    kRail_None = 0, kRail_5050, kRail_Switch5050, kRail_BS, kRail_FS,
};
enum eTrickNameLand {
    kLand_None = 0, kLand_Air, kLand_ToFakie, kLand_ToRail,
};
// The flips with spins that have a name of their own; Unnamed is the table's "???".
enum eTrickNameSpecial {
    kSpecial_None = 0, kSpecial_Crippler, kSpecial_EggFlip, kSpecial_McTwist, kSpecial_HaakonFlip, kSpecial_Wetcat,
    kSpecial_FullOn, kSpecial_Breakdancer, kSpecial_ScratchArtist, kSpecial_Famous, kSpecial_DJ, kSpecial_Mindless,
    kSpecial_Banzai, kSpecial_Shiny, kSpecial_Torpedo, kSpecial_Twister, kSpecial_NosePicker, kSpecial_Horrifying,
    kSpecial_Gross, kSpecial_Backwash, kSpecial_AmbulanceTrip, kSpecial_Ligament, kSpecial_Cartilage,
    kSpecial_Hospitalized, kSpecial_LifeInsurance, kSpecial_TrippedOut, kSpecial_PlainBrownWrapper,
    kSpecial_BrownBag, kSpecial_LunchBox, kSpecial_GrabBag, kSpecial_CrippledSquirrel, kSpecial_Montezuma,
    kSpecial_Homesick, kSpecial_DoubleJointed, kSpecial_Spider, kSpecial_Chunks, kSpecial_Heimlich, kSpecial_Gargle,
    kSpecial_Sick, kSpecial_ShellCracker, kSpecial_Deathwish, kSpecial_IronLung, kSpecial_MultipleFracture,
    kSpecial_Roadkill, kSpecial_Unnamed,
};
// The grabs, their tweaks (from CanadianBackBacon) and the uber tricks (from CanCan); Combo stands for three or more.
enum eTrickNameGrab {
    kGrab_None = 0, kGrab_CanadianBacon, kGrab_ChickenSalad, kGrab_Crail, kGrab_Cross, kGrab_Experimental,
    kGrab_FlyingSquirrel, kGrab_Iguana, kGrab_Indy, kGrab_Japan, kGrab_Lein, kGrab_Melancholy, kGrab_Method,
    kGrab_Mute, kGrab_Nosegrab, kGrab_Nuclear, kGrab_RoastBeef, kGrab_Rocket, kGrab_Seatbelt, kGrab_Skunk,
    kGrab_Slob, kGrab_Spaghetti, kGrab_Stiffy, kGrab_Stalefish, kGrab_Stalemaskey, kGrab_SwissCheese, kGrab_Tailgrab,
    kGrab_CanadianBackBacon, kGrab_RubberChickenSalad, kGrab_HolyCrail, kGrab_CrossTheRoad,
    kGrab_UnethicalExperimental, kGrab_SkinnedFlyingSquirrel, kGrab_IguanaKabob, kGrab_SinfulIndy, kGrab_MadeInJapan,
    kGrab_MeanLein, kGrab_GleefulMelancholy, kGrab_MethodMadness, kGrab_Mutation, kGrab_Nosebleed,
    kGrab_NuclearReactor, kGrab_RoastBeefJerky, kGrab_RocketBooster, kGrab_BuckledSeatbelt, kGrab_FunkySkunk,
    kGrab_TotalSlob, kGrab_MeatballedSpaghetti, kGrab_IffyStiffy, kGrab_FiletOStalefish, kGrab_FreshStalemaskey,
    kGrab_RipeSwissCheese, kGrab_TailWag, kGrab_CanCan, kGrab_HeelClicker, kGrab_CliffHanger, kGrab_SuperMan,
    kGrab_SadSack, kGrab_HandInHand, kGrab_PaddleWheel, kGrab_Scooter, kGrab_GutBuster, kGrab_Magician,
    kGrab_ProperPropeller, kGrab_BodyBoard, kGrab_NacNac, kGrab_Indian, kGrab_BarHop, kGrab_Nothing, kGrab_Blender,
    kGrab_Judo, kGrab_Footloose, kGrab_Benihana, kGrab_TheRake, kGrab_FrogHop, kGrab_Torpedo, kGrab_NearMiss,
    kGrab_Cordova, kGrab_HartAttack, kGrab_Mulisha, kGrab_LazyBoy, kGrab_Madonna, kGrab_Airwalk, kGrab_IronCross,
    kGrab_Dervish, kGrab_TripleH, kGrab_FloorBoard, kGrab_CoffinRoll, kGrab_StuntMan, kGrab_Worm,
    kGrab_PirouetteGrind, kGrab_BroncoBuster, kGrab_WalkingTheDog, kGrab_SuperManBarspin, kGrab_PommelMe,
    kGrab_HeadSpin2Poseur, kGrab_LaLaLaLockStep, kGrab_Guillotine, kGrab_SoulGrind, kGrab_Hang10Backflip,
    kGrab_AerialSpock540, kGrab_Combo,
};

// The parts of a trick's name, each an index into its own string table. Class and member names are SSX 3's; the
// layout and the table each member picks from are Tricky's (gGenTrickName). Size 0x8.
struct tTrickNameDef {
    unsigned int special : 8;
    unsigned int grab : 8;
    unsigned int lateGrab : 8;
    unsigned int spin : 4;
    unsigned int postSpin : 4;
    unsigned int monster : 4;
    unsigned int railSpin : 4;
    unsigned int flip : 4;
    unsigned int rail : 4;
    unsigned int takeoff : 4;
    unsigned int land : 4;
    unsigned int reps : 3;
    unsigned int orient : 3;
    unsigned int toLate : 2;
};

// Descriptive name: A trick of the lessons, an entry of gTrickKeys: its name and the keys that do it. Size 0x1C.
struct tTrickKeys {
    /* 0x00 */ tTrickNameDef Name;
    /* 0x08 */ short Spins;   // descriptive names: full turns and half turns, below zero the other way
    /* 0x0A */ short Flips;
    /* 0x0C */ short Rail;
    /* 0x0E */ short Unknown0E;
    /* 0x10 */ short Unknown10; // whether the first grab takes the tweak buttons
    /* 0x12 */ short Unknown12; // the same for the second
    /* 0x14 */ int Grab;        // descriptive names: inputs, 26 for none
    /* 0x18 */ int NextGrab;
};
// Descriptive name: The keys of each lesson trick, by rider and trick.
extern tTrickKeys gTrickKeys[12][30];
// Descriptive name: a trick of the tutorial's trick file, to read.
const tTrickKeys* getTrickDef(int page, int index);
// Descriptive name: loads the tutorial's trick file, data/tutorial/trickdef.dat.
void loadTrickDefs();
// Descriptive name: marks the tutorial's trick file as not loaded.
void unloadTrickDefs();

void gGenTrickName(char* destBuf, const tTrickNameDef* name);

#endif /* AI_TRICKNAME_H */
