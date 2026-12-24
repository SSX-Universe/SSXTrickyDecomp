// The unit's initialised data (doc/data_sections.md). It is above the functions, as in retail: the tables' strings
// come before the functions' constants.
// The names of the riders' model parts, by level of detail.
// Descriptive name: The names of the riders' model parts, by model, level of detail and part.
static const char* kRiderModelParts[13][4][3] = {
    {
        { "Body3000", 0, 0 }, { "Body1500", 0, 0 }, { "Body750", 0, 0 },
        { "BodyShdw750", 0, 0 }
    },
    {
        { "Body3000", "KaoriPack3000", 0 }, { "Body1500", "KaoriPack1500", 0 }, { "Body750", "KaoriPack750", 0 },
        { "BodyShdw750", "KaoriPackShdw750", 0 }
    },
    {
        { "Body3000", 0, 0 }, { "Body1500", 0, 0 }, { "Body750", 0, 0 },
        { "BodyShdw750", 0, 0 }
    },
    {
        { "Body3000", 0, 0 }, { "Body1500", 0, 0 }, { "Body750", 0, 0 },
        { "BodyShdw750", 0, 0 }
    },
    {
        { "Body3000", 0, 0 }, { "Body1500", 0, 0 }, { "Body750", 0, 0 },
        { "BodyShdw750", 0, 0 }
    },
    {
        { "Body3000", 0, 0 }, { "Body1500", 0, 0 }, { "Body750", 0, 0 },
        { "BodyShdw750", 0, 0 }
    },
    {
        { "Body3000", 0, 0 }, { "Body1500", 0, 0 }, { "Body750", 0, 0 },
        { "BodyShdw750", 0, 0 }
    },
    {
        { "Body3000", 0, 0 }, { "Body1500", 0, 0 }, { "Body750", 0, 0 },
        { "BodyShdw750", 0, 0 }
    },
    {
        { "Body3000", 0, 0 }, { "Body1500", 0, 0 }, { "Body750", 0, 0 },
        { "BodyShdw750", 0, 0 }
    },
    {
        { "Body3000", 0, 0 }, { "Body1500", 0, 0 }, { "Body750", 0, 0 },
        { "BodyShdw750", 0, 0 }
    },
    {
        { "Body3000", 0, 0 }, { "Body1500", 0, 0 }, { "Body750", 0, 0 },
        { "BodyShdw750", 0, 0 }
    },
    {
        { "Body3000", 0, 0 }, { "Body1500", 0, 0 }, { "Body750", 0, 0 },
        { "BodyShdw750", 0, 0 }
    },
    {
        { "Body3000", "KaoriPack3000", 0 }, { "Body1500", "KaoriPack1500", 0 }, { "Body750", "KaoriPack750", 0 },
        { "BodyShdw750", "KaoriPackShdw750", 0 }
    }
};
// Descriptive name: The names of the parts of each head model, for each level of detail.
static const char* kHeadModelParts[13][4][5] = {
    {
        { "Goggles3000", "EddieHair3000", "Head3000", "Face3000", "Eyes3000" },
        { 0, "EddieHair1500", "Head1500", 0, 0 }, { 0, "EddieHair750", "Head750", 0, 0 },
        { 0, "EddieHairShdw750", "HeadShdw750", 0, 0 }
    },
    {
        { 0, "KaoriHair3000", "Head3000", "Face3000", "Eyes3000" }, { 0, "KaoriHair1500", "Head1500", 0, 0 },
        { 0, "KaoriHair750", "Head750", 0, 0 },
        { 0, "KaoriHairShdw750", "HeadShdw750", 0, 0 }
    },
    {
        { "Goggles3000", "LutherHair3000", "Head3000", "Face3000", "Eyes3000" },
        { 0, "LutherHair1500", "Head1500", 0, 0 }, { 0, "LutherHair750", "Head750", 0, 0 },
        { 0, "LutherHairShdw750", "HeadShdw750", 0, 0 }
    },
    {
        { "Goggles23000", 0, "Head3000", "Face3000", "Eyes3000" }, { 0, 0, "Head1500", 0, 0 },
        { 0, 0, "Head750", 0, 0 },
        { 0, 0, "HeadShdw750", 0, 0 }
    },
    {
        { "Goggles3000", 0, "Head3000", "Face3000", "Eyes3000" }, { 0, 0, "Head1500", 0, 0 }, { 0, 0, "Head750", 0, 0 },
        { 0, 0, "HeadShdw750", 0, 0 }
    },
    {
        { "Goggles3000", 0, "Head3000", "Face3000", "Eyes3000" }, { 0, 0, "Head1500", 0, 0 }, { 0, 0, "Head750", 0, 0 },
        { 0, 0, "HeadShdw750", 0, 0 }
    },
    {
        { "Goggles3000", "JPHair3000", 0, "Face3000", "Eyes3000" }, { 0, "JPHair1500", "Head1500", 0, 0 },
        { 0, "JPHair750", "Head750", 0, 0 },
        { 0, "JPHairShdw750", "HeadShdw750", 0, 0 }
    },
    {
        { "Goggles3000", 0, "Head3000", "Face3000", "Eyes3000" }, { 0, 0, "Head1500", 0, 0 }, { 0, 0, "Head750", 0, 0 },
        { 0, 0, "HeadShdw750", 0, 0 }
    },
    {
        { 0, "PsymonHair3000", 0, "Face3000", "Eyes3000" }, { 0, "PsymonHair1500", "Head1500", 0, 0 },
        { 0, "PsymonHair750", "Head750", 0, 0 },
        { 0, "PsymonHairShdw750", "HeadShdw750", 0, 0 }
    },
    {
        { "Goggles3000", 0, 0, "Face3000", "Eyes3000" }, { 0, 0, "Head1500", 0, 0 }, { 0, 0, "Head750", 0, 0 },
        { 0, 0, "HeadShdw750", 0, 0 }
    },
    {
        { "Goggles3000", "BrodiHair3000", 0, "Face3000", "Eyes3000" }, { 0, "BrodiHair1500", "Head1500", 0, 0 },
        { 0, "BrodiHair750", "Head750", 0, 0 },
        { 0, "BrodiHairShdw750", "HeadShdw750", 0, 0 }
    },
    {
        { "Goggles3000", "MarisolHair3000", "Head3000", "Face3000", "Eyes3000" },
        { 0, "MarisolHair1500", "Head1500", 0, 0 }, { 0, "MarisolHair750", "Head750", 0, 0 },
        { 0, "MarisolHairShdw750", "HeadShdw750", 0, 0 }
    },
    {
        { 0, 0, 0, "Face3000", "Eyes3000" }, { 0, 0, "Head1500", 0, 0 }, { 0, 0, "Head750", 0, 0 },
        { 0, 0, "HeadShdw750", 0, 0 }
    }
};
// Descriptive name: The names of the riders' head parts, one table for the shadow.
static const char* kRiderHeadParts[2][2][3] = {
    {
        { "Bx", "Fr", "Al" },
        { "BxGoofy", "FrGoofy", "AlGoofy" }
    },
    {
        { "ShdwBx", "ShdwFr", "ShdwAl" },
        { "ShdwBx", "ShdwFr", "ShdwAlGoofy" }
    }
};
// Descriptive name: The file of each body model.
const char* kBodyModelFilenames[14] = {
    "|data/char/eddie_body.mpf", "|data/char/kaori_body.mpf", "|data/char/luther_body.mpf", "|data/char/mac_body.mpf",
    "|data/char/moby_body.mpf", "|data/char/zoe_body.mpf", "|data/char/jp_body.mpf", "|data/char/elise_body.mpf",
    "|data/char/psymon_body.mpf", "|data/char/seeiah_body.mpf", "|data/char/brodi_body.mpf",
    "|data/char/marisol_body.mpf", "|data/char/zz_mmm_body.mpf", 0,
};
// Descriptive name: The file of each head model.
const char* kHeadModelFilenames[14] = {
    "|data/char/eddie_head.mpf", "|data/char/kaori_head.mpf", "|data/char/luther_head.mpf", "|data/char/mac_head.mpf",
    "|data/char/moby_head.mpf", "|data/char/zoe_head.mpf", "|data/char/jp_head.mpf", "|data/char/elise_head.mpf",
    "|data/char/psymon_head.mpf", "|data/char/seeiah_head.mpf", "|data/char/brodi_head.mpf",
    "|data/char/marisol_head.mpf", "|data/char/zz_mmm_head.mpf", 0,
};
// The files of the board and character models.
// Descriptive name: The two files of each board model (86 entries).
tHeadTextureFiles kSuitTextureFilenames[86] = {
    { "|data/char/eddie1_suit.ssh", "|data/char/eddie1_boot.ssh" },
    { "|data/char/eddie2_suit.ssh", "|data/char/eddie2_boot.ssh" },
    { "|data/char/eddie3_suit.ssh", "|data/char/eddie3_boot.ssh" },
    { "|data/char/eddie4_suit.ssh", "|data/char/eddie4_boot.ssh" },
    { "|data/char/eddie5_suit.ssh", "|data/char/eddie5_boot.ssh" },
    { "|data/char/eddie6_suit.ssh", "|data/char/eddie6_boot.ssh" },
    { "|data/char/eddie6_suit.ssh", "|data/char/eddie6_boot.ssh" },
    { "|data/char/kaori1_suit.ssh", "|data/char/kaori1_boot.ssh" },
    { "|data/char/kaori2_suit.ssh", "|data/char/kaori2_boot.ssh" },
    { "|data/char/kaori3_suit.ssh", "|data/char/kaori3_boot.ssh" },
    { "|data/char/kaori4_suit.ssh", "|data/char/kaori4_boot.ssh" },
    { "|data/char/kaori5_suit.ssh", "|data/char/kaori5_boot.ssh" },
    { "|data/char/kaori6_suit.ssh", "|data/char/kaori6_boot.ssh" },
    { "|data/char/kaori6_suit.ssh", "|data/char/kaori6_boot.ssh" },
    { "|data/char/luther1_suit.ssh", "|data/char/luther1_boot.ssh" },
    { "|data/char/luther2_suit.ssh", "|data/char/luther2_boot.ssh" },
    { "|data/char/luther3_suit.ssh", "|data/char/luther3_boot.ssh" },
    { "|data/char/luther4_suit.ssh", "|data/char/luther4_boot.ssh" },
    { "|data/char/luther5_suit.ssh", "|data/char/luther5_boot.ssh" },
    { "|data/char/luther6_suit.ssh", "|data/char/luther6_boot.ssh" },
    { "|data/char/luther6_suit.ssh", "|data/char/luther6_boot.ssh" },
    { "|data/char/mac1_suit.ssh", "|data/char/mac1_boot.ssh" },
    { "|data/char/mac2_suit.ssh", "|data/char/mac2_boot.ssh" },
    { "|data/char/mac3_suit.ssh", "|data/char/mac3_boot.ssh" },
    { "|data/char/mac4_suit.ssh", "|data/char/mac4_boot.ssh" },
    { "|data/char/mac5_suit.ssh", "|data/char/mac5_boot.ssh" },
    { "|data/char/mac6_suit.ssh", "|data/char/mac6_boot.ssh" },
    { "|data/char/mac6_suit.ssh", "|data/char/mac6_boot.ssh" },
    { "|data/char/moby1_suit.ssh", "|data/char/moby1_boot.ssh" },
    { "|data/char/moby2_suit.ssh", "|data/char/moby2_boot.ssh" },
    { "|data/char/moby3_suit.ssh", "|data/char/moby3_boot.ssh" },
    { "|data/char/moby4_suit.ssh", "|data/char/moby4_boot.ssh" },
    { "|data/char/moby5_suit.ssh", "|data/char/moby5_boot.ssh" },
    { "|data/char/moby6_suit.ssh", "|data/char/moby6_boot.ssh" },
    { "|data/char/moby6_suit.ssh", "|data/char/moby6_boot.ssh" },
    { "|data/char/zoe1_suit.ssh", "|data/char/zoe1_boot.ssh" },
    { "|data/char/zoe2_suit.ssh", "|data/char/zoe2_boot.ssh" },
    { "|data/char/zoe3_suit.ssh", "|data/char/zoe3_boot.ssh" },
    { "|data/char/zoe4_suit.ssh", "|data/char/zoe4_boot.ssh" },
    { "|data/char/zoe5_suit.ssh", "|data/char/zoe5_boot.ssh" },
    { "|data/char/zoe6_suit.ssh", "|data/char/zoe6_boot.ssh" },
    { "|data/char/zoe6_suit.ssh", "|data/char/zoe6_boot.ssh" },
    { "|data/char/jp1_suit.ssh", "|data/char/jp1_boot.ssh" }, { "|data/char/jp2_suit.ssh", "|data/char/jp2_boot.ssh" },
    { "|data/char/jp3_suit.ssh", "|data/char/jp3_boot.ssh" }, { "|data/char/jp4_suit.ssh", "|data/char/jp4_boot.ssh" },
    { "|data/char/jp5_suit.ssh", "|data/char/jp5_boot.ssh" }, { "|data/char/jp6_suit.ssh", "|data/char/jp6_boot.ssh" },
    { "|data/char/jp6_suit.ssh", "|data/char/jp6_boot.ssh" },
    { "|data/char/elise1_suit.ssh", "|data/char/elise1_boot.ssh" },
    { "|data/char/elise2_suit.ssh", "|data/char/elise2_boot.ssh" },
    { "|data/char/elise3_suit.ssh", "|data/char/elise3_boot.ssh" },
    { "|data/char/elise4_suit.ssh", "|data/char/elise4_boot.ssh" },
    { "|data/char/elise5_suit.ssh", "|data/char/elise5_boot.ssh" },
    { "|data/char/elise6_suit.ssh", "|data/char/elise6_boot.ssh" },
    { "|data/char/elise6_suit.ssh", "|data/char/elise6_boot.ssh" },
    { "|data/char/psymon1_suit.ssh", "|data/char/psymon1_boot.ssh" },
    { "|data/char/psymon2_suit.ssh", "|data/char/psymon2_boot.ssh" },
    { "|data/char/psymon3_suit.ssh", "|data/char/psymon3_boot.ssh" },
    { "|data/char/psymon4_suit.ssh", "|data/char/psymon4_boot.ssh" },
    { "|data/char/psymon5_suit.ssh", "|data/char/psymon5_boot.ssh" },
    { "|data/char/psymon6_suit.ssh", "|data/char/psymon6_boot.ssh" },
    { "|data/char/psymon6_suit.ssh", "|data/char/psymon6_boot.ssh" },
    { "|data/char/seeiah1_suit.ssh", "|data/char/seeiah1_boot.ssh" },
    { "|data/char/seeiah2_suit.ssh", "|data/char/seeiah2_boot.ssh" },
    { "|data/char/seeiah3_suit.ssh", "|data/char/seeiah3_boot.ssh" },
    { "|data/char/seeiah4_suit.ssh", "|data/char/seeiah4_boot.ssh" },
    { "|data/char/seeiah5_suit.ssh", "|data/char/seeiah5_boot.ssh" },
    { "|data/char/seeiah6_suit.ssh", "|data/char/seeiah6_boot.ssh" },
    { "|data/char/seeiah6_suit.ssh", "|data/char/seeiah6_boot.ssh" },
    { "|data/char/brodi1_suit.ssh", "|data/char/brodi1_boot.ssh" },
    { "|data/char/brodi2_suit.ssh", "|data/char/brodi2_boot.ssh" },
    { "|data/char/brodi3_suit.ssh", "|data/char/brodi3_boot.ssh" },
    { "|data/char/brodi4_suit.ssh", "|data/char/brodi4_boot.ssh" },
    { "|data/char/brodi5_suit.ssh", "|data/char/brodi5_boot.ssh" },
    { "|data/char/brodi6_suit.ssh", "|data/char/brodi6_boot.ssh" },
    { "|data/char/brodi6_suit.ssh", "|data/char/brodi6_boot.ssh" },
    { "|data/char/marisol1_suit.ssh", "|data/char/marisol1_boot.ssh" },
    { "|data/char/marisol2_suit.ssh", "|data/char/marisol2_boot.ssh" },
    { "|data/char/marisol3_suit.ssh", "|data/char/marisol3_boot.ssh" },
    { "|data/char/marisol4_suit.ssh", "|data/char/marisol4_boot.ssh" },
    { "|data/char/marisol5_suit.ssh", "|data/char/marisol5_boot.ssh" },
    { "|data/char/marisol6_suit.ssh", "|data/char/marisol6_boot.ssh" },
    { "|data/char/marisol6_suit.ssh", "|data/char/marisol6_boot.ssh" },
    { "|data/char/mmm1_suit.ssh", "|data/char/mmm1_boot.ssh" },
    { "|data/char/mallora_suit.ssh", "|data/char/elise1_boot.ssh" }
};
// Descriptive name: The two files of each head's textures, head and helmet.
tHeadTextureFiles kHeadTextureFilenames[13] = {
    { "|data/char/eddie_head.ssh", "|data/char/eddie_helm.ssh" },
    { "|data/char/kaori_head.ssh", "|data/char/kaori_helm.ssh" },
    { "|data/char/luther_head.ssh", "|data/char/luther_helm.ssh" },
    { "|data/char/mac_head.ssh", "|data/char/mac_helm.ssh" },
    { "|data/char/moby_head.ssh", "|data/char/moby_helm.ssh" },
    { "|data/char/zoe_head.ssh", "|data/char/zoe_helm.ssh" }, { "|data/char/jp_head.ssh", "|data/char/jp_helm.ssh" },
    { "|data/char/elise_head.ssh", "|data/char/elise_helm.ssh" },
    { "|data/char/psymon_head.ssh", "|data/char/psymon_helm.ssh" },
    { "|data/char/seeiah_head.ssh", "|data/char/seeiah_helm.ssh" },
    { "|data/char/brodi_head.ssh", "|data/char/brodi_helm.ssh" },
    { "|data/char/marisol_head.ssh", "|data/char/marisol_helm.ssh" },
    { "|data/char/mmm_head.ssh", "|data/char/mmm_helm.ssh" }
};

