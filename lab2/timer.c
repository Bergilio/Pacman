#include <lcom/lcf.h>
#include <lcom/timer.h>

#include <stdint.h>

#include "i8254.h"

int (timer_set_frequency)(uint8_t timer, uint32_t freq) {
  if(timer > 2){
    return 1;
  }
  uint8_t st;
  if(timer_get_conf(timer,&st)!=0){
    return 1;
  }
  uint16_t div= TIMER_FREQ/freq;
  uint8_t lsb,msb;
  util_get_LSB(div,&lsb);
  util_get_MSB(div,&msb);
  uint8_t control = (timer<<6)|TIMER_LSB_MSB|(st & 0x0F);
  if(sys_outb(TIMER_CTRL, control) != OK){
      return 1;
  }
  if(sys_outb(TIMER_0 + timer, lsb) != OK){
      return 1;
  }
  if(sys_outb(TIMER_0 + timer, msb) != OK){
      return 1;
  }
  return 0;
}

int (timer_subscribe_int)(uint8_t *bit_no) {
    /* To be implemented by the students */
  printf("%s is not yet implemented!\n", __func__);

  return 1;
}

int (timer_unsubscribe_int)() {
  /* To be implemented by the students */
  printf("%s is not yet implemented!\n", __func__);

  return 1;
}

void (timer_int_handler)() {
  /* To be implemented by the students */
  printf("%s is not yet implemented!\n", __func__);
}

int (timer_get_conf)(uint8_t timer, uint8_t *st) {
  if(timer>2){return 1;}
  uint8_t readBack = TIMER_RB_CMD | TIMER_RB_COUNT_ | TIMER_RB_SEL(timer);
  if(sys_outb(TIMER_CTRL,readBack)!=OK){
    return 1;
  }
  if(util_sys_inb(TIMER_0 + timer, st) != 0){
    return 1;
  }
  return 0;
}

int (timer_display_conf)(uint8_t timer, uint8_t conf, enum timer_status_field field) {
    union timer_status_field_val val;
    switch(field) {
        case tsf_all:
          val.byte=conf;
          break;
        case tsf_initial:
          switch(conf & TIMER_LSB_MSB){
            case TIMER_LSB:
              val.in_mode=LSB_only;
              break;
            case TIMER_MSB:
              val.in_mode=MSB_only;
              break;
            case TIMER_LSB_MSB:
              val.in_mode=MSB_after_LSB;
              break;
            default:
              val.in_mode=INVAL_val;
              break;
          }
          break;
        case tsf_mode:
          val.count_mode= (conf >> 1) & 0x07;
          if(val.count_mode > 5){
            val.count_mode &= 0x03;
          }
          break;
        case tsf_base:
          val.bcd= conf & TIMER_BCD;
          break;
        default:
            return 1;
    }
    return timer_print_config(timer, field, val);
}
