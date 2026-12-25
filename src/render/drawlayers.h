#ifndef RENDER_DRAWLAYERS_H
#define RENDER_DRAWLAYERS_H

// The draw layers (cGraphicsMan::SetDrawLayer), from 0 to 19: a higher one is drawn later, so that it lies on top. All the names
// are descriptive, after what is drawn in the layer. Each screen counts for itself, so the same number has several names. A
// panel (drawBackdrop) takes the layer it is given and the next one, a shadowed text its own and the one below.

// The world of a race, and the last layer, which lies on top of everything.
enum tDrawLayer {
    DRAW_LAYER_SKY = 0,
    DRAW_LAYER_SHADOW_TEXTURE = 1, // the riders' shadows, before the terrain that shows them
    DRAW_LAYER_TERRAIN = 2, // and the trails of the boards on it
    DRAW_LAYER_SCENE = 2, // the front end's scene, under its texts and pictures
    DRAW_LAYER_OBJECTS = 3, // where a frame starts
    DRAW_LAYER_FOG = 4,
    DRAW_LAYER_BLACK_SCREEN = 6, // the black before and on the start screen, and before a race is left
    DRAW_LAYER_TOP = 19
};

// The overlays of a race.
enum tOverlayLayer {
    // Where each overlay's two passes start.
    OVERLAY_LAYER_BACK = 4,
    OVERLAY_LAYER_FRONT = 9,

    FINISH_LAYER_TIME = 7,
    FINISH_LAYER_MEDAL = 13, // and the place
    FADE_LAYER = 11, // the white of a rider's fade

    // The results and the entry of a name.
    RESULTS_LAYER_PANEL = 5,
    RESULTS_LAYER_DIVIDER = 5,
    RESULTS_LAYER_TEXT = 7,
    RESULTS_LAYER_MEDAL = 7,
    RESULTS_LAYER_LETTER_CURSOR = 7,
    RESULTS_LAYER_LIST_MEDAL = 15,
    RESULTS_LAYER_CHANGE_BAR_BACK = 16, // of the bars that show how a value has changed
    RESULTS_LAYER_CHANGE_BAR = 17,

    // The points that are given out after a race.
    POINTS_LAYER_PANEL = 12,
    POINTS_LAYER_CONTENTS = 15,

    // The pause menu, the choice of what comes next and the help before a race.
    MENU_LAYER_PANEL = 14,
    MENU_LAYER_CONTENTS = 16,
    MENU_LAYER_BAR_EMPTY = 16,
    MENU_LAYER_BAR_FILLED = 17,
    MENU_LAYER_HELP_TEXT = 17,

    // The question or message on top of another panel.
    MESSAGE_LAYER_PANEL = 16,
    MESSAGE_LAYER_TEXT = 18,
    PROMPT_LAYER_PANEL = 17
};

// The memory card's screens.
enum tSaveLayer {
    SAVE_LAYER_PANEL = 5,
    SAVE_LAYER_SELECTION = 10, // the bar behind the selected line
    SAVE_LAYER_DEVICES = 11, // the title and the cards above the selected one
    SAVE_LAYER_CARD = 13, // the card's name and status
    SAVE_LAYER_TITLE = 14,
    SAVE_LAYER_LIST = 14,

    SAVING_LAYER_PANEL = 14,
    SAVING_LAYER_BAR_EMPTY = 15,
    SAVING_LAYER_BAR_LINES = 16,
    SAVING_LAYER_BAR_FILLED = 17,
    SAVING_LAYER_BAR_FRAME = 18 // drawBox goes one up for the frame, and the text follows there
};

// The replay's panel and menu.
enum tReplayLayer {
    REPLAY_LAYER_TITLE = 6,
    REPLAY_LAYER_PANEL = 10,
    REPLAY_LAYER_PANEL_CORNERS = 12,
    REPLAY_LAYER_CONTENTS = 13, // the timeline and what the buttons do
    REPLAY_LAYER_BUTTONS = 14,
    REPLAY_LAYER_PRESSED = 15, // the part of the d-pad to press
    REPLAY_LAYER_CAMERA_TEXT = 17,
    REPLAY_LAYER_MENU = 15,
    REPLAY_LAYER_MENU_TITLE = 17
};

// The lessons.
enum tLessonLayer {
    LESSON_LAYER_PANEL = 4,
    LESSON_LAYER_TRICKS = 6, // the title, and the pictures of the tricks
    LESSON_LAYER_CONTROLLER = 8,
    LESSON_LAYER_DIMMING = 8,
    LESSON_LAYER_BUTTONS = 9, // the pressed ones, on the controller
    LESSON_LAYER_MENU = 16
};

// The loading screens.
enum tLoadLayer {
    LOAD_LAYER_BACKDROP = 4,
    LOAD_LAYER_BORDER = 5,
    LOAD_LAYER_STRIP = 6, // the black one along the top
    LOAD_LAYER_TWO_PLAYER_TEXT = 6,
    LOAD_LAYER_LINES = 7,
    LOAD_LAYER_PICTURE = 7,
    LOAD_LAYER_PANEL = 7, // takes four layers: the shadow, the picture and the text
    LOAD_LAYER_MAP = 8,
    LOAD_LAYER_CIRCUIT = 8,
    LOAD_LAYER_MAP_MARKER = 9,
    LOAD_LAYER_LOADING_TEXT = 9,
    LOAD_LAYER_FLAKE = 10,
    LOAD_LAYER_TRACK_TEXT = 10,
    LOAD_LAYER_MENU_TEXT = 12 // on the way to the front end or the lessons
};

#endif /* RENDER_DRAWLAYERS_H */
