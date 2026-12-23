/*
 * color.c - ANSI color parsing and formatting
 * SPDX-License-Identifier: GPL-2.0-only
 */
#include "dynfetch.h"

#include <ctype.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    const char *name;
    int code;
    ColorKind kind;
} NamedColor;

static const NamedColor kColors[] = {
    {"default",       -1, COLOR_DEFAULT},
    {"reset",         -1, COLOR_DEFAULT},

    {"black",         30, COLOR_STD},
    {"red",           31, COLOR_STD},
    {"green",         32, COLOR_STD},
    {"yellow",        33, COLOR_STD},
    {"blue",          34, COLOR_STD},
    {"magenta",       35, COLOR_STD},
    {"cyan",          36, COLOR_STD},
    {"white",         37, COLOR_STD},

    {"light_black",   90, COLOR_BRIGHT},
    {"light_red",     91, COLOR_BRIGHT},
    {"light_green",   92, COLOR_BRIGHT},
    {"light_yellow",  93, COLOR_BRIGHT},
    {"light_blue",    94, COLOR_BRIGHT},
    {"light_magenta", 95, COLOR_BRIGHT},
    {"light_cyan",    96, COLOR_BRIGHT},
    {"light_white",   97, COLOR_BRIGHT},

    {"bright_black",   90, COLOR_BRIGHT},
    {"bright_red",     91, COLOR_BRIGHT},
    {"bright_green",   92, COLOR_BRIGHT},
    {"bright_yellow",  93, COLOR_BRIGHT},
    {"bright_blue",    94, COLOR_BRIGHT},
    {"bright_magenta", 95, COLOR_BRIGHT},
    {"bright_cyan",    96, COLOR_BRIGHT},
    {"bright_white",   97, COLOR_BRIGHT},

    {"gray",          90, COLOR_BRIGHT},
    {"grey",          90, COLOR_BRIGHT},
    {"dark_gray",     90, COLOR_BRIGHT},
    {"dark_grey",     90, COLOR_BRIGHT},
};

bool color_parse(const char *text, Color *out)
{
    if (!text || !out)
        return false;

    memset(out, 0, sizeof(*out));
    snprintf(out->input, sizeof(out->input), "%s", text);

    char buf[64];
    snprintf(buf, sizeof(buf), "%s", text);
    str_trim(buf);
    if (!buf[0]) {
        out->kind = COLOR_DEFAULT;
        out->code = -1;
        return true;
    }

    /* hex: #rrggbb or 0xrrggbb */
    if (buf[0] == '#' || (buf[0] == '0' && (buf[1] == 'x' || buf[1] == 'X'))) {
        const char *hex = buf[0] == '#' ? buf + 1 : buf + 2;
        if (strlen(hex) == 6) {
            char *end = NULL;
            unsigned long v = strtoul(hex, &end, 16);
            if (end && *end == '\0') {
                out->kind = COLOR_RGB;
                out->rgb = (unsigned)v;
                return true;
            }
        }
        return false;
    }

    /* plain number: 0-255 */
    {
        char *end = NULL;
        long v = strtol(buf, &end, 10);
        if (end && *end == '\0' && end != buf && v >= 0 && v <= 255) {
            out->kind = COLOR_INDEX;
            out->code = (int)v;
            return true;
        }
    }

    for (size_t i = 0; i < sizeof(kColors) / sizeof(kColors[0]); i++) {
        if (strcasecmp(buf, kColors[i].name) == 0) {
            out->kind = kColors[i].kind;
            out->code = kColors[i].code;
            return true;
        }
    }

    return false;
}

void color_ansi(const Color *c, bool bright, char *out, size_t n)
{
    if (!c || !out || n == 0) {
        if (out && n)
            out[0] = '\0';
        return;
    }

    switch (c->kind) {
    case COLOR_DEFAULT:
        /* "bright" default color is rendered bold, like fastfetch does */
        snprintf(out, n, bright ? "\033[1m" : "\033[39m");
        break;
    case COLOR_STD:
        snprintf(out, n, "\033[%dm", bright ? c->code + 60 : c->code);
        break;
    case COLOR_BRIGHT:
        snprintf(out, n, "\033[%dm", c->code);
        break;
    case COLOR_INDEX:
        snprintf(out, n, "\033[38;5;%dm", c->code);
        break;
    case COLOR_RGB:
        snprintf(out, n, "\033[38;2;%u;%u;%um",
                 (c->rgb >> 16) & 0xFF, (c->rgb >> 8) & 0xFF, c->rgb & 0xFF);
        break;
    }
}

void color_reset(char *out, size_t n)
{
    snprintf(out, n, "\033[0m");
}

const char *color_help_text(void)
{
    return
        "Available colors:\n"
        "  default\n"
        "  black red green yellow blue magenta cyan white\n"
        "  light_black light_red light_green light_yellow\n"
        "  light_blue light_magenta light_cyan light_white\n"
        "  (aliases: gray, grey, bright_red, ...)\n"
        "  0-255            256-color palette index\n"
        "  #rrggbb          24-bit truecolor\n";
}
