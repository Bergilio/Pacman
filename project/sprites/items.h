#ifndef ITEMS_H
#define ITEMS_H

/** @file items.h @brief XPM sprite data: pellets and the collectible fruits. */

// Small Pellet (Square, 4x4 pixels center)
static const char *pellet_small_xpm[] = {
  "16 16 2 1",
  "  c None",
  "p c #FFB8AE",
  "                ",
  "                ",
  "                ",
  "                ",
  "                ",
  "                ",
  "      pppp      ",
  "      pppp      ",
  "      pppp      ",
  "      pppp      ",
  "                ",
  "                ",
  "                ",
  "                ",
  "                ",
  "                "
};

// Large Energizer Pellet (Round, 8x10 pixels center)
static const char *pellet_large_xpm[] = {
  "16 16 2 1",
  "  c None",
  "p c #FFB8AE",
  "                ",
  "                ",
  "                ",
  "      pppp      ",
  "    pppppppp    ",
  "   pppppppppp   ",
  "   pppppppppp   ",
  "   pppppppppp   ",
  "   pppppppppp   ",
  "    pppppppp    ",
  "      pppp      ",
  "                ",
  "                ",
  "                ",
  "                ",
  "                "
};

// Fruit 1: Cherries (Classic Pac-Man level 1)
static const char *fruit_cherry_xpm[] = {
  "16 16 5 1",
  "  c None",
  "r c #FF0000",
  "g c #00C800",
  "w c #FFFFFF",
  "d c #9E0000",
  "      ggg       ",
  "     g   g      ",
  "    g     g     ",
  "   g      g     ",
  "  g        g    ",
  "  g   rrr  g    ",
  "     rwwwr      ",
  " rrr rdddr      ",
  "rwwwr rrr   rrr ",
  "rdddr      rwwwr",
  " rrr       rdddr",
  "            rrr ",
  "                ",
  "                ",
  "                ",
  "                "
};

// Fruit 2: Strawberry (Level 2)
static const char *fruit_strawberry_xpm[] = {
  "16 16 6 1",
  "  c None",
  "g c #00C800",
  "r c #FF0000",
  "w c #FFFFFF",
  "y c #FFFF00",
  "d c #9E0000",
  "     gggggg     ",
  "    g gggg g    ",
  "    rrrrrrrr    ",
  "   rrryyrrrr    ",
  "  rrrrrrrrrrr   ",
  "  rrwrrrrwrrr   ",
  "  rrrrrrrrrrr   ",
  "   rrryyrrrr    ",
  "   rrwrrrrrr    ",
  "    rrrrrrr     ",
  "    rrryyrr     ",
  "     rrrrr      ",
  "      rrr       ",
  "       r        ",
  "                ",
  "                "
};

// Fruit 3: Orange/Peach (Levels 3 & 4)
static const char *fruit_orange_xpm[] = {
  "16 16 5 1",
  "  c None",
  "o c #FF9E00",
  "g c #00C800",
  "w c #FFFFFF",
  "d c #C06000",
  "      ggg       ",
  "     g          ",
  "      oo        ",
  "    oooooo      ",
  "   oooooooo     ",
  "  oooooooooo    ",
  "  oowwwwoooo    ",
  " oowwwwwwddoo   ",
  " oowwwwwwddoo   ",
  "  ooddddddoo    ",
  "  oooooooooo    ",
  "   oooooooo     ",
  "    oooooo      ",
  "      oo        ",
  "                ",
  "                "
};

// Fruit 4: Apple (Levels 5 & 6)
static const char *fruit_apple_xpm[] = {
  "16 16 5 1",
  "  c None",
  "r c #FF0000",
  "g c #00C800",
  "w c #FFFFFF",
  "d c #9E0000",
  "       gg       ",
  "      g         ",
  "     rrrrrr     ",
  "    rrrrrrrr    ",
  "   rrrrrrrrrr   ",
  "  rrwwrrrrrrrr  ",
  "  rwwwrrrrrrrr  ",
  "  rrwwrrrrddrr  ",
  "  rrrrrrrrddrr  ",
  "  rrrrrrrrddrr  ",
  "   rrrrrrrrrr   ",
  "    rrrrrrrr    ",
  "     rr  rr     ",
  "                ",
  "                ",
  "                "
};

// Fruit 5: Melon (Levels 7 & 8)
static const char *fruit_melon_xpm[] = {
  "16 16 4 1",
  "  c None",
  "g c #00FF00",
  "d c #008000",
  "w c #FFFFFF",
  "      gggg      ",
  "    ggddddgg    ",
  "   gddwwwwddg   ",
  "  gdwwddddwwdg  ",
  "  gwwddddddwwg  ",
  " gddddddddddddg ",
  " gddddddddddddg ",
  " gddddddddddddg ",
  "  gwwddddddwwg  ",
  "  gdwwddddwwdg  ",
  "   gddwwwwddg   ",
  "    ggddddgg    ",
  "      gggg      ",
  "                ",
  "                ",
  "                "
};

// Fruit 6: Galaxian Boss (Levels 9 & 10)
static const char *fruit_galaxian_xpm[] = {
  "16 16 5 1",
  "  c None",
  "b c #0000FF",
  "y c #FFFF00",
  "r c #FF0000",
  "w c #FFFFFF",
  "       rr       ",
  "      rrrr      ",
  "      wwww      ",
  "     wbbbbw     ",
  "    wbbbbbbw    ",
  "    wbyyyybw    ",
  "   rbyyyyyybr   ",
  "   rbyyyyyybr   ",
  "  rrbyyyyyybrr  ",
  "  wwbyyyyyybww  ",
  "  w bbyyyybb w  ",
  "    bbbbbbbb    ",
  "     bb  bb     ",
  "     rr  rr     ",
  "                ",
  "                "
};

// Fruit 7: Bell (Levels 11 & 12)
static const char *fruit_bell_xpm[] = {
  "16 16 5 1",
  "  c None",
  "y c #FFFF00",
  "w c #FFFFFF",
  "d c #C8A000",
  "b c #808080",
  "      yyyy      ",
  "     yyyyyy     ",
  "    yywwddyy    ",
  "    yywwddyy    ",
  "    yywwddyy    ",
  "    yywwddyy    ",
  "   yyyyyyyyyy   ",
  "  yyyyyyyyyyyy  ",
  " yyyyyyyyyyyyyy ",
  " yyyyyyyyyyyyyy ",
  "yyyyyyyyyyyyyyyy",
  " yyyyyywwddyyyy ",
  "      bbbb      ",
  "      bbbb      ",
  "                ",
  "                "
};

// Fruit 8: Key (Level 13+)
static const char *fruit_key_xpm[] = {
  "16 16 4 1",
  "  c None",
  "w c #FFFFFF",
  "g c #A0A0A0",
  "d c #505050",
  "      wwww      ",
  "    wwggggww    ",
  "   wwgg  ggww   ",
  "   wwg    gww   ",
  "   wwg    gww   ",
  "   wwgg  ggww   ",
  "    wwggggww    ",
  "      wwww      ",
  "      wggw      ",
  "      wggw ww   ",
  "      wggwww    ",
  "      wggw      ",
  "      wggw ww   ",
  "      wggwww    ",
  "      wwww      ",
  "                "
};

#endif
