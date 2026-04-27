// IMPORTANT: you must include the following line in all your C files
#include <lcom/lcf.h>

#include <stdint.h>
#include <stdio.h>

// Any header files included below this line should have been created by you

#include "mouse.h"
#include "i8042.h"

extern int counter;

int main(int argc, char *argv[]) {
  // sets the language of LCF messages (can be either EN-US or PT-PT)
  lcf_set_language("EN-US");

  // enables to log function invocations that are being "wrapped" by LCF
  // [comment this out if you don't want/need/ it]
  lcf_trace_calls("/home/lcom/labs/lab4/trace.txt");

  // enables to save the output of printf function calls on a file
  // [comment this out if you don't want/need it]
  lcf_log_output("/home/lcom/labs/lab4/output.txt");

  // handles control over to LCF
  // [LCF handles command line arguments and invokes the right function]
  if (lcf_start(argc, argv))
    return 1;

  // LCF clean up tasks
  // [must be the last statement before return]
  lcf_cleanup();

  return 0;
}


int (mouse_test_packet)(uint32_t cnt) {
  int ipc_status, r;
  message msg;
  uint8_t mouse_irq;
  mouse_enable_data_report();
  if(mouse_subscribe_int(&mouse_irq) != 0)
    return 1;
  struct packet pp;
  uint32_t packets = 0;
  while(packets < cnt){
    if((r = driver_receive(ANY, &msg, &ipc_status)) != 0){
      printf("driver_receive failed with %d\n", r);
      continue;
    }
    if(is_ipc_notify(ipc_status)){
      switch(_ENDPOINT_P(msg.m_source)){
        case HARDWARE:
          if(msg.m_notify.interrupts & BIT(mouse_irq)){
            mouse_ih();
            if(mouse_packet_ready()){
              mouse_get_packet(&pp);
              mouse_print_packet(&pp);
              packets++;
            }
          }
          break;
      }
    }
  }
  mouse_unsubscribe_int();
  mouse_disable_data_report();
  return 0;
}

int (mouse_test_async)(uint8_t idle_time) {
  int ipc_status, r;
  message msg;
  uint8_t mouse_irq;
  uint8_t timer_irq;
  mouse_enable_data_report();
  mouse_subscribe_int(&mouse_irq);
  timer_subscribe_int(&timer_irq);
  struct packet pp;
  counter = 0;
  uint32_t idle_ticks = idle_time * sys_hz();
  while((uint32_t)counter < idle_ticks){
    if((r = driver_receive(ANY, &msg, &ipc_status)) != 0){
      printf("driver_receive failed with %d\n", r);
      continue;
    }
    if(is_ipc_notify(ipc_status)){
      switch(_ENDPOINT_P(msg.m_source)){
        case HARDWARE:
          if(msg.m_notify.interrupts & BIT(mouse_irq)){
            mouse_ih();
            if(mouse_packet_ready()){
              mouse_get_packet(&pp);
              mouse_print_packet(&pp);
              counter = 0;
            }
          }
          if(msg.m_notify.interrupts & BIT(timer_irq)){
            timer_int_handler();
          }
          break;
      }
    }
  }
  mouse_unsubscribe_int();
  timer_unsubscribe_int();
  mouse_disable_data_report();
  return 0;
}
