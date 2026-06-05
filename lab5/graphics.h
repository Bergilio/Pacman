#ifndef GRAPHICS_H
#define GRAPHICS_H
#include <lcom/lcf.h>

int (new_mode)(uint16_t mode);
void (vg_clear)(void);
void (vg_flip)(void);
int (vg_draw_pixel)(uint16_t x, uint16_t y, uint32_t color);
int (vg_draw_hline)(uint16_t x, uint16_t y, uint16_t len, uint32_t color);
int (vg_draw_rectangle)(uint16_t x, uint16_t y, uint16_t width, uint16_t height, uint32_t color);
int (draw_xpm)(xpm_image_t img, uint16_t x, uint16_t y);
int (draw_xpm_scaled)(xpm_image_t img, uint16_t x, uint16_t y, int scale);

#endif
