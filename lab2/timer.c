#include <lcom/lcf.h>
#include <lcom/timer.h>

#include <stdint.h>

#include "i8254.h"

static int hook_id = 0;
uint32_t counter = 0;

int (timer_set_frequency)(uint8_t timer, uint32_t freq) {
  uint8_t st;
  if (timer_get_conf(timer, &st) != 0) return 1;

  uint8_t control_word = (st & 0x0F) | TIMER_LSB_MSB;
  switch (timer)
  {
  case 0:
    control_word |= TIMER_SEL0;
    break;
  case 1:
    control_word |= TIMER_SEL1;
    break;
  case 2:
    control_word |= TIMER_SEL2;
    break;
  default:
    break;
  }

  if (sys_outb(TIMER_CTRL, control_word) != 0) return 1;

  uint16_t divisor = (uint16_t)(TIMER_FREQ / freq);
  uint8_t lsb, msb;

  util_get_LSB(divisor, &lsb);
  util_get_MSB(divisor, &msb);

  int port = TIMER_0 + timer;
  if (sys_outb(port, lsb) != 0) return 1;
  if (sys_outb(port, msb) != 0) return 1;

  return 0;
}

int (timer_subscribe_int)(uint8_t *bit_no) {
  if (bit_no == NULL) return 1;
  *bit_no = (uint8_t)hook_id;
  if (sys_irqsetpolicy(TIMER0_IRQ, IRQ_REENABLE, &hook_id) != 0) return 1;
  return 0;
}

int (timer_unsubscribe_int)() {
  if (sys_irqrmpolicy(&hook_id) != 0) return 1;
  return 0;
}

void (timer_int_handler)() {
  counter++;
}

int (timer_get_conf)(uint8_t timer, uint8_t *st) {
  if (timer > 2 || st == NULL) return 1;

  uint8_t rb_command = TIMER_RB_CMD | TIMER_RB_COUNT_ | TIMER_RB_SEL(timer);
  if (sys_outb(TIMER_CTRL, rb_command) != 0) return 1;
  if (util_sys_inb(TIMER_0 + timer, st) != 0) return 1;

  return 0;
}

int (timer_display_conf)(uint8_t timer, uint8_t st, enum timer_status_field field) {
  union timer_status_field_val val;
  uint8_t mode;

  switch(field) 
  {
    case tsf_all:
      val.byte = st;
      break;
    
    case tsf_initial:
      switch ((st >> 4) & 0x03)
      {
        case 1:
          val.in_mode = LSB_only;
          break;
        case 2:
          val.in_mode = MSB_only;
          break;
        case 3:
          val.in_mode = MSB_after_LSB;
          break;
        default:
          val.in_mode = INVAL_val;
          break;
      }
      break;
    
    case tsf_mode:
      mode = (st >> 1) & 0x07;
      switch (mode)
      {
        case 6:
          val.count_mode = 2;
          break;
        case 7:
          val.count_mode = 3;
          break;  
        default:
          val.count_mode = mode;
          break;
      }
      break;

    case tsf_base:
      val.bcd = st & TIMER_BCD;
      break;
    
    default:
      return 1;
  }

  return timer_print_config(timer, field, val);
}
