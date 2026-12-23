/*
 * main.c - entry point and animation loop
 * SPDX-License-Identifier: GPL-2.0-only
 */
#define _GNU_SOURCE
#include "dynfetch.h"

#include <errno.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>

volatile sig_atomic_t g_running = 1;

static void on_signal(int sig)
{
    (void)sig;
    g_running = 0;
}

void install_signal_handlers(void)
{
    struct sigaction sa;
    memset(&sa, 0, sizeof(sa));
    sa.sa_handler = on_signal;
    sigaction(SIGINT, &sa, NULL);
    sigaction(SIGTERM, &sa, NULL);
}

static double now_sec(void)
{
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (double)ts.tv_sec + ts.tv_nsec / 1e9;
}

static void sleep_until(double t)
{
    struct timespec ts;
    ts.tv_sec = (time_t)t;
    ts.tv_nsec = (long)((t - (double)ts.tv_sec) * 1e9);
    while (clock_nanosleep(CLOCK_MONOTONIC, TIMER_ABSTIME, &ts, NULL) == EINTR)
        if (!g_running)
            break;
}

static long frame_interval_ms(const Options *o)
{
    if (o->dynamicInterval > 0)
        return o->dynamicInterval;
    if (o->fps > 0) {
        long ms = 1000 / o->fps;
        return ms > 0 ? ms : 1;
    }
    return 0; /* fps 0 = still */
}

static void do_dump(const Options *o, const Logo *lg, Row *rows, int nrows)
{
    if (mkdir(o->dumpDir, 0755) != 0 && errno != EEXIST) {
        fprintf(stderr, "dynfetch: cannot create directory '%s'\n",
                o->dumpDir);
        return;
    }
    int count = o->dumpCount > 0 ? o->dumpCount : 60;
    long ms = frame_interval_ms(o);
    if (ms <= 0)
        ms = 66;

    Frame f = {0};
    for (int i = 0; i < count && g_running; i++) {
        double elapsed = i * (ms / 1000.0);
        int idx = lg->frameCount > 0 ? i % lg->frameCount : i;
        logo_render(lg, o, idx, elapsed, &f);
        char path[600];
        snprintf(path, sizeof(path), "%s/frame_%03d.ans", o->dumpDir, i);
        FILE *fp = fopen(path, "w");
        if (!fp) {
            fprintf(stderr, "dynfetch: cannot write '%s'\n", path);
            break;
        }
        display_frame(fp, o, lg, &f, rows, nrows, false);
        fclose(fp);
    }
    free(f.c);
    fprintf(stderr, "dynfetch: wrote %d frames to %s\n", count,
            o->dumpDir);
}

int main(int argc, char **argv)
{
    Options o;
    options_init(&o);

    int r = options_parse_cli(&o, argc, argv);
    if (r < 0)
        return 1;
    if (r > 0)
        return 0; /* informational action already printed */

    if (o.genConfig) {
        options_gen_config(&o,
                           o.genConfigPath[0] ? o.genConfigPath : NULL);
        return 0;
    }

    g_tty = isatty(STDOUT_FILENO) == 1;
    bool plain = o.pipeMode == 1 || (o.pipeMode < 0 && !g_tty);
    if (getenv("NO_COLOR") && getenv("NO_COLOR")[0])
        plain = true;
    if (o.format == 1 || o.json)
        plain = true;
    if (o.dumpDir[0] && o.pipeMode != 1)
        plain = false; /* frame dumps keep colors for the GIF script */
    g_use_color = !plain;

    if (o.noBuffer)
        setvbuf(stdout, NULL, _IONBF, 0);

    char err[512] = "";
    Logo lg;
    if (!logo_resolve(&o, &lg, err, sizeof(err))) {
        fprintf(stderr, "dynfetch: %s\n", err);
        return 1;
    }

    /* an imported animation may bring its own default fps */
    if (lg.fps > 0 && !o.fpsSet && o.dynamicInterval <= 0)
        o.fps = lg.fps;

    Row rows[MAX_ROWS];
    int nrows = info_detect(&o, rows, MAX_ROWS);

    if (o.format == 1 || o.json) {
        display_json(stdout, &o, rows, nrows);
        logo_free(&lg);
        return 0;
    }

    if (o.dumpDir[0]) {
        do_dump(&o, &lg, rows, nrows);
        logo_free(&lg);
        return 0;
    }

    long intervalMs = frame_interval_ms(&o);
    bool still = plain || o.logoAnimFrame >= 1 || intervalMs <= 0;

    if (still) {
        Frame f = {0};
        int startIdx = o.logoAnimFrame >= 1 ? o.logoAnimFrame - 1 : 0;
        double elapsed = startIdx * (intervalMs > 0
                                     ? intervalMs / 1000.0
                                     : 1.0 / 15.0);
        logo_render(&lg, &o, startIdx, elapsed, &f);
        display_static(stdout, &o, &lg, &f, rows, nrows);
        free(f.c);
        logo_free(&lg);
        return 0;
    }

    /* animated loop ---------------------------------------------- */
    install_signal_handlers();
    if (o.hideCursor)
        fputs("\033[?25l", stdout);
    if (o.disableLinewrap)
        fputs("\033[?7l", stdout);
    fflush(stdout);

    Frame f = {0};
    double t0 = now_sec();
    double next = t0 + intervalMs / 1000.0;
    double lastInfo = t0;
    long ticks = 0;
    int frameBase = 0;
    (void)frameBase;

    while (g_running) {
        double t = now_sec();
        double elapsed = t - t0;

        if (o.watch > 0 && t - lastInfo >= (double)o.watch) {
            nrows = info_detect(&o, rows, MAX_ROWS);
            lastInfo = t;
        }

        int idx = 0;
        if (lg.frameCount > 0) {
            idx = (int)(ticks % lg.frameCount);
        } else {
            idx = (int)ticks;
        }
        logo_render(&lg, &o, idx, elapsed, &f);
        display_frame(stdout, &o, &lg, &f, rows, nrows, true);
        fflush(stdout);
        ticks++;

        next += intervalMs / 1000.0;
        double now2 = now_sec();
        if (next < now2)
            next = now2 + intervalMs / 1000.0;
        if (g_running)
            sleep_until(next);
    }

    if (o.hideCursor)
        fputs("\033[?25h", stdout);
    if (o.disableLinewrap)
        fputs("\033[?7h", stdout);
    fputs("\033[0m", stdout);
    fputc('\n', stdout);
    fflush(stdout);

    free(f.c);
    logo_free(&lg);
    return 0;
}
