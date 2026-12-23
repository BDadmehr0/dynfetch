/*
 * util.c - shared helpers: strings, process spawning, formatting
 * SPDX-License-Identifier: GPL-2.0-only
 */
#define _GNU_SOURCE
#include "dynfetch.h"

#include <ctype.h>
#include <dirent.h>
#include <limits.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ioctl.h>
#include <unistd.h>

/* ------------------------------------------------------------------ */

char *xstrdup(const char *s)
{
    char *r = strdup(s ? s : "");
    if (!r) {
        fputs("dynfetch: out of memory\n", stderr);
        exit(1);
    }
    return r;
}

void str_trim(char *s)
{
    if (!s)
        return;
    size_t len = strlen(s);
    while (len && isspace((unsigned char)s[len - 1]))
        s[--len] = '\0';
    size_t i = 0;
    while (s[i] && isspace((unsigned char)s[i]))
        i++;
    if (i)
        memmove(s, s + i, len - i + 1);
}

bool str_starts(const char *s, const char *prefix)
{
    return s && prefix && strncmp(s, prefix, strlen(prefix)) == 0;
}

void str_to_lower(char *s)
{
    for (; *s; s++)
        *s = (char)tolower((unsigned char)*s);
}

void opt_normalize(const char *in, char *out, size_t n)
{
    size_t j = 0;
    for (size_t i = 0; in && in[i] && j + 1 < n; i++) {
        char c = in[i];
        if (c == '-' || c == '_')
            continue;
        out[j++] = (char)tolower((unsigned char)c);
    }
    out[j] = '\0';
}

/* ------------------------------------------------------------------ */

int run_cmd(const char *cmd, char *buf, size_t n)
{
    if (!buf || n == 0)
        return -1;
    buf[0] = '\0';

    FILE *fp = popen(cmd, "r");
    if (!fp)
        return -1;

    size_t used = 0;
    while (used + 1 < n) {
        size_t got = fread(buf + used, 1, n - 1 - used, fp);
        if (got == 0)
            break;
        used += got;
    }
    buf[used] = '\0';
    int rc = pclose(fp);
    return rc;
}

bool which_bin(const char *name)
{
    const char *path = getenv("PATH");
    if (!path || !name || !name[0])
        return false;
    if (strchr(name, '/'))
        return access(name, X_OK) == 0;

    char paths[4096];
    snprintf(paths, sizeof(paths), "%s", path);
    for (char *tok = strtok(paths, ":"); tok; tok = strtok(NULL, ":")) {
        char full[PATH_MAX];
        snprintf(full, sizeof(full), "%s/%s", tok, name);
        if (access(full, X_OK) == 0)
            return true;
    }
    return false;
}

bool read_text_file(const char *path, char *buf, size_t n)
{
    if (!buf || n == 0)
        return false;
    buf[0] = '\0';
    FILE *fp = fopen(path, "r");
    if (!fp)
        return false;
    size_t used = 0;
    while (used + 1 < n) {
        size_t got = fread(buf + used, 1, n - 1 - used, fp);
        if (got == 0)
            break;
        used += got;
    }
    buf[used] = '\0';
    fclose(fp);
    return true;
}

bool read_first_line(const char *path, char *buf, size_t n)
{
    if (!read_text_file(path, buf, n))
        return false;
    char *nl = strchr(buf, '\n');
    if (nl)
        *nl = '\0';
    return buf[0] != '\0';
}

void expand_home(const char *in, char *out, size_t n)
{
    if (!in || !out || n == 0)
        return;
    if (in[0] == '~' && (in[1] == '/' || in[1] == '\0')) {
        const char *home = getenv("HOME");
        snprintf(out, n, "%s%s", home ? home : "", in + 1);
    } else {
        snprintf(out, n, "%s", in);
    }
}

bool path_exists(const char *path)
{
    return path && path[0] && access(path, F_OK) == 0;
}

void term_size(int *cols, int *rows)
{
    int c = 80, r = 24;
    struct winsize ws;
    if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws) == 0 && ws.ws_col > 0) {
        c = ws.ws_col;
        r = ws.ws_row > 0 ? ws.ws_row : 24;
    }
    if (cols)
        *cols = c;
    if (rows)
        *rows = r;
}

/* ------------------------------------------------------------------ */
/* formatting                                                          */
/* ------------------------------------------------------------------ */

