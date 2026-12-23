/*
 * display.c - layout: animated logo next to the info list, JSON output
 * SPDX-License-Identifier: GPL-2.0-only
 */
#define _GNU_SOURCE
#include "dynfetch.h"

#include <stdarg.h>
#include <stdlib.h>
#include <string.h>

bool g_use_color = false;
bool g_tty = false;

/* ------------------------------------------------------------------ */

static size_t disp_width(const char *s)
{
    size_t w = 0;
    for (size_t i = 0; s && s[i];) {
        unsigned char b = (unsigned char)s[i];
        int len = 1;
        if ((b & 0xE0) == 0xC0)
            len = 2;
        else if ((b & 0xF0) == 0xE0)
            len = 3;
        else if ((b & 0xF8) == 0xF0)
            len = 4;
        i += (size_t)len;
        w++;
    }
    return w;
}

static void append(char *out, size_t n, const char *s)
{
    size_t l = strlen(out);
    if (l < n)
        snprintf(out + l, n - l, "%s", s);
}

static void appendf(char *out, size_t n, const char *fmt, ...)
{
    size_t l = strlen(out);
    if (l >= n)
        return;
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(out + l, n - l, fmt, ap);
    va_end(ap);
}

/* rendered key text (icon + gap + name) for a module key */
static void key_display(const Options *o, const char *key, char *out,
                        size_t n)
{
    out[0] = '\0';
    if (o->keyType == KEY_NONE)
        return;
    const Module *m = module_find(key);
    const char *icon = m ? m->icon : NULL;

    switch (o->keyType) {
    case KEY_NONE:
        break;
    case KEY_ICON:
        if (icon)
            snprintf(out, n, "%s", icon);
        else
            snprintf(out, n, "%s", key);
        break;
    case KEY_STRING:
        snprintf(out, n, "%s", key);
        break;
    case KEY_BOTH: {
        char gap[8];
        int g = o->keyBothGap;
        if (g < 0)
            g = 0;
        if (g > 6)
            g = 6;
        memset(gap, ' ', (size_t)g);
        gap[g] = '\0';
        if (icon)
            snprintf(out, n, "%s%s%s", icon, gap, key);
        else
            snprintf(out, n, "%s", key);
        break;
    }
    }
}

int display_key_width(const Options *o, const Row *rows, int nrows)
{
    if (o->keyWidth > 0)
        return o->keyWidth;
    int w = 0;
    char kd[256];
    for (int i = 0; i < nrows; i++) {
        if (rows[i].kind != ROW_NORMAL)
            continue;
        key_display(o, rows[i].key, kd, sizeof(kd));
        int lw = (int)disp_width(kd);
        if (lw > w)
            w = lw;
    }
    return w;
}

static int separator_line_width(const Options *o, int logoColW, bool logoShown)
{
    (void)o;
    if (logoShown && logoColW > 0)
        return logoColW;
    return 20;
}

