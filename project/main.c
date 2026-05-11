#include <lcom/lcf.h>
#include <lcom/proj.h>

#include "mouse&keyboard/i8042.h"
#include "mouse&keyboard/kbc.h"

int (main)(int argc, char *argv[]) {
  lcf_set_language("EN-US");

  if (lcf_start(argc, argv) != 0) {
    return 1;
  }

  lcf_cleanup();
  return 0;
}

int (proj_main_loop)(int argc, char *argv[]) {
  int ipc_status;
  int r;
  message msg;
  uint8_t bit_no;
  uint32_t irq_set;

  (void) argc;
  (void) argv;

  if (vg_init(0x115) == NULL) {
    return 1;
  }

  if (vg_draw_rectangle(120, 90, 200, 120, 0xFFFF00) != 0) {
    vg_exit();
    return 1;
  }

  if (kbd_subscribe_int(&bit_no) != 0) {
    vg_exit();
    return 1;
  }

  irq_set = BIT(bit_no);
  scancode = 0;
  scancode_ready = false;

  while (scancode != ESC_BREAK) {
    if ((r = driver_receive(ANY, &msg, &ipc_status)) != 0) {
      continue;
    }

    if (is_ipc_notify(ipc_status) && _ENDPOINT_P(msg.m_source) == HARDWARE) {
      if (msg.m_notify.interrupts & irq_set) {
        kbc_ih();
      }
    }
  }

  kbd_unsubscribe_int();
  vg_exit();

  return 0;
}
