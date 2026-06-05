#ifndef WALL_TILES_H
#define WALL_TILES_H

/** @file wall_tiles.h @brief XPM wall-tile data, indexed by the open-neighbour bitmask. */

/*
 * 16 wall tile XPMs indexed by open-side bitmask:
 *   bit 0 (1) = UP open    (no wall above  → top border)
 *   bit 1 (2) = DOWN open  (no wall below  → bottom border)
 *   bit 2 (4) = LEFT open  (no wall left   → left border)
 *   bit 3 (8) = RIGHT open (no wall right  → right border)
 *
 * Each tile is 16×16, 2-pixel blue border on open sides.
 */

/* 0: no open sides */
static const char *wall_tile_xpm_0[] = {"16 16 2 1",". c #000000","W c #2121FF",
"................","................","................","................",
"................","................","................","................",
"................","................","................","................",
"................","................","................","................"};

/* 1: UP */
static const char *wall_tile_xpm_1[] = {"16 16 2 1",". c #000000","W c #2121FF",
"WWWWWWWWWWWWWWWW","WWWWWWWWWWWWWWWW",
"................","................","................","................",
"................","................","................","................",
"................","................","................","................",
"................","................"};

/* 2: DOWN */
static const char *wall_tile_xpm_2[] = {"16 16 2 1",". c #000000","W c #2121FF",
"................","................","................","................",
"................","................","................","................",
"................","................","................","................",
"................","................",
"WWWWWWWWWWWWWWWW","WWWWWWWWWWWWWWWW"};

/* 3: UP+DOWN */
static const char *wall_tile_xpm_3[] = {"16 16 2 1",". c #000000","W c #2121FF",
"WWWWWWWWWWWWWWWW","WWWWWWWWWWWWWWWW",
"................","................","................","................",
"................","................","................","................",
"................","................","................","................",
"WWWWWWWWWWWWWWWW","WWWWWWWWWWWWWWWW"};

/* 4: LEFT */
static const char *wall_tile_xpm_4[] = {"16 16 2 1",". c #000000","W c #2121FF",
"WW..............","WW..............","WW..............","WW..............",
"WW..............","WW..............","WW..............","WW..............",
"WW..............","WW..............","WW..............","WW..............",
"WW..............","WW..............","WW..............","WW.............."};

/* 5: UP+LEFT */
static const char *wall_tile_xpm_5[] = {"16 16 2 1",". c #000000","W c #2121FF",
"WWWWWWWWWWWWWWWW","WWWWWWWWWWWWWWWW",
"WW..............","WW..............","WW..............","WW..............",
"WW..............","WW..............","WW..............","WW..............",
"WW..............","WW..............","WW..............","WW..............",
"WW..............","WW.............."};

/* 6: DOWN+LEFT */
static const char *wall_tile_xpm_6[] = {"16 16 2 1",". c #000000","W c #2121FF",
"WW..............","WW..............","WW..............","WW..............",
"WW..............","WW..............","WW..............","WW..............",
"WW..............","WW..............","WW..............","WW..............",
"WW..............","WW..............",
"WWWWWWWWWWWWWWWW","WWWWWWWWWWWWWWWW"};

/* 7: UP+DOWN+LEFT */
static const char *wall_tile_xpm_7[] = {"16 16 2 1",". c #000000","W c #2121FF",
"WWWWWWWWWWWWWWWW","WWWWWWWWWWWWWWWW",
"WW..............","WW..............","WW..............","WW..............",
"WW..............","WW..............","WW..............","WW..............",
"WW..............","WW..............","WW..............","WW..............",
"WWWWWWWWWWWWWWWW","WWWWWWWWWWWWWWWW"};

/* 8: RIGHT */
static const char *wall_tile_xpm_8[] = {"16 16 2 1",". c #000000","W c #2121FF",
"..............WW","..............WW","..............WW","..............WW",
"..............WW","..............WW","..............WW","..............WW",
"..............WW","..............WW","..............WW","..............WW",
"..............WW","..............WW","..............WW","..............WW"};

