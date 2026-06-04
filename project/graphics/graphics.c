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

static char           *video_mem;
static char           *pages[2];
static int             front_page;
static vbe_mode_info_t vmi;
static unsigned        bytes_per_pixel;
static unsigned        vram_size;

/* --- Back-page pixel access, shared by every draw primitive below --- */

/* Address of pixel (x,y) on the hidden page. */
static inline char *back_at(unsigned x, unsigned y) {
    return pages[1 - front_page] + (y * vmi.XResolution + x) * bytes_per_pixel;
}

/* Write one pixel (bytes_per_pixel bytes) at dst. */
static inline void put_px(char *dst, uint32_t color) {
    for (unsigned k = 0; k < bytes_per_pixel; k++)
        dst[k] = (color >> (8 * k)) & 0xFF;
}

void *(vg_init)(uint16_t mode) {
    if (vbe_get_mode_info(mode, &vmi) != 0)
        return NULL;

    bytes_per_pixel = (vmi.BitsPerPixel + 7) / 8;
    vram_size = vmi.XResolution * vmi.YResolution * bytes_per_pixel;

    struct minix_mem_range mr;
    mr.mr_base  = vmi.PhysBasePtr;
    mr.mr_limit = mr.mr_base + 2 * vram_size;

    int r;
    if (OK != (r = sys_privctl(SELF, SYS_PRIV_ADD_MEM, &mr)))
        panic("sys_privctl (ADD_MEM) failed: %d\n", r);

    video_mem = vm_map_phys(SELF, (void *)mr.mr_base, 2 * vram_size);
    if (video_mem == MAP_FAILED)
        panic("couldn't map video memory");

    pages[0]   = video_mem;
    pages[1]   = video_mem + vram_size;
    front_page = 0;

    memset(video_mem, 0, 2 * vram_size);

    if (new_mode(mode) != 0)
        return NULL;
    return video_mem;
}

void (vg_clear)(void) {
    memset(pages[1 - front_page], 0, vram_size);
}

void (vg_flip)(void) {
    front_page = 1 - front_page;

    reg86_t r86;
    memset(&r86, 0, sizeof(r86));
    r86.intno = 0x10;
    r86.ah    = 0x4F;
    r86.al    = 0x07;
    r86.bh    = 0x00;
    r86.cx    = 0;
    r86.dx    = (uint16_t)(front_page * vmi.YResolution);
    sys_int86(&r86);
}

int (vg_draw_pixel)(uint16_t x, uint16_t y, uint32_t color) {
    if (x >= vmi.XResolution || y >= vmi.YResolution)
        return 1;
    put_px(back_at(x, y), color);
    return 0;
}

int (vg_draw_hline)(uint16_t x, uint16_t y, uint16_t len, uint32_t color) {
    /* Clip once, then write the run sequentially from a single base address
     * (back_at) instead of one vg_draw_pixel per pixel.  This is the hot path
     * behind every vg_draw_rectangle: panels, HUD bars, full-screen fills. */
    if (x >= vmi.XResolution || y >= vmi.YResolution) return 0;
    unsigned w = len;
    if (x + w > vmi.XResolution) w = vmi.XResolution - x;

    char *dst = back_at(x, y);
    for (unsigned i = 0; i < w; i++) {
        put_px(dst, color);
        dst += bytes_per_pixel;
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
    const uint32_t *pixels = (const uint32_t *) img.bytes;
    unsigned screen_w = vmi.XResolution;
    unsigned screen_h = vmi.YResolution;
    unsigned bpp      = bytes_per_pixel;

    /* Clip the sprite rectangle to the screen once, up front, so the inner
     * loops carry no per-pixel bounds check, multiply, or call overhead.
     * x/y are unsigned, so an off-screen origin yields an empty range. */
    if (x >= screen_w || y >= screen_h) return 0;
    unsigned w = img.width, h = img.height;
    if (x + w > screen_w) w = screen_w - x;
    if (y + h > screen_h) h = screen_h - y;

    for (unsigned i = 0; i < h; i++) {
        const uint32_t *src = pixels + i * img.width;
        char           *dst = back_at(x, y + i);
        for (unsigned j = 0; j < w; j++) {
            uint32_t color = src[j];
            if (color != 0xFF000000)                 /* skip transparent pixels */
                put_px(dst, color);
            dst += bpp;
        }
    }
    return 0;
}

int (draw_xpm_scaled)(xpm_image_t img, uint16_t x, uint16_t y, int scale) {
    if (scale <= 0) return 0;
    const uint32_t *pixels = (const uint32_t *) img.bytes;
    unsigned screen_w = vmi.XResolution;
    unsigned screen_h = vmi.YResolution;
    unsigned bpp      = bytes_per_pixel;

    /* Same approach as draw_xpm: clip once, hoist the row pointer, write direct.
     * Each source pixel covers a scale x scale block, so we walk the scaled
     * destination rectangle and map each dest pixel back to its source via /scale. */
    if (x >= screen_w || y >= screen_h) return 0;
    unsigned w = (unsigned) img.width  * scale;
    unsigned h = (unsigned) img.height * scale;
    if (x + w > screen_w) w = screen_w - x;
    if (y + h > screen_h) h = screen_h - y;

    for (unsigned dy = 0; dy < h; dy++) {
        const uint32_t *src = pixels + (dy / scale) * img.width;
        char           *dst = back_at(x, y + dy);
        for (unsigned dx = 0; dx < w; dx++) {
            uint32_t color = src[dx / scale];
            if (color != 0xFF000000)                 /* skip transparent pixels */
                put_px(dst, color);
            dst += bpp;
        }
    }
    return 0;
}
