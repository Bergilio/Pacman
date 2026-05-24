const fs = require('fs');
const path = require('path');

// 1. Shaded Ghost shape template (16x16)
// 'f' = main body color, 'h' = highlight, 's' = shadow, '.' = background (None)
const GHOST_SHAPE = [
  ".....hhhhhh.....",
  "...hhffffffss...",
  "..hffffffffffs..",
  ".hffffffffffffs.",
  ".hffffffffffffs.",
  "hffffffffffffffs",
  "hffffffffffffffs",
  "hffffffffffffffs",
  "hffffffffffffffs",
  "hffffffffffffffs",
  "hffffffffffffffs",
  "hffffffffffffffs",
  "hffffffffffffffs",
  "hffffffffffffffs",
  "hffs.hffss.hffss",
  "h..s..h.s...h.s."
];

// Eye configurations for each direction:
// W = White of eye, B = Blue of pupil, f = ghost body color (kept as body)
const EYES = {
  right: [
    { r: 3, c: 4, v: 'W' }, { r: 3, c: 5, v: 'W' },
    { r: 4, c: 4, v: 'W' }, { r: 4, c: 5, v: 'W' }, { r: 4, c: 6, v: 'B' },
    { r: 5, c: 4, v: 'W' }, { r: 5, c: 5, v: 'W' }, { r: 5, c: 6, v: 'B' },
    { r: 6, c: 4, v: 'W' }, { r: 6, c: 5, v: 'W' },

    { r: 3, c: 10, v: 'W' }, { r: 3, c: 11, v: 'W' },
    { r: 4, c: 10, v: 'W' }, { r: 4, c: 11, v: 'W' }, { r: 4, c: 12, v: 'B' },
    { r: 5, c: 10, v: 'W' }, { r: 5, c: 11, v: 'W' }, { r: 5, c: 12, v: 'B' },
    { r: 6, c: 10, v: 'W' }, { r: 6, c: 11, v: 'W' },
  ],
  left: [
    { r: 3, c: 2, v: 'W' }, { r: 3, c: 3, v: 'W' },
    { r: 4, c: 1, v: 'B' }, { r: 4, c: 2, v: 'W' }, { r: 4, c: 3, v: 'W' },
    { r: 5, c: 1, v: 'B' }, { r: 5, c: 2, v: 'W' }, { r: 5, c: 3, v: 'W' },
    { r: 6, c: 2, v: 'W' }, { r: 6, c: 3, v: 'W' },

    { r: 3, c: 8, v: 'W' }, { r: 3, c: 9, v: 'W' },
    { r: 4, c: 7, v: 'B' }, { r: 4, c: 8, v: 'W' }, { r: 4, c: 9, v: 'W' },
    { r: 5, c: 7, v: 'B' }, { r: 5, c: 8, v: 'W' }, { r: 5, c: 9, v: 'W' },
    { r: 6, c: 8, v: 'W' }, { r: 6, c: 9, v: 'W' },
  ],
  up: [
    { r: 2, c: 3, v: 'B' }, { r: 2, c: 4, v: 'B' },
    { r: 3, c: 3, v: 'W' }, { r: 3, c: 4, v: 'W' }, { r: 3, c: 5, v: 'W' },
    { r: 4, c: 3, v: 'W' }, { r: 4, c: 4, v: 'W' }, { r: 4, c: 5, v: 'W' },
    { r: 5, c: 3, v: 'W' }, { r: 5, c: 4, v: 'W' },

    { r: 2, c: 9, v: 'B' }, { r: 2, c: 10, v: 'B' },
    { r: 3, c: 9, v: 'W' }, { r: 3, c: 10, v: 'W' }, { r: 3, c: 11, v: 'W' },
    { r: 4, c: 9, v: 'W' }, { r: 4, c: 10, v: 'W' }, { r: 4, c: 11, v: 'W' },
    { r: 5, c: 9, v: 'W' }, { r: 5, c: 10, v: 'W' },
  ],
  down: [
    { r: 3, c: 3, v: 'W' }, { r: 3, c: 4, v: 'W' },
    { r: 4, c: 3, v: 'W' }, { r: 4, c: 4, v: 'W' },
    { r: 5, c: 3, v: 'B' }, { r: 5, c: 4, v: 'B' }, { r: 5, c: 5, v: 'W' },
    { r: 6, c: 3, v: 'W' }, { r: 6, c: 4, v: 'W' },

    { r: 3, c: 9, v: 'W' }, { r: 3, c: 10, v: 'W' },
    { r: 4, c: 9, v: 'W' }, { r: 4, c: 10, v: 'W' },
    { r: 5, c: 9, v: 'B' }, { r: 5, c: 10, v: 'B' }, { r: 5, c: 11, v: 'W' },
    { r: 6, c: 9, v: 'W' }, { r: 6, c: 10, v: 'W' },
  ]
};

