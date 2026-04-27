// IMPORTANT: you must include the following line in all your C files
#include <lcom/lcf.h>

#include <lcom/lab5.h>

#include <stdint.h>
#include <stdio.h>

// Any header files included below this line should have been created by you

#include "graphics.h"

int (kbd_subscribe_int)(uint8_t *bit_no);
int (kbd_unsubscribe_int)();
void (kbc_ih)();

extern uint8_t scancode;

int main(int argc, char *argv[]) {
    // sets the language of LCF messages (can be either EN-US or PT-PT)
    lcf_set_language("EN-US");

    // enables to log function invocations that are being "wrapped" by LCF
    // [comment this out if you don't want/need it]
    lcf_trace_calls("/home/lcom/labs/lab5/trace.txt");

    // enables to save the output of printf function calls on a file
    // [comment this out if you don't want/need it]
    lcf_log_output("/home/lcom/labs/lab5/output.txt");

    // handles control over to LCF
    // [LCF handles command line arguments and invokes the right function]
    if (lcf_start(argc, argv))
        return 1;

    // LCF clean up tasks
    // [must be the last statement before return]
    lcf_cleanup();

    return 0;
}

int(video_test_init)(uint16_t mode, uint8_t delay) {
    if(new_mode(mode) != OK) {
        printf("\tnew_mode(): new_mode() failed \n");
        return 1;
    }
    sleep(delay);
    if(vg_exit() != OK) {
        printf("\tvg_exit(): vg_exit() failed \n");
        return 1;
    }
    return 0;
}

int(video_test_rectangle)(uint16_t mode, uint16_t x, uint16_t y, uint16_t width, uint16_t height, uint32_t color) {
    if (vg_init(mode) == NULL) return 1;

    vg_draw_rectangle(x, y, width, height, color);

    uint8_t bit_no;
    if (kbd_subscribe_int(&bit_no) != 0) {
        return 1;
    }

    int ipc_status;
    message msg;
    uint32_t irq_set = BIT(bit_no);

    while (scancode != 0x81) {
        if (driver_receive(ANY, &msg, &ipc_status) != 0)
            continue;
        if (is_ipc_notify(ipc_status)) {
            if (_ENDPOINT_P(msg.m_source) == HARDWARE) {
                if (msg.m_notify.interrupts & irq_set) {
                    kbc_ih();
                }
            }
        }
    }

    if(kbd_unsubscribe_int() != 0) {
        return 1;
    }

    if(vg_exit() != OK) {
        printf("\tvg_exit(): vg_exit() failed \n");
        return 1;
    }

    return 0;
}

int(video_test_xpm)(xpm_map_t xpm, uint16_t x, uint16_t y) {

    if (vg_init(0x105) == NULL)
        return 1;

    xpm_image_t img;
    uint8_t *map = xpm_load(xpm, XPM_INDEXED, &img);
    if (map == NULL)
        return 1;

    if (draw_xpm(img, x, y) != 0)
        return 1;

    uint8_t bit_no;
    if (kbd_subscribe_int(&bit_no) != 0)
        return 1;

    int ipc_status;
    message msg;
    uint32_t irq_set = BIT(bit_no);

    while (scancode != 0x81) {
        if (driver_receive(ANY, &msg, &ipc_status) != 0)
            continue;

        if (is_ipc_notify(ipc_status)) {
            if (_ENDPOINT_P(msg.m_source) == HARDWARE) {
                if (msg.m_notify.interrupts & irq_set) {
                    kbc_ih();
                }
            }
        }
    }

    kbd_unsubscribe_int();
    vg_exit();

    return 0;
}
