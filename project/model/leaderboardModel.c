#include "model.h"
#include <stdio.h>
#include <string.h>
#include <time.h>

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

static void leaderboard_save(void) {
    FILE *f = fopen(LB_PATH, "w");
    if (!f) return;
    fprintf(f, "NEXT %d\n", model.lb_next_user);
    for (int i = 0; i < model.lb_count; i++)
        fprintf(f, "%s %d %s\n", model.lb[i].name, model.lb[i].score, model.lb[i].date);
    fclose(f);
}

static void current_date(char *buf) {
    time_t t = time(NULL);
    struct tm *tm = localtime(&t);
    buf[0] = '0' + tm->tm_mday / 10;
    buf[1] = '0' + tm->tm_mday % 10;
    buf[2] = '-';
    buf[3] = '0' + (tm->tm_mon + 1) / 10;
    buf[4] = '0' + (tm->tm_mon + 1) % 10;
    buf[5] = '-';
    buf[6] = '0' + (tm->tm_year % 100) / 10;
    buf[7] = '0' + (tm->tm_year % 100) % 10;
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
