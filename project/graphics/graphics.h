#ifndef GRAPHICS_H
#define GRAPHICS_H
#include <lcom/lcf.h>

int (new_mode)(uint16_t mode);
void (vg_clear)(void);
void (vg_flip)(void);
int (draw_xpm)(xpm_image_t img, uint16_t x, uint16_t y);

#endif
