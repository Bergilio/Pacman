/**
 * @file leaderboardModel.c
 * @brief Persistent leaderboard: load/save to a text file and sorted score insertion.
 *
 * Entries are kept sorted high-to-low and capped at LEADERBOARD_MAX. Each new score is
 * auto-named "USER-N" and dated from the RTC. Stored at LB_PATH between runs.
 */
#include "model.h"
#include "rtc.h"
#include <stdio.h>
#include <string.h>

#define LB_PATH "/tmp/pacman_lb.txt"

void leaderboard_load(void) {
    model.lb_count = 0;
    model.lb_next_user = 1;
    FILE *f = fopen(LB_PATH, "r");
    if (!f) return;
    fscanf(f, "NEXT %d\n", &model.lb_next_user);
    while (model.lb_count < LEADERBOARD_MAX) {
        LeaderEntry *e = &model.lb[model.lb_count];
        if (fscanf(f, "%9s %d %8s\n", e->name, &e->score, e->date) != 3) break;
        model.lb_count++;
    }
    fclose(f);
}

/** @brief Write the in-memory leaderboard (and the next-user counter) back to LB_PATH. */
static void leaderboard_save(void) {
    FILE *f = fopen(LB_PATH, "w");
    if (!f) return;
    fprintf(f, "NEXT %d\n", model.lb_next_user);
    for (int i = 0; i < model.lb_count; i++)
        fprintf(f, "%s %d %s\n", model.lb[i].name, model.lb[i].score, model.lb[i].date);
    fclose(f);
}

/**
 * @brief Format today's date from the RTC into a "DD-MM-YY" string.
 * @param buf Output buffer of at least 9 bytes; set to "" if the RTC read fails.
 */
static void current_date(char *buf) {
    rtc_date d;
    if (rtc_read_date(&d) != 0) {
        buf[0] = '\0';
        return;
    }
    buf[0] = '0' + d.day / 10;
    buf[1] = '0' + d.day % 10;
    buf[2] = '-';
    buf[3] = '0' + d.month / 10;
    buf[4] = '0' + d.month % 10;
    buf[5] = '-';
    buf[6] = '0' + d.year / 10;
    buf[7] = '0' + d.year % 10;
    buf[8] = '\0';
}

void leaderboard_insert(int score) {
    int pos = model.lb_count;
    int i;
    for (i = 0; i < model.lb_count; i++) {
        if (score > model.lb[i].score) { pos = i; break; }
    }
    if (pos >= LEADERBOARD_MAX) return;

    int end = model.lb_count < LEADERBOARD_MAX ? model.lb_count : LEADERBOARD_MAX - 1;
    for (i = end; i > pos; i--)
        model.lb[i] = model.lb[i - 1];

    /* build "USER-N" name */
    int n = model.lb_next_user;
    model.lb[pos].name[0] = 'U';
    model.lb[pos].name[1] = 'S';
    model.lb[pos].name[2] = 'E';
    model.lb[pos].name[3] = 'R';
    model.lb[pos].name[4] = '-';
    if (n < 10) {
        model.lb[pos].name[5] = '0' + n;
        model.lb[pos].name[6] = '\0';
    } else {
        model.lb[pos].name[5] = '0' + n / 10;
        model.lb[pos].name[6] = '0' + n % 10;
        model.lb[pos].name[7] = '\0';
    }

    model.lb[pos].score = score;
    current_date(model.lb[pos].date);
    model.lb_next_user++;
    if (model.lb_count < LEADERBOARD_MAX) model.lb_count++;
    leaderboard_save();
}