static const char *size_unit_name(int unit, SizePrefix p)
{
    /* unit 0 = bytes, 1 = first prefix, ... */
    static const char *iec[] = {"B", "KiB", "MiB", "GiB", "TiB",
                               "PiB", "EiB", "ZiB", "YiB"};
    static const char *si[]  = {"B", "kB", "MB", "GB", "TB",
                               "PB", "EB", "ZB", "YB"};
    static const char *jed[] = {"B", "KB", "MB", "GB", "TB",
                               "PB", "EB", "ZB", "YB"};
    const char **tab = p == PREFIX_SI ? si : (p == PREFIX_JEDEC ? jed : iec);
    if (unit < 0 || unit > 8)
        unit = 0;
    return tab[unit];
}

static bool size_wants_space(const Options *o)
{
    if (o->sizeSpace == SPACE_ALWAYS)
        return true;
    if (o->sizeSpace == SPACE_NEVER)
        return false;
    return true; /* default module behaviour: "8.15 GiB" */
}

void human_size(char *out, size_t n, unsigned long long bytes, const Options *o)
{
    double v = (double)bytes;
    int unit = 0;
    double base = (o->sizePrefix == PREFIX_SI) ? 1000.0 : 1024.0;

    while (v >= base && unit < o->sizeMaxPrefix) {
        v /= base;
        unit++;
    }

    int nd = o->sizeNdigits;
    char num[64];
    if (unit == 0)
        snprintf(num, sizeof(num), "%llu", bytes);
    else
        snprintf(num, sizeof(num), "%.*f", nd, v);

    snprintf(out, n, "%s%s%s", num, size_wants_space(o) ? " " : "",
             size_unit_name(unit, o->sizePrefix));
}

/* ------------------------------------------------------------------ */

static void duration_unit(char *out, size_t n, long value, const char *full,
                          const char *abbrev, const Options *o, bool plural)
{
    char unit[16];
    if (o->durAbbrev)
        snprintf(unit, sizeof(unit), "%s", abbrev);
    else if (plural)
        snprintf(unit, sizeof(unit), "%ss", full);
    else
        snprintf(unit, sizeof(unit), "%s", full);

    bool space;
    if (o->durSpace == SPACE_ALWAYS)
        space = true;
    else if (o->durSpace == SPACE_NEVER)
        space = false;
    else
        space = !o->durAbbrev; /* "1 hour" vs "1h" */

    snprintf(out, n, "%ld%s%s", value, space ? " " : "", unit);
}

void human_duration(char *out, size_t n, double seconds, const Options *o)
{
    long total = (long)seconds;
    long d = total / 86400;
    long h = (total % 86400) / 3600;
    long m = (total % 3600) / 60;
    long s = total % 60;

    char part[3][48];
    int np = 0;

    if (d > 0) {
        duration_unit(part[np++], sizeof(part[0]), d, "day", "d", o, d != 1);
        if (h > 0)
            duration_unit(part[np++], sizeof(part[0]), h, "hour", "h", o, h != 1);
    } else if (h > 0) {
        duration_unit(part[np++], sizeof(part[0]), h, "hour", "h", o, h != 1);
        if (m > 0)
            duration_unit(part[np++], sizeof(part[0]), m, "minute", "m", o, m != 1);
    } else if (m > 0) {
        duration_unit(part[np++], sizeof(part[0]), m, "minute", "m", o, m != 1);
        if (s > 0 && d == 0 && h == 0)
            duration_unit(part[np++], sizeof(part[0]), s, "second", "s", o, s != 1);
    } else {
        duration_unit(part[np++], sizeof(part[0]), s, "second", "s", o, s != 1);
    }

    if (np == 1) {
        snprintf(out, n, "%s", part[0]);
    } else if (np == 2) {
        snprintf(out, n, "%s, %s", part[0], part[1]);
    } else {
        snprintf(out, n, "%s, %s, %s", part[0], part[1], part[2]);
    }
}

/* ------------------------------------------------------------------ */
/* percentages                                                         */
/* ------------------------------------------------------------------ */

bool pct_wants_number(const Options *o)
{
    return o->pctType == 1 || o->pctType == 3 || o->pctType == 9;
}

bool pct_wants_bar(const Options *o)
{
    return o->pctType == 2 || o->pctType == 3 || o->pctType == 6 ||
           o->pctType == 10;
}

static bool pct_number_colored(const Options *o)
{
    return o->pctType == 3 || o->pctType == 9;
}

