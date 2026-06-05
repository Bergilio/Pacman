#ifndef LAYOUT_H
#define LAYOUT_H

/**
 * @file layout.h
 * @brief On-screen UI geometry — button/panel positions and the input-scheme grid.
 *
 * Shared by the views (which draw these) and the controllers (which hit-test the mouse
 * against them). Kept out of model.h so the game/serial/driver layers never depend on
 * where a button happens to sit. Needs SCREEN_W/SCREEN_H and INPUT_SCHEME_COUNT from model.h.
 */
#include "../model/model.h"

#define MENU_OPT_X   250
#define MENU_OPT_Y0  220
#define MENU_OPT_W   300
#define MENU_OPT_H   44
#define MENU_OPT_GAP 56

/* geometria do painel de pausa – partilhada entre view.c e controller.c */
#define PAUSE_PANEL_W  340
#define PAUSE_PANEL_H  290
#define PAUSE_PANEL_X  ((SCREEN_W - PAUSE_PANEL_W) / 2)
#define PAUSE_PANEL_Y  ((SCREEN_H - PAUSE_PANEL_H) / 2)

#define PAUSE_OPT_W   260
#define PAUSE_OPT_H    44
#define PAUSE_OPT_GAP  56
#define PAUSE_OPT_X   ((SCREEN_W - PAUSE_OPT_W) / 2)
#define PAUSE_OPT_Y0  (PAUSE_PANEL_Y + 90)

/* geometria do painel de fim de jogo (win/lose/waiting) */
#define END_PANEL_W  400
#define END_PANEL_H  330
#define END_PANEL_X  ((SCREEN_W - END_PANEL_W) / 2)
#define END_PANEL_Y  ((SCREEN_H - END_PANEL_H) / 2)

#define END_OPT_W   280
#define END_OPT_H    48
#define END_OPT_GAP  64
#define END_OPT_X   ((SCREEN_W - END_OPT_W) / 2)
#define END_OPT_Y0  (END_PANEL_Y + 175)

/* input grid (settings + mp-setup) */
#define GRID_BTN_W        130
#define GRID_BTN_H         48
#define GRID_BTN_GAP       24
#define GRID_LABEL_W      110
#define GRID_LABEL_GAP     30
#define GRID_START_Y      210
#define GRID_ROW_STEP      90
#define GRID_TOTAL_W      (GRID_LABEL_W + GRID_LABEL_GAP + INPUT_SCHEME_COUNT * (GRID_BTN_W + GRID_BTN_GAP) - GRID_BTN_GAP)
#define GRID_LEFT         ((SCREEN_W - GRID_TOTAL_W) / 2)
#define GRID_BTNS_X       (GRID_LEFT + GRID_LABEL_W + GRID_LABEL_GAP)

#endif