/* 9: UP+RIGHT */
static const char *wall_tile_xpm_9[] = {"16 16 2 1",". c #000000","W c #2121FF",
"WWWWWWWWWWWWWWWW","WWWWWWWWWWWWWWWW",
"..............WW","..............WW","..............WW","..............WW",
"..............WW","..............WW","..............WW","..............WW",
"..............WW","..............WW","..............WW","..............WW",
"..............WW","..............WW"};

/* 10: DOWN+RIGHT */
static const char *wall_tile_xpm_10[] = {"16 16 2 1",". c #000000","W c #2121FF",
"..............WW","..............WW","..............WW","..............WW",
"..............WW","..............WW","..............WW","..............WW",
"..............WW","..............WW","..............WW","..............WW",
"..............WW","..............WW",
"WWWWWWWWWWWWWWWW","WWWWWWWWWWWWWWWW"};

/* 11: UP+DOWN+RIGHT */
static const char *wall_tile_xpm_11[] = {"16 16 2 1",". c #000000","W c #2121FF",
"WWWWWWWWWWWWWWWW","WWWWWWWWWWWWWWWW",
"..............WW","..............WW","..............WW","..............WW",
"..............WW","..............WW","..............WW","..............WW",
"..............WW","..............WW","..............WW","..............WW",
"WWWWWWWWWWWWWWWW","WWWWWWWWWWWWWWWW"};

/* 12: LEFT+RIGHT */
static const char *wall_tile_xpm_12[] = {"16 16 2 1",". c #000000","W c #2121FF",
"WW............WW","WW............WW","WW............WW","WW............WW",
"WW............WW","WW............WW","WW............WW","WW............WW",
"WW............WW","WW............WW","WW............WW","WW............WW",
"WW............WW","WW............WW","WW............WW","WW............WW"};

/* 13: UP+LEFT+RIGHT */
static const char *wall_tile_xpm_13[] = {"16 16 2 1",". c #000000","W c #2121FF",
"WWWWWWWWWWWWWWWW","WWWWWWWWWWWWWWWW",
"WW............WW","WW............WW","WW............WW","WW............WW",
"WW............WW","WW............WW","WW............WW","WW............WW",
"WW............WW","WW............WW","WW............WW","WW............WW",
"WW............WW","WW............WW"};

/* 14: DOWN+LEFT+RIGHT */
static const char *wall_tile_xpm_14[] = {"16 16 2 1",". c #000000","W c #2121FF",
"WW............WW","WW............WW","WW............WW","WW............WW",
"WW............WW","WW............WW","WW............WW","WW............WW",
"WW............WW","WW............WW","WW............WW","WW............WW",
"WW............WW","WW............WW",
"WWWWWWWWWWWWWWWW","WWWWWWWWWWWWWWWW"};

/* 15: UP+DOWN+LEFT+RIGHT (isolated tile) */
static const char *wall_tile_xpm_15[] = {"16 16 2 1",". c #000000","W c #2121FF",
"WWWWWWWWWWWWWWWW","WWWWWWWWWWWWWWWW",
"WW............WW","WW............WW","WW............WW","WW............WW",
"WW............WW","WW............WW","WW............WW","WW............WW",
"WW............WW","WW............WW","WW............WW","WW............WW",
"WWWWWWWWWWWWWWWW","WWWWWWWWWWWWWWWW"};

static const char **wall_tile_xpms[16] = {
    wall_tile_xpm_0,  wall_tile_xpm_1,  wall_tile_xpm_2,  wall_tile_xpm_3,
    wall_tile_xpm_4,  wall_tile_xpm_5,  wall_tile_xpm_6,  wall_tile_xpm_7,
    wall_tile_xpm_8,  wall_tile_xpm_9,  wall_tile_xpm_10, wall_tile_xpm_11,
    wall_tile_xpm_12, wall_tile_xpm_13, wall_tile_xpm_14, wall_tile_xpm_15
};

#endif
