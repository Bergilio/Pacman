#ifndef I8042_H
#define I8042_H

#include <lcom/lcf.h>

#define KBD_IRQ 1

#define KBC_STATUS_REG 0x64
#define KBC_OUT_BUF    0x60

#define KBC_OBF     BIT(0)   
#define KBC_IBF     BIT(1)   
#define KBC_PAR_ERR BIT(7)   
#define KBC_TO_ERR  BIT(6)   

#define KBC_AUX     BIT(5)

#define ESC_BREAK 0x81

#define DELAY_US 20000

#endif
