#include <lcom/lcf.h>
#include "i8042.h"
#include <lcom/lab3.h>


uint8_t scancode;
bool scancode_ready;
int hook_id=1;

void (kbc_ih)() {
    uint8_t status;
    if (util_sys_inb(KBC_STATUS_REG, &status) != OK)
        return;
    if ((status & KBC_OBF) && !(status & KBC_AUX)) {
        if ( (status & (KBC_PAR_ERR | KBC_TO_ERR)) == 0 ) {
            util_sys_inb(KBC_OUT_BUF, &scancode);
            scancode_ready = true;
        }
    }
}

int (kbd_subscribe_int)(uint8_t *bit_no) {
    *bit_no = hook_id;
    if (sys_irqsetpolicy(KBD_IRQ, IRQ_REENABLE | IRQ_EXCLUSIVE, &hook_id) != OK)
        return 1;
    return 0;
}

int (kbd_unsubscribe_int)() {
    if (sys_irqrmpolicy(&hook_id) != OK)
        return 1;
    return 0;
}

int (kbd_enable_interrupts)() {
    uint8_t cmd;
    if (sys_outb(KBC_STATUS_REG, 0x20) != OK)
        return 1;
    if (util_sys_inb(KBC_OUT_BUF, &cmd) != OK)
        return 1;
    cmd |= BIT(0);
    if (sys_outb(KBC_STATUS_REG, 0x60) != OK)
        return 1;
    if (sys_outb(KBC_OUT_BUF, cmd) != OK)
        return 1;
    return 0;
}