/* build one info row into `out` */
static void render_info_row(char *out, size_t n, const Options *o,
                            const Row *r, int keyW, int logoColW,
                            bool logoShown, bool color)
{
    out[0] = '\0';

    if (r->kind == ROW_BREAK)
        return;

    if (r->kind == ROW_TITLE) {
        if (color) {
            char ansi[40];
            color_ansi(&o->colTitle, o->brightColor, ansi, sizeof(ansi));
            appendf(out, n, "%s", ansi);
        }
        append(out, n, r->value);
        if (color)
            append(out, n, "\033[0m");
        return;
    }

    if (r->kind == ROW_SEPARATOR) {
        int width = separator_line_width(o, logoColW, logoShown);
        if (color) {
            char ansi[40];
            color_ansi(&o->colTitle, o->brightColor, ansi, sizeof(ansi));
            appendf(out, n, "%s", ansi);
        }
        for (int i = 0; i < width; i++)
            append(out, n, "\xe2\x94\x80"); /* U+2500 */
        if (color)
            append(out, n, "\033[0m");
        return;
    }

    /* ROW_NORMAL */
    char kd[256];
    key_display(o, r->key, kd, sizeof(kd));
    bool hasKey = kd[0] != '\0';

    if (hasKey && o->keyPadLeft > 0) {
        for (int i = 0; i < o->keyPadLeft; i++)
            append(out, n, " ");
    }

    if (hasKey) {
        if (color) {
            char ansi[40];
            color_ansi(&o->colKeys, o->brightColor, ansi, sizeof(ansi));
            appendf(out, n, "%s", ansi);
        }
        append(out, n, kd);
        if (color)
            append(out, n, "\033[0m");
        int w = (int)disp_width(kd);
        for (int i = w; i < keyW; i++)
            append(out, n, " ");

        if (color) {
            char ansi[40];
            color_ansi(&o->colSeparator, false, ansi, sizeof(ansi));
            appendf(out, n, "%s", ansi);
        }
        append(out, n, o->separator);
        if (color)
            append(out, n, "\033[0m");
    }

    if (color) {
        char ansi[40];
        color_ansi(&o->colOutput, false, ansi, sizeof(ansi));
        appendf(out, n, "%s", ansi);
    }
    append(out, n, r->value);
    if (color)
        append(out, n, "\033[0m");

    if (o->stat) {
        if (color)
            append(out, n, "\033[90m");
        appendf(out, n, " (%.2fms)", r->ms);
        if (color)
            append(out, n, "\033[0m");
    }
}

/* build one logo row (or blanks) into `out` */
static void render_logo_row(char *out, size_t n, const Options *o,
                            const Logo *lg, const Frame *f, int fy,
                            int padL, int padR, bool color)
{
    out[0] = '\0';
    for (int i = 0; i < padL; i++)
        append(out, n, " ");

    if (f && fy >= 0 && fy < f->h) {
        for (int x = 0; x < f->w; x++) {
            const Cell *c = &f->c[fy * f->w + x];
            if (c->len == 0) {
                append(out, n, " ");
                continue;
            }
            if (color) {
                char ansi[40];
                logo_lvl_ansi(o, lg, c->lvl, ansi, sizeof(ansi));
                appendf(out, n, "%s", ansi);
            }
            size_t l = strlen(out);
            if (l + c->len + 1 < n) {
                memcpy(out + l, c->b, c->len);
                out[l + c->len] = '\0';
            }
            if (color)
                append(out, n, "\033[0m");
        }
    } else {
        int w = f ? f->w : 0;
        for (int x = 0; x < w; x++)
            append(out, n, " ");
    }

    for (int i = 0; i < padR; i++)
        append(out, n, " ");
}

static void trim_trailing_spaces(char *s)
{
    size_t l = strlen(s);
    while (l && s[l - 1] == ' ')
        s[--l] = '\0';
}

/* ------------------------------------------------------------------ */

