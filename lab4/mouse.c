#include "i8042.h"
#include <lcom/lcf.h>

static int hook_id_mouse = MOUSE_IRQ;

static uint8_t packet_bytes[3];
static uint8_t byte_index = 0;
static bool packet_ready = false;

void parse_packet(uint8_t bytes[3], struct packet *pp);

int (mouse_subscribe_int)(uint8_t *bit_no) {
    *bit_no = hook_id_mouse;
    return sys_irqsetpolicy(MOUSE_IRQ, IRQ_REENABLE | IRQ_EXCLUSIVE, &hook_id_mouse);
}



int (mouse_unsubscribe_int)() {
    return sys_irqrmpolicy(&hook_id_mouse);
}

void (mouse_ih)() {
    uint8_t status;
    uint8_t data;

    if (util_sys_inb(KBC_STATUS_REG, &status) != 0)
        return;

    // verificar se há byte disponível E se é do rato
    if ((status & KBC_OBF) && (status & KBC_AUX)) {

        // verificar erros de comunicação
        if (status & (KBC_PAR_ERR | KBC_TO_ERR))
            return;

        if (util_sys_inb(KBC_OUT_BUF, &data) != 0)
            return;

        // sincronização do primeiro byte do packet
        if (byte_index == 0 && !(data & BIT(3)))
            return;

        packet_bytes[byte_index] = data;
        byte_index++;

        if (byte_index == 3) {
            packet_ready = true;
            byte_index = 0;
        }
    }
}

bool mouse_packet_ready(){
    return packet_ready;
}

void mouse_get_packet(struct packet *pp){
    parse_packet(packet_bytes, pp);
    packet_ready = false;
}

int mouse_write_command(uint8_t cmd) {
    uint8_t status;
    uint8_t response;

    while (1) {

        // esperar IBF vazio
        do {
            if (util_sys_inb(KBC_STATUS_REG, &status) != 0)
                return 1;
        } while (status & KBC_IBF);

        if (sys_outb(KBC_CMD_REG, WRITE_BYTE_TO_MOUSE) != 0)
            return 1;

        do {
            if (util_sys_inb(KBC_STATUS_REG, &status) != 0)
                return 1;
        } while (status & KBC_IBF);

        if (sys_outb(KBC_OUT_BUF, cmd) != 0)
            return 1;

        // esperar resposta
        do {
            if (util_sys_inb(KBC_STATUS_REG, &status) != 0)
                return 1;
        } while (!(status & KBC_OBF));

        // garantir que é resposta do rato
        if (!(status & KBC_AUX))
            continue;

        if (status & (KBC_PAR_ERR | KBC_TO_ERR))
            continue;

        if (util_sys_inb(KBC_OUT_BUF, &response) != 0)
            return 1;

        if (response == MOUSE_ACK)
            return 0;

        tickdelay(micros_to_ticks(DELAY_US));
    }
}

int mouse_disable_data_report() {
    return mouse_write_command(DISABLE_DATA_REPORT);
}

int mouse_enable_data_report() {
    return mouse_write_command(ENABLE_DATA_REPORT);
}

void parse_packet(uint8_t bytes[3], struct packet *pp){
    for(int i = 0; i < 3; i++)
        pp->bytes[i] = bytes[i];

    pp->lb = bytes[0] & BIT(0);
    pp->rb = bytes[0] & BIT(1);
    pp->mb = bytes[0] & BIT(2);

    pp->x_ov = bytes[0] & BIT(6);
    pp->y_ov = bytes[0] & BIT(7);

    if(bytes[0] & BIT(4))
        pp->delta_x = 0xFF00 | bytes[1];
    else
        pp->delta_x = bytes[1];

    if(bytes[0] & BIT(5))
        pp->delta_y = 0xFF00 | bytes[2];
    else
        pp->delta_y = bytes[2];
}