// Descriptive name: The file of each board's textures.
const char* kBoardTextureFilenames[146] = {
    "|data/char/eddie1_bord.ssh", "|data/char/eddie2_bord.ssh", "|data/char/eddie3_bord.ssh",
    "|data/char/eddie4_bord.ssh", "|data/char/eddie5_bord.ssh", "|data/char/eddie6_bord.ssh",
    "|data/char/eddie7_bord.ssh", "|data/char/eddie8_bord.ssh", "|data/char/eddie9_bord.ssh",
    "|data/char/eddie10_bord.ssh", "|data/char/eddie11_bord.ssh", "|data/char/eddie12_bord.ssh",
    "|data/char/kaori1_bord.ssh", "|data/char/kaori2_bord.ssh", "|data/char/kaori3_bord.ssh",
    "|data/char/kaori4_bord.ssh", "|data/char/kaori5_bord.ssh", "|data/char/kaori6_bord.ssh",
    "|data/char/kaori7_bord.ssh", "|data/char/kaori8_bord.ssh", "|data/char/kaori9_bord.ssh",
    "|data/char/kaori10_bord.ssh", "|data/char/kaori11_bord.ssh", "|data/char/kaori12_bord.ssh",
    "|data/char/luther1_bord.ssh", "|data/char/luther2_bord.ssh", "|data/char/luther3_bord.ssh",
    "|data/char/luther4_bord.ssh", "|data/char/luther5_bord.ssh", "|data/char/luther6_bord.ssh",
    "|data/char/luther7_bord.ssh", "|data/char/luther8_bord.ssh", "|data/char/luther9_bord.ssh",
    "|data/char/luther10_bord.ssh", "|data/char/luther11_bord.ssh", "|data/char/luther12_bord.ssh",
    "|data/char/mac1_bord.ssh", "|data/char/mac2_bord.ssh", "|data/char/mac3_bord.ssh", "|data/char/mac4_bord.ssh",
    "|data/char/mac5_bord.ssh", "|data/char/mac6_bord.ssh", "|data/char/mac7_bord.ssh", "|data/char/mac8_bord.ssh",
    "|data/char/mac9_bord.ssh", "|data/char/mac10_bord.ssh", "|data/char/mac11_bord.ssh", "|data/char/mac12_bord.ssh",
    "|data/char/moby1_bord.ssh", "|data/char/moby2_bord.ssh", "|data/char/moby3_bord.ssh", "|data/char/moby4_bord.ssh",
    "|data/char/moby5_bord.ssh", "|data/char/moby6_bord.ssh", "|data/char/moby7_bord.ssh", "|data/char/moby8_bord.ssh",
    "|data/char/moby9_bord.ssh", "|data/char/moby10_bord.ssh", "|data/char/moby11_bord.ssh",
    "|data/char/moby12_bord.ssh", "|data/char/zoe1_bord.ssh", "|data/char/zoe2_bord.ssh", "|data/char/zoe3_bord.ssh",
    "|data/char/zoe4_bord.ssh", "|data/char/zoe5_bord.ssh", "|data/char/zoe6_bord.ssh", "|data/char/zoe7_bord.ssh",
    "|data/char/zoe8_bord.ssh", "|data/char/zoe9_bord.ssh", "|data/char/zoe10_bord.ssh", "|data/char/zoe11_bord.ssh",
    "|data/char/zoe12_bord.ssh", "|data/char/jp1_bord.ssh", "|data/char/jp2_bord.ssh", "|data/char/jp3_bord.ssh",
    "|data/char/jp4_bord.ssh", "|data/char/jp5_bord.ssh", "|data/char/jp6_bord.ssh", "|data/char/jp7_bord.ssh",
    "|data/char/jp8_bord.ssh", "|data/char/jp9_bord.ssh", "|data/char/jp10_bord.ssh", "|data/char/jp11_bord.ssh",
    "|data/char/jp12_bord.ssh", "|data/char/elise1_bord.ssh", "|data/char/elise2_bord.ssh",
    "|data/char/elise3_bord.ssh", "|data/char/elise4_bord.ssh", "|data/char/elise5_bord.ssh",
    "|data/char/elise6_bord.ssh", "|data/char/elise7_bord.ssh", "|data/char/elise8_bord.ssh",
    "|data/char/elise9_bord.ssh", "|data/char/elise10_bord.ssh", "|data/char/elise11_bord.ssh",
    "|data/char/elise12_bord.ssh", "|data/char/psymon1_bord.ssh", "|data/char/psymon2_bord.ssh",
    "|data/char/psymon3_bord.ssh", "|data/char/psymon4_bord.ssh", "|data/char/psymon5_bord.ssh",
    "|data/char/psymon6_bord.ssh", "|data/char/psymon7_bord.ssh", "|data/char/psymon8_bord.ssh",
    "|data/char/psymon9_bord.ssh", "|data/char/psymon10_bord.ssh", "|data/char/psymon11_bord.ssh",
    "|data/char/psymon12_bord.ssh", "|data/char/seeiah1_bord.ssh", "|data/char/seeiah2_bord.ssh",
    "|data/char/seeiah3_bord.ssh", "|data/char/seeiah4_bord.ssh", "|data/char/seeiah5_bord.ssh",
    "|data/char/seeiah6_bord.ssh", "|data/char/seeiah7_bord.ssh", "|data/char/seeiah8_bord.ssh",
    "|data/char/seeiah9_bord.ssh", "|data/char/seeiah10_bord.ssh", "|data/char/seeiah11_bord.ssh",
    "|data/char/seeiah12_bord.ssh", "|data/char/brodi1_bord.ssh", "|data/char/brodi2_bord.ssh",
    "|data/char/brodi3_bord.ssh", "|data/char/brodi4_bord.ssh", "|data/char/brodi5_bord.ssh",
    "|data/char/brodi6_bord.ssh", "|data/char/brodi7_bord.ssh", "|data/char/brodi8_bord.ssh",
    "|data/char/brodi9_bord.ssh", "|data/char/brodi10_bord.ssh", "|data/char/brodi11_bord.ssh",
    "|data/char/brodi12_bord.ssh", "|data/char/marisol1_bord.ssh", "|data/char/marisol2_bord.ssh",
    "|data/char/marisol3_bord.ssh", "|data/char/marisol4_bord.ssh", "|data/char/marisol5_bord.ssh",
    "|data/char/marisol6_bord.ssh", "|data/char/marisol7_bord.ssh", "|data/char/marisol8_bord.ssh",
    "|data/char/marisol9_bord.ssh", "|data/char/marisol10_bord.ssh", "|data/char/marisol11_bord.ssh",
    "|data/char/marisol12_bord.ssh", "|data/char/mallora_bord.ssh", "|data/char/mmm1_bord.ssh",
};
// Descriptive name: The path of the board models' file.
const char* kpBoardModelFilename = "|data/char/board.mpf";
int D_00341F9C = 0;
int D_00341FA0 = 0;
int D_00341FA4 = 0;
int D_00341FA8 = 0;
int D_00341FAC = 0;
int D_00341FB0[4] = { 0 };