void display_frame(FILE *out, const Options *o, const Logo *lg,
                   const Frame *f, const Row *rows, int nrows, bool clear)
{
    int cols = 80, termRows = 24;
    if (clear)
        term_size(&cols, &termRows);

    bool logoShown = lg && lg->name[0] && f && f->w > 0 && f->h > 0;
    int padL = o->logoPadL, padR = o->logoPadR;
    int padT = o->logoPadT, padB = o->logoPadB;
    int logoColW = logoShown ? padL + f->w + padR : 0;
    int gap = logoShown ? 2 : 0;
    int keyW = display_key_width(o, rows, nrows);
    int logoEnd = logoShown ? padT + f->h + padB : 0;

    if (clear)
        fputs("\033[H\033[2J", out);

    LogoPos pos = o->logoPos;
    if (pos == POS_AUTO) {
        if (!g_tty || !logoShown)
            pos = POS_LEFT;
        else
            pos = (logoColW + gap + 32) <= cols ? POS_LEFT : POS_TOP;
    }
    if (!logoShown)
        pos = POS_LEFT;

    char row[16384];
    int rowsTotal;

    if (pos == POS_TOP) {
        rowsTotal = logoShown ? logoEnd + nrows : nrows;
        if (clear && g_tty && rowsTotal > termRows)
            rowsTotal = termRows;

        int y = 0;
        for (; logoShown && y < logoEnd && y < rowsTotal; y++) {
            int fy = y - padT;
            render_logo_row(row, sizeof(row), o, lg, f, fy, padL, padR,
                            g_use_color);
            if (!g_use_color)
                trim_trailing_spaces(row);
            fputs(row, out);
            fputc('\n', out);
        }
        for (int i = 0; i < nrows && y < rowsTotal; i++, y++) {
            render_info_row(row, sizeof(row), o, &rows[i], keyW,
                            logoColW, logoShown, g_use_color);
            if (!g_use_color)
                trim_trailing_spaces(row);
            fputs(row, out);
            fputc('\n', out);
        }
        return;
    }

    /* LEFT or RIGHT */
    rowsTotal = nrows;
    if (logoShown && (o->logoPrintRemaining || nrows == 0))
        rowsTotal = nrows > logoEnd ? nrows : logoEnd;
    if (clear && g_tty && rowsTotal > termRows)
        rowsTotal = termRows;

    /* for RIGHT without a known width, align to the longest info row */
    int infoW = 0;
    if (pos == POS_RIGHT) {
        if (g_tty)
            infoW = cols - logoColW - gap;
        else {
            for (int i = 0; i < nrows; i++) {
                char tmp[16384];
                render_info_row(tmp, sizeof(tmp), o, &rows[i], keyW,
                                logoColW, logoShown, false);
                int w = (int)disp_width(tmp);
                if (w > infoW)
                    infoW = w;
            }
        }
        if (infoW < 8)
            infoW = 8;
    }

    for (int y = 0; y < rowsTotal; y++) {
        row[0] = '\0';

        if (pos == POS_LEFT) {
            if (logoShown) {
                int fy = (y >= padT && y < padT + f->h) ? y - padT : -1;
                render_logo_row(row, sizeof(row), o, lg, f, fy, padL, padR,
                                g_use_color);
                if (y < nrows)
                    append(row, sizeof(row), "  ");
            }
            if (y < nrows) {
                char info[16384];
                render_info_row(info, sizeof(info), o, &rows[y], keyW,
                                logoColW, logoShown, g_use_color);
                append(row, sizeof(row), info);
            }
        } else { /* RIGHT */
            char info[16384];
            info[0] = '\0';
            if (y < nrows)
                render_info_row(info, sizeof(info), o, &rows[y], keyW,
                                logoColW, logoShown, g_use_color);
            append(row, sizeof(row), info);
            if (logoShown) {
                int w = (int)disp_width(row);
                for (int i = w; i < infoW; i++)
                    append(row, sizeof(row), " ");
                append(row, sizeof(row), "  ");
                int fy = (y >= padT && y < padT + f->h) ? y - padT : -1;
                char lr[8192];
                render_logo_row(lr, sizeof(lr), o, lg, f, fy, padL, padR,
                                g_use_color);
                append(row, sizeof(row), lr);
            }
        }

        if (!g_use_color)
            trim_trailing_spaces(row);
        fputs(row, out);
        fputc('\n', out);
    }
}

void display_static(FILE *out, const Options *o, const Logo *lg,
                    const Frame *f, const Row *rows, int nrows)
{
    display_frame(out, o, lg, f, rows, nrows, false);
}

void display_json(FILE *out, const Options *o, const Row *rows, int nrows)
{
    (void)o;
    bool first = true;
    fputs("[\n", out);
    for (int i = 0; i < nrows; i++) {
        const Row *r = &rows[i];
        if (r->kind == ROW_SEPARATOR || r->kind == ROW_BREAK)
            continue;
        char esc[ROW_VALUE_MAX * 2];
        json_escape(r->value, esc, sizeof(esc));
        fprintf(out, "%s  {\"type\": \"%s\", \"result\": {\"data\": "
                "\"%s\"}}", first ? "" : ",\n", r->key, esc);
        first = false;
    }
    fputs(first ? "]\n" : "\n]\n", out);
}