// Scared ghost face template
const SCARED_FACE = [
  { r: 4, c: 4, v: 'O' }, { r: 4, c: 11, v: 'O' }, // Eyes (Orange/Red)
  // Wavy mouth
  { r: 9, c: 3, v: 'O' }, { r: 9, c: 5, v: 'O' }, { r: 9, c: 7, v: 'O' }, { r: 9, c: 9, v: 'O' }, { r: 9, c: 11, v: 'O' }, { r: 9, c: 13, v: 'O' },
  { r: 10, c: 4, v: 'O' }, { r: 10, c: 6, v: 'O' }, { r: 10, c: 8, v: 'O' }, { r: 10, c: 10, v: 'O' }, { r: 10, c: 12, v: 'O' }
];

// Helper to compile a ghost XPM string array with detailed shading
function buildGhostXPM(colorHex, highlightHex, shadowHex, name, eyeDirection, isScared = false, isWhiteFlashing = false) {
  let pixels = GHOST_SHAPE.map(row => row.split(''));
  
  if (isScared) {
    // Apply scared face (Yellow/Orange details)
    const detailChar = isWhiteFlashing ? 'B' : 'O'; // Blue on white body, Orange on blue body
    SCARED_FACE.forEach(cell => {
      pixels[cell.r][cell.c] = detailChar;
    });
  } else if (eyeDirection) {
    // Apply looking eyes
    EYES[eyeDirection].forEach(cell => {
      pixels[cell.r][cell.c] = cell.v;
    });
  }

  // Header dimensions
  const xpm = [];
  xpm.push(`"16 16 6 1"`);
  xpm.push(`"  c None"`); // Transparency
  
  if (isScared) {
    if (isWhiteFlashing) {
      xpm.push(`"f c #FFFFFF"`); // White body
      xpm.push(`"h c #FFFFFF"`); // Highlight (white)
      xpm.push(`"s c #A0A0A0"`); // Shadow (gray)
      xpm.push(`"B c #0000FF"`); // Blue face
      xpm.push(`"O c #FF0000"`); // Red face (dummy)
    } else {
      xpm.push(`"f c #2121FF"`); // Blue body
      xpm.push(`"h c #8080FF"`); // Highlight
      xpm.push(`"s c #000088"`); // Shadow
      xpm.push(`"O c #FFB852"`); // Orange face
      xpm.push(`"B c #0000FF"`); // Dummy
    }
  } else {
    xpm.push(`"f c ${colorHex}"`);      // Body color
    xpm.push(`"h c ${highlightHex}"`);  // Highlight
    xpm.push(`"s c ${shadowHex}"`);    // Shadow
    xpm.push(`"W c #FFFFFF"`);          // Eyes white
    xpm.push(`"B c #0000FF"`);          // Pupils blue
  }

  // Convert pixels to rows
  pixels.forEach(row => {
    const xpmRow = row.map(char => {
      if (char === '.') return ' ';
      return char;
    }).join('');
    xpm.push(`"${xpmRow}"`);
  });

  return `static const char *${name}[] = {\n  ` + xpm.map(line => line).join(',\n  ') + `\n};`;
}

// Eyes only XPM (when eaten)
function buildEyesOnlyXPM(name, eyeDirection) {
  let pixels = Array(16).fill(null).map(() => Array(16).fill(' '));
  
  EYES[eyeDirection].forEach(cell => {
    pixels[cell.r][cell.c] = cell.v;
  });

  const xpm = [];
  xpm.push(`"16 16 3 1"`);
  xpm.push(`"  c None"`);
  xpm.push(`"W c #FFFFFF"`);
  xpm.push(`"B c #0000FF"`);

  pixels.forEach(row => {
    xpm.push(`"${row.join('')}"`);
  });

  return `static const char *${name}[] = {\n  ` + xpm.map(line => line).join(',\n  ') + `\n};`;
}

