/**
 * @file main.c
 * @brief Program entry point and the main interrupt-driven game loop.
 *
 * Wires the project to the LCF runtime, subscribes the timer/keyboard/mouse/serial
 * interrupts, then loops on driver_receive(): the 60 Hz timer drives one game update and
 * redraw, while keyboard, mouse and serial interrupts feed input to the controller. The
 * MVC split is: model/ owns state, view/ renders it, controller/ mutates it from input.
 */
#include <lcom/lcf.h>
#include <lcom/proj.h>

#include "kbc.h"
#include "mouse.h"
#include "timer.h"
#include "serial/serial.h"
#include "controller/serialController.h"
#include "model/model.h"
#include "view/view.h"
#include "controller/controller.h"

/**
 * @brief LCF entry point: configure logging/language and hand control to the framework.
 * @param argc Argument count.
 * @param argv Argument vector.
 * @return 0 on success, 1 on startup failure.
 */
int main ( int argc , char * argv []) {
  lcf_set_language("EN-US");
  lcf_log_output("/home/lcom/labs/project/output/output.txt");
  if (lcf_start(argc,argv)) return 1;
  return lcf_cleanup() ;
}

/**
 * @brief The game's main loop: set up video and interrupts, run until exit, then tear down.
 * @param argc Unused.
 * @param argv Unused.
 * @return 0 on clean exit, 1 if initialisation failed.
 */
int (proj_main_loop)(int argc, char *argv[]) {
  (void) argc; (void) argv;

  int ipc_status, r;
  message msg;
  struct packet pp;
  uint8_t kbd_bit, timer_bit, mouse_bit, serial_bit;
  uint32_t kbd_irq, timer_irq, mouse_irq, serial_irq;

  if (vg_init(0x115) == NULL) return 1;

  if (kbd_subscribe_int(&kbd_bit) != 0) {
    vg_exit(); return 1;
  }
  if ((timer_subscribe_int)(&timer_bit) != 0) {
    kbd_unsubscribe_int(); vg_exit(); return 1;
  }
  if (timer_set_frequency(0, 60) != 0) {
    (timer_unsubscribe_int)(); kbd_unsubscribe_int(); vg_exit(); return 1;
  }
  if (mouse_enable_data_report() != 0) {
    mouse_unsubscribe_int(); (timer_unsubscribe_int)(); kbd_unsubscribe_int(); vg_exit(); return 1;
  }
  if (mouse_subscribe_int(&mouse_bit) != 0) {
    (timer_unsubscribe_int)(); kbd_unsubscribe_int(); vg_exit(); return 1;
  }
  if (serial_subscribe_int(&serial_bit) != 0) {
    mouse_unsubscribe_int(); timer_unsubscribe_int(); kbd_unsubscribe_int(); vg_exit(); return 1;
  }
  serial_init();

  kbd_irq    = BIT(kbd_bit);
  timer_irq  = BIT(timer_bit);
  mouse_irq  = BIT(mouse_bit);
  serial_irq = BIT(serial_bit);
  scancode  = 0;
  scancode_ready = false;

  model_init();
  view_init();
  view_draw_game();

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
            controller_update_game();
            view_draw_game();
          }
          if (msg.m_notify.interrupts & kbd_irq) {
            kbc_ih();
            if (scancode_ready) {
              controller_handle_kbd(scancode);
              scancode_ready = false;
            }
          }
          if (msg.m_notify.interrupts & mouse_irq) {
            mouse_ih();
            if (mouse_packet_ready()) {
              mouse_get_packet(&pp);
              controller_handle_mouse(&pp);
            }
          }
          if (msg.m_notify.interrupts & serial_irq) {
            serial_ih();
            while (serial_has_data())
              serial_sync_handle_byte(serial_get_byte());
          }
          break;
        default:
          break;
      }
    }
  }

  serial_unsubscribe_int();
  mouse_unsubscribe_int();
  mouse_disable_data_report();
  (timer_unsubscribe_int)();
  kbd_unsubscribe_int();
  vg_exit();
  return 0;
}
