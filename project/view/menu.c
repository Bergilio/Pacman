#include "menu.h"

/* O desenho do menu de pausa foi movido para view.c
 * de forma a partilhar as funções de texto (draw_string / draw_string_scaled)
 * e manter o mesmo estilo visual do menu principal. */
void menu_draw_pause(int selected_option) {
    (void) selected_option; /* não utilizado — desenho feito em view.c */
}
