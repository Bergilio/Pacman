#ifndef I8042_H
#define I8042_H

#include <lcom/lcf.h>

#define MOUSE_IRQ 12
#define KBD_IRQ 1

#define KBC_STATUS_REG 0x64
#define KBC_CMD_REG    0x64
#define KBC_OUT_BUF    0x60

#define KBC_OBF     BIT(0)
#define KBC_IBF     BIT(1)
#define KBC_PAR_ERR BIT(7)
#define KBC_TO_ERR  BIT(6)
#define KBC_AUX     BIT(5)

#define WRITE_BYTE_TO_MOUSE 0xD4

#define ENABLE_DATA_REPORT  0xF4
#define DISABLE_DATA_REPORT 0xF5

#define ESC_BREAK 0x81

#define W_MAKE     0x11
#define A_MAKE     0x1E
#define S_MAKE     0x1F
#define D_MAKE     0x20
#define ESC_MAKE   0x01
#define UP_MAKE    0x48
#define DOWN_MAKE  0x50
#define LEFT_MAKE  0x4B
#define RIGHT_MAKE 0x4D
#define ENTER_MAKE 0x1C
#define SPACE_MAKE 0x39

#define MOUSE_ACK 0xFA

#define DELAY_US 20000

#endif