// Generate all ghosts
const ghostsHeaderContent = [];
ghostsHeaderContent.push(`#ifndef GHOSTS_H`);
ghostsHeaderContent.push(`#define GHOSTS_H`);
ghostsHeaderContent.push(``);

const GHOST_COLORS = {
  red: { body: '#FF0000', highlight: '#FF5555', shadow: '#880000' },
  pink: { body: '#FFB8FF', highlight: '#FFFFFF', shadow: '#CC88CC' },
  cyan: { body: '#00FFFF', highlight: '#80FFFF', shadow: '#008888' },
  orange: { body: '#FFB852', highlight: '#FFE0A0', shadow: '#B87820' }
};

for (const [colorName, colors] of Object.entries(GHOST_COLORS)) {
  for (const dir of ['right', 'left', 'up', 'down']) {
    const varName = `ghost_${colorName}_${dir}_xpm`;
    ghostsHeaderContent.push(buildGhostXPM(colors.body, colors.highlight, colors.shadow, varName, dir));
    ghostsHeaderContent.push(``);
  }
}

// Scared / Vulnerable
ghostsHeaderContent.push(buildGhostXPM('#2121FF', '#8080FF', '#000088', 'ghost_scared_blue_xpm', null, true, false));
ghostsHeaderContent.push(``);
ghostsHeaderContent.push(buildGhostXPM('#FFFFFF', '#FFFFFF', '#A0A0A0', 'ghost_scared_white_xpm', null, true, true));
ghostsHeaderContent.push(``);

// Eyes only
for (const dir of ['right', 'left', 'up', 'down']) {
  const varName = `ghost_eyes_${dir}_xpm`;
  ghostsHeaderContent.push(buildEyesOnlyXPM(varName, dir));
  ghostsHeaderContent.push(``);
}

ghostsHeaderContent.push(`#endif`);

fs.writeFileSync(path.join(__dirname, 'ghosts.h'), ghostsHeaderContent.join('\n'));
console.log('Generated ghosts.h successfully.');


// 2. Generate Map
const grid = [
  "                            ", // Row 0 (empty)
  "                            ", // Row 1 (empty)
  "                            ", // Row 2 (empty)
  "############################", // Row 3
  "#............##............#", // Row 4
  "#.####.#####.##.#####.####.#", // Row 5
  "#o####.#####.##.#####.####o#", // Row 6
  "#.####.#####.##.#####.####.#", // Row 7
  "#..........................#", // Row 8
  "#.####.##.########.##.####.#", // Row 9
  "#.####.##.########.##.####.#", // Row 10
  "#......##....##....##......#", // Row 11
  "######.##### ## #####.######", // Row 12
  "     #.#            #.#     ", // Row 13
  "     #.# ###====### #.#     ", // Row 14 (Ghost house top wall & gate)
  "     #.# #        # #.#     ", // Row 15 (Ghost house side/interior)
  "######.# #        # #.######", // Row 16 (Warp tunnel left/right)
  "      .  #        #  .      ", // Row 17 (Warp tunnel)
  "######.# #        # #.######", // Row 18 (Warp tunnel left/right)
  "     #.# ########## #.#     ", // Row 19 (Ghost house bottom wall - CORRECTED to 28 chars)
  "     #.#            #.#     ", // Row 20 (Ghost house interior - CORRECTED to 28 chars)
  "     #.# ########## #.#     ", // Row 21 (Ghost house bottom ledge - CORRECTED to 28 chars)
  "######.# ########## #.######", // Row 22 (Warp tunnel lower wall - CORRECTED to 28 chars)
  "#............##............#", // Row 23
  "#.####.#####.##.#####.####.#", // Row 24
  "#o..##.......  .......##..o#", // Row 25
  "###.##.##.########.##.##.###", // Row 26
  "###.##.##.########.##.##.###", // Row 27
  "#......##....##....##......#", // Row 28
  "#.##########.##.##########.#", // Row 29
  "#.##########.##.##########.#", // Row 30
  "#..........................#", // Row 31
  "############################", // Row 32
  "                            ", // Row 33 (empty)
  "                            ", // Row 34 (empty)
  "                            "  // Row 35 (empty)
];

