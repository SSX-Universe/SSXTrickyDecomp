#ifndef FE_FE3DPICTURES_H
#define FE_FE3DPICTURES_H

// Descriptive file name.
// Descriptive names, after what each is drawn for: the front end's pictures (cFE3DIcon::Texture). The others stay numbers.
enum tFrontEndPicture {
    kFEPicture_Plain = -5, // an area of one colour
    kFEPicture_PreviousArrow = 0x03, // turned for up and down
    kFEPicture_NextArrow = 0x04,
    // The two panels of a screen are drawn in halves: an edge, and the area next to it.
    kFEPicture_TopPanelEdgeLeft = 0x05,
    kFEPicture_TopPanelEdgeRight = 0x06,
    kFEPicture_BottomPanelEdgeLeft = 0x07,
    kFEPicture_BottomPanelEdgeRight = 0x08,
    kFEPicture_BottomPanelLeft = 0x0B,
    kFEPicture_BottomPanelRight = 0x0C,
    kFEPicture_TopPanelLeft = 0x0D,
    kFEPicture_TopPanelRight = 0x0E,
    // The edges of a dialog at the top of the screen, and of one in its middle.
    kFEPicture_TopDialogBottomLeft = 0x11,
    kFEPicture_TopDialogBottomRight = 0x12,
    kFEPicture_DialogBottomLeft = 0x15,
    kFEPicture_DialogBottomRight = 0x16,
    kFEPicture_DialogTopLeft = 0x17,
    kFEPicture_DialogTopRight = 0x18,
    kFEPicture_OptionBarEmpty = 0x19,
    kFEPicture_OptionBarFilled = 0x1A,
    kFEPicture_RankReached = 0x1B,
    kFEPicture_Rank = 0x1C, // one the rider still has to reach
    kFEPicture_BarFilled = 0x1D,
    kFEPicture_BarEnd = 0x1E,
    kFEPicture_BarEmpty = 0x1F,
    kFEPicture_TitleEnd = 0x20, // the right end of the bar behind a screen's title
    kFEPicture_TitleBar = 0x21,
    kFEPicture_ProfileEdge = 0x28,
    kFEPicture_TrickBookFrame = 0x29,
    kFEPicture_LetterCursor = 0x2A,
    kFEPicture_TrickNameBack = 0x2B,
    kFEPicture_NameEdge = 0x2C, // an end of the bar behind the name that is typed
    kFEPicture_TrickCursor = 0x2E,
    kFEPicture_DVDBackground = 0x2F,
    kFEPicture_DVDLogo = 0x30,
    kFEPicture_DVDPulsing0 = 0x31, // the four pictures at the bottom that grow and shrink
    kFEPicture_DVDPulsing1 = 0x32,
    kFEPicture_DVDPulsing2 = 0x33,
    kFEPicture_DVDPulsing3 = 0x34,
    kFEPicture_DVDArrow = 0x35,
    kFEPicture_DVDPlaying = 0x37,
    kFEPicture_MedalBronze = 0x38,
    kFEPicture_MedalSilver = 0x39,
    kFEPicture_MedalGold = 0x3A,
    kFEPicture_DeleteKey = 0x3B, // of the name entry
    kFEPicture_TrickBookTile = 0x3C,
    kFEPicture_Controller = 0x3D,
    kFEPicture_Circle = 79,
    kFEPicture_Triangle = 80,
    kFEPicture_Cross = 81,
    kFEPicture_Square = 82,
    // The DVD screen's: one for each entry of its menu, then one for each rider whose voice is known.
    kFEPicture_DVDSSX = 0x68,
    kFEPicture_DVDTracks = 0x69,
    kFEPicture_DVDTricks = 0x6A,
    kFEPicture_DVDCharacters = 0x6B,
    kFEPicture_DVDVoices = 0x6C,
    kFEPicture_DVDMusic = 0x6D,
    kFEPicture_DVDAudio = 0x6E,
    kFEPicture_DVDJukebox = 0x6F,
    kFEPicture_DVDDemos = 0x70,
    kFEPicture_DVDEddie = 0x71,
    kFEPicture_DVDLuther = 0x72,
    kFEPicture_DVDMac = 0x73,
    kFEPicture_DVDMoby = 0x74,
    kFEPicture_DVDZoe = 0x75,
    kFEPicture_DVDElise = 0x76,
    kFEPicture_DVDPsymon = 0x77,
    kFEPicture_DVDSeeiah = 0x78,
    kFEPicture_DVDBrodi = 0x79,
    kFEPicture_DVDMarisol = 0x7A,
    kFEPicture_TrickVideo = 0x7B, // the picture that the trick book's movies are drawn into
    // These are loaded again for each rider: the pictures of the profile's pages, and those of the trick book in the same places.
    kFEPicture_ProfileBiography = 0x7C,
    kFEPicture_ProfileStatus = 0x7D, // the backstory's too
    kFEPicture_ProfileBests = 0x7E,
    kFEPicture_ProfileInterview = 0x7F,
    kFEPicture_FirstTrick = 0x7C,
    kFEPicture_TrickBookPortrait = 0x86,
};

#endif /* FE_FE3DPICTURES_H */
