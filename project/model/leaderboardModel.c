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

/* Fixed absolute path, deliberately decoupled from where the repo is cloned: proj
 * runs as a Minix system service (minix-service run), so its cwd is "/" and there is
 * no way to locate the project dir at runtime. A clone-independent path under /home
 * (always present and writable) means persistence works wherever the project lives.
 * On the real filesystem rather than /tmp, the board survives across reboots; fopen
 * fails gracefully if the file is absent, so the first run simply starts empty. */
#define LB_PATH "/home/leaderboard.txt"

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

    /* build "USER-N" name; snprintf scales to any digit count the buffer holds
     * (up to "USER-9999") and stays bounded, so the id keeps formatting correctly
     * as the persistent counter grows across sessions. */
    snprintf(model.lb[pos].name, sizeof(model.lb[pos].name), "USER-%d", model.lb_next_user);

    model.lb[pos].score = score;
    current_date(model.lb[pos].date);
    model.lb_next_user++;
    if (model.lb_count < LEADERBOARD_MAX) model.lb_count++;
    leaderboard_save();
}
