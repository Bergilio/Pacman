#include <lcom/lcf.h>
#include <lcom/proj.h>

#include "mouse&keyboard/i8042.h"
#include "mouse&keyboard/kbc.h"
#include "timer/timer.h"
#include "game.h"

int (main)(int argc, char *argv[]) {
  lcf_set_language("EN-US");
  if (lcf_start(argc, argv) != 0) return 1;
  lcf_cleanup();
  return 0;
}

int (proj_main_loop)(int argc, char *argv[]) {
  (void) argc; (void) argv;

  int ipc_status, r;
  message msg;
  uint8_t kbd_bit, timer_bit;
  uint32_t kbd_irq, timer_irq;

  if (vg_init(0x115) == NULL) return 1;

  if (kbd_subscribe_int(&kbd_bit) != 0) {
    vg_exit(); return 1;
  }
  if (timer_subscribe_int(&timer_bit) != 0) {
    kbd_unsubscribe_int(); vg_exit(); return 1;
  }
  if (timer_set_frequency(0, 60) != 0) {
    timer_unsubscribe_int(); kbd_unsubscribe_int(); vg_exit(); return 1;
  }

  kbd_irq   = BIT(kbd_bit);
  timer_irq = BIT(timer_bit);
  scancode  = 0;
  scancode_ready = false;

  game_init();
  game_render();

  while (!exit_game) {
    if ((r = driver_receive(ANY, &msg, &ipc_status)) != 0) {
      printf("driver_receive failed: %d\n", r);
      continue;
    }

    if (is_ipc_notify(ipc_status)) {
      switch (_ENDPOINT_P(msg.m_source)) {
        case HARDWARE:
          if (msg.m_notify.interrupts & timer_irq) {
            timer_int_handler();
            game_update();
            game_render();
          }
          if (msg.m_notify.interrupts & kbd_irq) {
            kbc_ih();
            if (scancode_ready) {
              game_handle_input(scancode);
              scancode_ready = false;
            }
          }
          break;
        default:
          break;
      }
    }
  }

  timer_unsubscribe_int();
  kbd_unsubscribe_int();
  vg_exit();
  return 0;
}
