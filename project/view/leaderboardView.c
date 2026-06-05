/**
 * @file leaderboardView.c
 * @brief Renders the leaderboard: ranked rows with name, score and date.
 */
#include "viewInternal.h"

/* Row/column geometry. Glyphs are 8px tall, so text is offset by (ROW_H-8)/2 to
 * sit vertically centred in its row. Columns are expressed relative to ROW_X so
 * the whole table stays centred on the 800px screen. */
#define LB_ROW_W      420
#define LB_ROW_X      ((SCREEN_W - LB_ROW_W) / 2)
#define LB_ROW_H       30
#define LB_ROW_PITCH   36
#define LB_TEXT_DY     ((LB_ROW_H - 8) / 2)
#define LB_HEADER_Y   116
#define LB_LIST_Y     140
#define LB_COL_RANK   (LB_ROW_X + 16)
#define LB_COL_NAME   (LB_ROW_X + 72)
#define LB_COL_SCORE_R (LB_ROW_X + 300)   /* right edge of the right-aligned score */
#define LB_COL_DATE   (LB_ROW_X + 320)

void render_leaderboard(void) {
    int i;

    /* themed background + title, matching the menu/settings screens */
    vg_draw_rectangle(0, 0, SCREEN_W, SCREEN_H, 0x000011);
    draw_string_scaled("LEADERBOARD", (SCREEN_W - 11 * 18) / 2, 40, 2);
    vg_draw_rectangle((SCREEN_W - 260) / 2, 86, 260, 3, 0xFFCC00);

    if (model.lb_count == 0) {
        draw_string("NO SCORES YET", (SCREEN_W - 13 * 9) / 2, 290);
        draw_string("PRESS ENTER", (SCREEN_W - 11 * 9) / 2, 540);
        return;
    }

    /* framing panel (yellow border + inner fill), like the pause/end panels */
    int panel_x = LB_ROW_X - 16;
    int panel_y = LB_HEADER_Y - 14;
    int panel_w = LB_ROW_W + 32;
    int panel_h = (LB_LIST_Y - panel_y) + model.lb_count * LB_ROW_PITCH + 8;
    vg_draw_rectangle(panel_x - 3, panel_y - 3, panel_w + 6, panel_h + 6, 0xFFCC00);
    vg_draw_rectangle(panel_x, panel_y, panel_w, panel_h, 0x000022);

    /* column headers */
    draw_string("RANK",  LB_COL_RANK, LB_HEADER_Y);
    draw_string("NAME",  LB_COL_NAME, LB_HEADER_Y);
    draw_string("SCORE", LB_COL_SCORE_R - 5 * 9, LB_HEADER_Y);
    draw_string("DATE",  LB_COL_DATE, LB_HEADER_Y);

    uint32_t bar_colors[3] = {0xFFD700, 0xC0C0C0, 0xCD7F32};

    for (i = 0; i < model.lb_count; i++) {
        int row_top = LB_LIST_Y + i * LB_ROW_PITCH;
        uint16_t ty = (uint16_t)(row_top + LB_TEXT_DY);

        /* row background + rank colour bar (gold/silver/bronze for the top 3) */
        vg_draw_rectangle(LB_ROW_X, (uint16_t)row_top, LB_ROW_W, LB_ROW_H, 0x1A1A2A);
        uint32_t bc = i < 3 ? bar_colors[i] : 0x555555;
        vg_draw_rectangle(LB_ROW_X, (uint16_t)row_top, 5, LB_ROW_H, bc);

        /* rank number */
        draw_number(i + 1, LB_COL_RANK, ty);

        /* player name (USER-N) */
        draw_string(model.lb[i].name, LB_COL_NAME, ty);

        /* score, right-aligned (draw_number steps 10px per digit) */
        int score = model.lb[i].score;
        int digits = 1, tmp = score;
        while (tmp >= 10) { digits++; tmp /= 10; }
        draw_number(score, (uint16_t)(LB_COL_SCORE_R - digits * 10), ty);

        /* date DD-MM-YY */
        draw_string(model.lb[i].date, LB_COL_DATE, ty);
    }

    draw_string("PRESS ENTER", (SCREEN_W - 11 * 9) / 2, 540);
}
