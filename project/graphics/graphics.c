#include <lcom/lcf.h>
int new_mode(uint16_t mode) {
    reg86_t r86;
    memset(&r86, 0, sizeof(r86));
    r86.intno = 0x10;        
    r86.ah = 0x4F;               
    r86.al = 0x02;
    r86.bx = mode | BIT(14);
    if(sys_int86(&r86) != OK) {
        printf("\tnew_mode(): sys_int86() failed \n");
        return 1;
    }
    return 0;
}

static char *video_mem;
static char *back_buffer;
static vbe_mode_info_t vmi;
static unsigned bytes_per_pixel;
static unsigned vram_size;

void *(vg_init)(uint16_t mode) {
    if (vbe_get_mode_info(mode, &vmi) != 0)
        return NULL;

    bytes_per_pixel = (vmi.BitsPerPixel + 7) / 8;

    unsigned int vram_base = vmi.PhysBasePtr;
    vram_size = vmi.XResolution * vmi.YResolution * bytes_per_pixel;

    struct minix_mem_range mr;
    mr.mr_base = vram_base;
    mr.mr_limit = mr.mr_base + vram_size;

    int r;
    if (OK != (r = sys_privctl(SELF, SYS_PRIV_ADD_MEM, &mr)))
        panic("sys_privctl (ADD_MEM) failed: %d\n", r);

    video_mem = vm_map_phys(SELF, (void *)mr.mr_base, vram_size);
    if (video_mem == MAP_FAILED)
        panic("couldn't map video memory");

    back_buffer = malloc(vram_size);
    if (back_buffer == NULL)
        panic("couldn't allocate back buffer");
    memset(back_buffer, 0, vram_size);

    if (new_mode(mode) != 0)
        return NULL;
    return video_mem;
}

void (vg_clear)(void) {
    memset(back_buffer, 0, vram_size);
}

void (vg_flip)(void) {
    memcpy(video_mem, back_buffer, vram_size);
}

int (vg_draw_pixel)(uint16_t x, uint16_t y, uint32_t color) {
    if (x >= vmi.XResolution || y >= vmi.YResolution)
        return 1;
    uint32_t index = (y * vmi.XResolution + x) * bytes_per_pixel;
    for (unsigned i = 0; i < bytes_per_pixel; i++) {
        back_buffer[index + i] = (color >> (8 * i)) & 0xFF;
    }
    return 0;
}

int (vg_draw_hline)(uint16_t x, uint16_t y, uint16_t len, uint32_t color) {
    for (int i = 0; i < len; i++) {
        if (vg_draw_pixel(x + i, y, color) != 0) {
            return 1;
        }
    }
    return 0;
}

int (vg_draw_rectangle)(uint16_t x, uint16_t y, uint16_t width, uint16_t height, uint32_t color) {
    for (int i = 0; i < height; i++) {
        if (vg_draw_hline(x, y + i, width, color) != 0) {
            return 1;
        }
    }

    return 0;
}

int (draw_xpm)(xpm_image_t img, uint16_t x, uint16_t y) {
    uint32_t *pixels = (uint32_t *) img.bytes;
    for (int i = 0; i < img.height; i++) {
        for (int j = 0; j < img.width; j++) {
            uint32_t color = pixels[i * img.width + j];
            if (color == 0xFF000000) continue;
            if (vg_draw_pixel(x + j, y + i, color) != 0)
                return 1;
        }
    }
    return 0;
}

int (draw_xpm_scaled)(xpm_image_t img, uint16_t x, uint16_t y, int scale) {
    uint32_t *pixels = (uint32_t *) img.bytes;
    for (int i = 0; i < img.height; i++) {
        for (int j = 0; j < img.width; j++) {
            uint32_t color = pixels[i * img.width + j];
            if (color == 0xFF000000) continue;
            if (vg_draw_rectangle(x + j * scale, y + i * scale, scale, scale, color) != 0)
                return 1;
        }
    }
    return 0;
}
