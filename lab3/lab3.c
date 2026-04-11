#include <lcom/lcf.h>

#include <lcom/lab3.h>
#include "i8042.h"
#include <stdbool.h>
#include <stdint.h>

int (kbd_subscribe_int)(uint8_t *bit_no);
int (kbd_unsubscribe_int)();
int (kbd_enable_interrupts)();

int main(int argc, char *argv[]) {
  // sets the language of LCF messages (can be either EN-US or PT-PT)
  lcf_set_language("EN-US");

  // enables to log function invocations that are being "wrapped" by LCF
  // [comment this out if you don't want/need it]
  lcf_trace_calls("/home/lcom/labs/lab3/trace.txt");

  // enables to save the output of printf function calls on a file
  // [comment this out if you don't want/need it]
  lcf_log_output("/home/lcom/labs/lab3/output.txt");

  // handles control over to LCF
  // [LCF handles command line arguments and invokes the right function]
  if (lcf_start(argc, argv))
    return 1;

  // LCF clean up tasks
  // [must be the last statement before return]
  lcf_cleanup();

  return 0;
}

extern uint8_t scancode;
extern bool scancode_ready;

extern uint8_t scancode;
extern bool scancode_ready;

int(kbd_test_scan)() {
  int ipc_status, r;
  message msg;
  uint8_t irq_set;
  if (kbd_subscribe_int(&irq_set) != 0)
    return 1;
  uint8_t bytes[2];
  uint8_t size = 1;
  bool make;
  scancode = 0;
  scancode_ready = false;
  while (scancode != ESC_BREAK) {
    if ((r = driver_receive(ANY, &msg, &ipc_status)) != 0) {
      printf("driver_receive failed with: %d", r);
      continue;
    }
    if (is_ipc_notify(ipc_status)) {
      switch (_ENDPOINT_P(msg.m_source)) {
        case HARDWARE:
          if (msg.m_notify.interrupts & BIT(irq_set)) {
            kbc_ih();
            if (scancode_ready) {
              if (scancode == 0xE0) {
                bytes[0] = scancode;
                size = 2;
              }
              else {
                if (size == 2)
                  bytes[1] = scancode;
                else
                  bytes[0] = scancode;
                make = !(scancode & BIT(7));
                kbd_print_scancode(make, size, bytes);
                size = 1;
              }
              scancode_ready = false;
            }
          }
          break;
        default:
          break;
      }
    }
  }
  if (kbd_unsubscribe_int() != 0)
    return 1;
  return 0;
}

int(kbd_test_poll)() {
  uint8_t status;
  uint8_t bytes[2];
  uint8_t size = 1;
  bool make;
  while (true) {
    if (util_sys_inb(KBC_STATUS_REG, &status) != OK)
      continue;
    if (status & KBC_OBF) {
      if ((status & (KBC_PAR_ERR | KBC_TO_ERR)) == 0) {
        util_sys_inb(KBC_OUT_BUF, &scancode);
        if (scancode == 0xE0) {
          bytes[0] = scancode;
          size = 2;
        }
        else {
          if (size == 2)
            bytes[1] = scancode;
          else
            bytes[0] = scancode;
          make = !(scancode & BIT(7));
          kbd_print_scancode(make, size, bytes);
          if (scancode == ESC_BREAK)
            break;
          size = 1;
        }
      }
    }
    tickdelay(micros_to_ticks(DELAY_US));
  }
  kbd_enable_interrupts();
  return 0;
}

extern int counter;

int(kbd_test_timed_scan)(uint8_t n) {
  int ipc_status, r;
  message msg;
  uint8_t kbd_irq, timer_irq;
  kbd_subscribe_int(&kbd_irq);
  timer_subscribe_int(&timer_irq);
  uint8_t bytes[2];
  uint8_t size = 1;
  bool make;
  bool done = false;
  scancode = 0;
  scancode_ready = false;
  counter = 0;
  while (!done) {
    if ((r = driver_receive(ANY, &msg, &ipc_status)) != 0) {
      printf("driver_receive failed with: %d", r);
      continue;
    }
    if (is_ipc_notify(ipc_status)) {
      switch (_ENDPOINT_P(msg.m_source)) {
        case HARDWARE:
          if (msg.m_notify.interrupts & BIT(kbd_irq)) {
            kbc_ih();
            if (scancode_ready) {
              counter = 0;
              if (scancode == 0xE0) {
                bytes[0] = scancode;
                size = 2;
              }
              else {
                if (size == 2)
                  bytes[1] = scancode;
                else
                  bytes[0] = scancode;
                make = !(scancode & BIT(7));
                kbd_print_scancode(make, size, bytes);
                if (scancode == ESC_BREAK)
                  done = true;
                size = 1;
              }
              scancode_ready = false;
            }
          }
          if (msg.m_notify.interrupts & BIT(timer_irq)) {
            timer_int_handler();
            if (counter >= n * 60)
              done = true;
          }
          break;
      }
    }
  }
  kbd_unsubscribe_int();
  timer_unsubscribe_int();
  return 0;
}