const COLS = 28;
const ROWS = 36;
const TILE_SIZE = 16;
const MAP_W = COLS * TILE_SIZE; // 448
const MAP_H = ROWS * TILE_SIZE; // 576

// Autotiling function to render the map
const mapPixels = Array(MAP_H).fill(null).map(() => Array(MAP_W).fill(' '));

function getGridCell(c, r) {
  if (c < 0 || c >= COLS || r < 0 || r >= ROWS) return ' ';
  return grid[r][c];
}

for (let r = 0; r < ROWS; r++) {
  for (let c = 0; c < COLS; c++) {
    const cell = grid[r][c];
    const xBase = c * TILE_SIZE;
    const yBase = r * TILE_SIZE;

    if (cell === '#') {
      // Wall: Draw double blue outline borders based on neighbors
      const left = getGridCell(c - 1, r);
      const right = getGridCell(c + 1, r);
      const top = getGridCell(c, r - 1);
      const bottom = getGridCell(c, r + 1);

      const tl = getGridCell(c - 1, r - 1);
      const tr = getGridCell(c + 1, r - 1);
      const bl = getGridCell(c - 1, r + 1);
      const br = getGridCell(c + 1, r + 1);

      for (let py = 0; py < TILE_SIZE; py++) {
        for (let px = 0; px < TILE_SIZE; px++) {
          let color = '.'; // Wall interior is black

          // Check edges facing corridors
          const borderThickness = 2;
          
          const isLeftBorder = (left !== '#') && (px < borderThickness);
          const isRightBorder = (right !== '#') && (px >= TILE_SIZE - borderThickness);
          const isTopBorder = (top !== '#') && (py < borderThickness);
          const isBottomBorder = (bottom !== '#') && (py >= TILE_SIZE - borderThickness);

          // Check diagonal inner corner outlines
          const isTLCorner = (tl !== '#') && (left === '#') && (top === '#') && (px < borderThickness) && (py < borderThickness);
          const isTRCorner = (tr !== '#') && (right === '#') && (top === '#') && (px >= TILE_SIZE - borderThickness) && (py < borderThickness);
          const isBLCorner = (bl !== '#') && (left === '#') && (bottom === '#') && (px < borderThickness) && (py >= TILE_SIZE - borderThickness);
          const isBRCorner = (br !== '#') && (right === '#') && (bottom === '#') && (px >= TILE_SIZE - borderThickness) && (py >= TILE_SIZE - borderThickness);

          if (isLeftBorder || isRightBorder || isTopBorder || isBottomBorder || isTLCorner || isTRCorner || isBLCorner || isBRCorner) {
            color = 'W'; // Blue wall outline
          }

          mapPixels[yBase + py][xBase + px] = color;
        }
      }
    } else if (cell === '=') {
      // Ghost Box gate (horizontal pink bar)
      for (let py = 0; py < TILE_SIZE; py++) {
        for (let px = 0; px < TILE_SIZE; px++) {
          let color = '.';
          // Horizontal pink bar in the middle of the tile
          if (py >= 6 && py <= 9) {
            color = 'P'; // Pink
          }
          mapPixels[yBase + py][xBase + px] = color;
        }
      }
    } else {
      // Empty/corridor/dot path is filled with black
      for (let py = 0; py < TILE_SIZE; py++) {
        for (let px = 0; px < TILE_SIZE; px++) {
          mapPixels[yBase + py][xBase + px] = '.';
        }
      }
    }
  }
}

// Compile XPM format
const mapXpm = [];
mapXpm.push(`"${MAP_W} ${MAP_H} 4 1"`);
mapXpm.push(`"  c None"`);
mapXpm.push(`". c #000000"`); // Black background
mapXpm.push(`"W c #2121FF"`); // Arcade Blue borders
mapXpm.push(`"P c #FFB8FF"`); // Pink gate

mapPixels.forEach(row => {
  mapXpm.push(`"${row.join('')}"`);
});

const mapHeaderContent = [];
mapHeaderContent.push(`#ifndef MAP_H`);
mapHeaderContent.push(`#define MAP_H`);
mapHeaderContent.push(``);
mapHeaderContent.push(`// Initial grid layout for collision and game logic`);
mapHeaderContent.push(`// '#': Wall, '.': Pellet/Dot, 'o': Energizer, '=': Gate, ' ': Corridor`);
mapHeaderContent.push(`static const char initial_map[36][29] = {`);
grid.forEach(row => {
  mapHeaderContent.push(`  "${row}",`);
});
mapHeaderContent.push(`};`);
mapHeaderContent.push(``);
mapHeaderContent.push(`// Native 448x576 Empty Maze Sprite`);
mapHeaderContent.push(`static const char *map_xpm[] = {\n  ` + mapXpm.map(line => line).join(',\n  ') + `\n};`);
mapHeaderContent.push(``);
mapHeaderContent.push(`#endif`);

