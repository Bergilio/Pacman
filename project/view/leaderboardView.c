/**
 * @file leaderboardView.c
 * @brief Renders the leaderboard: ranked rows with name, score and date.
 */
#include "viewInternal.h"

void render_leaderboard(void) {
    int i;
    vg_clear();

    /* title centered: "LEADERBOARD" = 11 chars * 9 * scale2 = 198px wide */
    draw_string_scaled("LEADERBOARD", (SCREEN_W - 198) / 2, 40, 2);
    vg_draw_rectangle((SCREEN_W - 260) / 2, 40 + 20, 260, 2, 0xFFCC00);

    if (model.lb_count == 0) {
        draw_string("NO SCORES YET", (SCREEN_W - 13 * 9) / 2, 280);
    } else {
        uint32_t bar_colors[3] = {0xFFD700, 0xC0C0C0, 0xCD7F32};

        for (i = 0; i < model.lb_count; i++) {
            uint16_t y = (uint16_t)(110 + i * 34);

            /* row background */
            vg_draw_rectangle(218, (uint16_t)(y - 3), 364, 28, 0x111111);

            /* rank color bar */
            uint32_t bc = i < 3 ? bar_colors[i] : 0x555555;
            vg_draw_rectangle(218, (uint16_t)(y - 1), 4, 22, bc);

            /* rank number */
            draw_number(i + 1, 228, y);

            /* player name (USER-N) */
            draw_string(model.lb[i].name, 262, y);

            /* score right-aligned ending at x=460 */
            int score = model.lb[i].score;
            int digits = 1, tmp = score;
            while (tmp >= 10) { digits++; tmp /= 10; }
            draw_number(score, (uint16_t)(460 - digits * 10), y);

            /* date DD-MM-YY */
            draw_string(model.lb[i].date, 480, y);
        }
    }

    draw_string("PRESS ENTER", (SCREEN_W - 11 * 9) / 2, 540);
}