static bool pct_bar_colored(const Options *o)
{
    return o->pctType != 10;
}

static const Color *pct_threshold_color(const Options *o, double p,
                                        bool higherIsBetter)
{
    bool good, warn;
    if (higherIsBetter) {
        good = p >= 50.0;
        warn = p >= 20.0;
    } else {
        good = p <= 50.0;
        warn = p <= 80.0;
    }
    if (good)
        return &o->pctGreen;
    return warn ? &o->pctYellow : &o->pctRed;
}

bool fmt_percent_number(char *out, size_t n, double p, bool higherIsBetter,
                        const Options *o, bool forceColor)
{
    char num[64];
    int width = o->pctWidth;
    char fmt[16];
    if (width > 0)
        snprintf(fmt, sizeof(fmt), "%%%d.%df", width, o->pctNdigits);
    else
        snprintf(fmt, sizeof(fmt), "%%.%df", o->pctNdigits);
    snprintf(num, sizeof(num), fmt, p);

    bool space;
    if (o->pctSpace == SPACE_ALWAYS)
        space = true;
    else if (o->pctSpace == SPACE_NEVER)
        space = false;
    else
        space = false; /* default module behaviour: "42%" */

    char tail[8];
    snprintf(tail, sizeof(tail), "%s%%", space ? " " : "");

    bool color = forceColor && pct_number_colored(o) && g_use_color;
    if (color) {
        char ansi[40];
        color_ansi(pct_threshold_color(o, p, higherIsBetter), false,
                   ansi, sizeof(ansi));
        snprintf(out, n, "%s%s%s\033[0m", ansi, num, tail);
    } else {
        snprintf(out, n, "%s%s", num, tail);
    }
    return true;
}

bool fmt_percent_bar(char *out, size_t n, double p, bool higherIsBetter,
                     const Options *o, bool forceColor)
{
    if (p < 0)
        p = 0;
    if (p > 100)
        p = 100;

    int w = o->barWidth > 0 ? o->barWidth : 10;
    int filled = (int)(p / 100.0 * w + 0.5);
    if (filled > w)
        filled = w;

    bool color = forceColor && pct_bar_colored(o) && g_use_color;
    char ansiF[40] = "", ansiT[40] = "", ansiB[40] = "";
    if (color) {
        if (o->barElapsed.input[0])
            color_ansi(&o->barElapsed, false, ansiF, sizeof(ansiF));
        else
            color_ansi(pct_threshold_color(o, p, higherIsBetter), false,
                       ansiF, sizeof(ansiF));
        color_ansi(&o->barTotal, false, ansiT, sizeof(ansiT));
        color_ansi(&o->barBorder, false, ansiB, sizeof(ansiB));
    }

    char mid[512] = "";
    size_t used = 0;
    for (int i = 0; i < w && used + 64 < sizeof(mid); i++) {
        bool elapsed = i < filled;
        int c = snprintf(mid + used, sizeof(mid) - used, "%s%s",
                         elapsed ? ansiF : ansiT,
                         elapsed ? o->barCharElapsed : o->barCharTotal);
        if (c < 0)
            break;
        used += (size_t)c;
    }

    snprintf(out, n, "%s%s%s%s%s%s", ansiB, o->barBorderL, ansiB, mid,
             ansiB, o->barBorderR);
    if (color)
        strncat(out, "\033[0m", n - strlen(out) - 1);
    return true;
}

/* ------------------------------------------------------------------ */

void json_escape(const char *in, char *out, size_t n)
{
    size_t j = 0;
    for (size_t i = 0; in && in[i] && j + 8 < n; i++) {
        unsigned char c = (unsigned char)in[i];
        switch (c) {
        case '"':  if (j + 2 < n) { out[j++] = '\\'; out[j++] = '"'; } break;
        case '\\': if (j + 2 < n) { out[j++] = '\\'; out[j++] = '\\'; } break;
        case '\n': if (j + 2 < n) { out[j++] = '\\'; out[j++] = 'n'; } break;
        case '\r': if (j + 2 < n) { out[j++] = '\\'; out[j++] = 'r'; } break;
        case '\t': if (j + 2 < n) { out[j++] = '\\'; out[j++] = 't'; } break;
        default:
            if (c < 0x20) {
                if (j + 7 < n)
                    j += (size_t)snprintf(out + j, n - j, "\\u%04x", c);
            } else {
                out[j++] = (char)c;
            }
        }
    }
    out[j] = '\0';
}