fs.writeFileSync(path.join(__dirname, 'map.h'), mapHeaderContent.join('\n'));
console.log('Generated map.h successfully.');

// 3. Font Sprites

const GLYPHS = {
  '0': ["01111110","11000011","11000011","11000011","11000011","11000011","11000011","01111110"],
  '1': ["00011000","00111000","01111000","00011000","00011000","00011000","00011000","01111110"],
  '2': ["01111110","11000011","00000011","00001110","00111000","11100000","11000000","11111111"],
  '3': ["01111110","11000011","00000011","00111110","00000011","00000011","11000011","01111110"],
  '4': ["00000110","00011110","01100110","11000110","11111111","00000110","00000110","00000110"],
  '5': ["11111111","11000000","11000000","11111110","00000011","00000011","11000011","01111110"],
  '6': ["01111110","11000011","11000000","11111110","11000011","11000011","11000011","01111110"],
  '7': ["11111111","00000011","00000110","00001100","00011000","00110000","00110000","00110000"],
  '8': ["01111110","11000011","11000011","01111110","11000011","11000011","11000011","01111110"],
  '9': ["01111110","11000011","11000011","01111111","00000011","00000011","11000011","01111110"],
  'S': ["01111110","11000011","11000000","01111110","00000011","00000011","11000011","01111110"],
  'C': ["01111110","11000011","11000000","11000000","11000000","11000000","11000011","01111110"],
  'O': ["01111110","11000011","11000011","11000011","11000011","11000011","11000011","01111110"],
  'R': ["11111110","11000011","11000011","11111110","11001100","11000110","11000011","11000011"],
  'E': ["11111111","11000000","11000000","11111100","11000000","11000000","11000000","11111111"],
  'L': ["11000000","11000000","11000000","11000000","11000000","11000000","11000000","11111111"],
  'I': ["01111110","00011000","00011000","00011000","00011000","00011000","00011000","01111110"],
  'V': ["11000011","11000011","11000011","11000011","11000011","01100110","00111100","00011000"],
  'W': ["11000011","11000011","11000011","11011011","11011011","11111111","11100111","11000011"],
  'N': ["11000011","11100011","11110011","11011011","11001111","11000111","11000011","11000011"],
  ':': ["00000000","00011000","00011000","00000000","00000000","00011000","00011000","00000000"],
  ' ': ["00000000","00000000","00000000","00000000","00000000","00000000","00000000","00000000"],
};

function buildGlyphXPM(char, varName, color = '#FFFF00') {
  const glyph = GLYPHS[char];
  const xpm = [];
  xpm.push(`"8 8 2 1"`);
  xpm.push(`"  c None"`);
  xpm.push(`"X c ${color}"`);
  glyph.forEach(row => {
    xpm.push(`"${row.split('').map(b => b === '1' ? 'X' : ' ').join('')}"`);
  });
  return `static const char *${varName}[] = {\n  ` + xpm.join(',\n  ') + `\n};`;
}

const fontLines = [];
fontLines.push(`#ifndef FONT_H`);
fontLines.push(`#define FONT_H`);
fontLines.push(``);
fontLines.push(`/* 8x8 pixel font - yellow on transparent background */`);
fontLines.push(``);

for (const d of '0123456789') {
  fontLines.push(buildGlyphXPM(d, `digit_${d}_xpm`));
  fontLines.push(``);
}

const letters = ['S','C','O','R','E','L','I','V','W','N',':',' '];
for (const l of letters) {
  const name = l === ':' ? 'colon' : l === ' ' ? 'space' : `letter_${l}`;
  fontLines.push(buildGlyphXPM(l, `${name}_xpm`));
  fontLines.push(``);
}

fontLines.push(`#endif /* FONT_H */`);
fs.writeFileSync(path.join(__dirname, 'font.h'), fontLines.join('\n'));
console.log('Generated font.h successfully.');