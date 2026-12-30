/*
 * options.c - option table, CLI parsing, config files, help output
 * SPDX-License-Identifier: GPL-2.0-only
 */
#define _GNU_SOURCE
#include "dynfetch.h"

#include <ctype.h>
#include <dirent.h>
#include <stdarg.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

/* ------------------------------------------------------------------ */
/* option table                                                        */
/* ------------------------------------------------------------------ */

typedef enum {
    T_BOOL, T_INT, T_LONG, T_DOUBLE, T_STR, T_ENUM, T_COLOR,
    T_ACTION, T_SPECIAL
} OptType;

typedef struct {
    const char *name;
    char s;                 /* short option letter, 0 = none             */
    OptType t;
    size_t off;             /* offsetof() into Options for value types   */
    size_t sz;              /* size for T_STR                             */
    const char *enums;      /* "a|b|c" for T_ENUM                         */
    const char *arg;        /* argument placeholder, NULL for none        */
    const char *def;        /* default shown in help, NULL if none        */
    const char *desc;
    const char *remark;     /* extra note, NULL if none                   */
    char cat;               /* I nformative, C onfig, L ogo, D isplay,
                               V evelopment                               */
} OptDef;

#define OFF(f) offsetof(Options, f)

static const OptDef kOpts[] = {
/* Informative ------------------------------------------------------- */
{"help", 'h', T_ACTION, 0,0,NULL,"[topic]", NULL,
 "Show this help, or detailed help for <topic>", NULL, 'I'},
{"version", 'v', T_ACTION, 0,0,NULL,NULL, NULL,
 "Print version information", NULL, 'I'},
{"list-config-paths", 0, T_ACTION, 0,0,NULL,NULL, NULL,
 "List the config file search paths", NULL, 'I'},
{"list-data-paths", 0, T_ACTION, 0,0,NULL,NULL, NULL,
 "List the directories searched for animation files", NULL, 'I'},
{"list-logos", 0, T_ACTION, 0,0,NULL,NULL, NULL,
 "List available logo names", NULL, 'I'},
{"list-modules", 0, T_ACTION, 0,0,NULL,NULL, NULL,
 "List available structure modules", NULL, 'I'},
{"list-presets", 0, T_ACTION, 0,0,NULL,NULL, NULL,
 "List available config presets", NULL, 'I'},
{"list-features", 0, T_ACTION, 0,0,NULL,NULL, NULL,
 "List features dynfetch was built with", NULL, 'I'},
{"print-logos", 0, T_ACTION, 0,0,NULL,NULL, NULL,
 "Print all built-in logos", NULL, 'I'},
{"print-structure", 0, T_ACTION, 0,0,NULL,NULL, NULL,
 "Print the default structure", NULL, 'I'},
{"format", 0, T_ENUM, OFF(format),0,"default|json","<format>", "default",
 "Set the output format", NULL, 'I'},
{"json", 'j', T_BOOL, OFF(json),0,NULL,"[bool]", "false",
 "Shortcut for --format json", NULL, 'I'},
{"dynamic-interval", 0, T_LONG, OFF(dynamicInterval),0,NULL,"<ms>", "0",
 "Set the animation frame interval in milliseconds",
 "0 uses --fps; a positive value plays the animation at a fixed interval",
 'I'},
{"watch", 'w', T_SPECIAL, 0,0,NULL,"[sec]", "0",
 "Re-detect system info every <sec> seconds while animating",
 "Defaults to 1 second when no value is given", 'I'},

/* Config ------------------------------------------------------------ */
{"config", 'c', T_SPECIAL, 0,0,NULL,"<path>", NULL,
 "Specify the config file or preset to load",
 "Searched in the order shown by --list-config-paths. Use \"-\" to read "
 "from stdin, or \"none\" to disable config loading", 'C'},
{"gen-config", 0, T_SPECIAL, 0,0,NULL,"[path]", NULL,
 "Write the current configuration to <path> (or stdout)",
 "Non-interactive: writes the options dynfetch currently uses", 'C'},

/* Logo -------------------------------------------------------------- */
{"logo", 'l', T_SPECIAL, 0,0,NULL,"<logo>", NULL,
 "Set the logo source: a built-in name, an animation file, or \"none\"",
 "Use \"dynfetch --list-logos\" to see available names", 'L'},
{"logo-type", 0, T_ENUM, OFF(logoType),0,
 "auto|builtin|animation|file|file-raw|none","<type>", "auto",
 "Set the type of logo specified by --logo",
 "Image logo types (sixel, kitty, iterm, chafa, ...) are intentionally "
 "not supported - dynfetch renders animated ASCII only", 'L'},
{"logo-width", 0, T_INT, OFF(logoW),0,NULL,"<num>", "0",
 "Set the width of the logo in characters",
 "0 = natural size; for --logo cube it sets the animation canvas width",
 'L'},
{"logo-height", 0, T_INT, OFF(logoH),0,NULL,"<num>", "0",
 "Set the height of the logo in characters",
 "0 = natural size; for --logo cube it sets the animation canvas height",
 'L'},
{"logo-preserve-aspect-ratio", 0, T_SPECIAL, 0,0,NULL,"[bool]", "true",
 "Accepted for fastfetch compatibility",
 "Art is never scaled: frames are cropped or padded to "
 "--logo-width/--logo-height instead", 'L'},
{"logo-color-1-9", 0, T_SPECIAL, 0,0,NULL,"<color>", "1: light_black, "
 "2: light_white",
 "Set color <n> (1-9) used by the animation",
 "Levels of the logo are mapped to these colors; imported animations "
 "may define their own ramp", 'L'},
{"logo-padding", 0, T_SPECIAL, 0,0,NULL,"<num>", "0",
 "Set the padding on the left and right sides of the logo", NULL, 'L'},
{"logo-padding-left", 0, T_INT, OFF(logoPadL),0,NULL,"<num>", "0",
 "Set the left padding of the logo", NULL, 'L'},
{"logo-padding-right", 0, T_INT, OFF(logoPadR),0,NULL,"<num>", "0",
 "Set the right padding of the logo", NULL, 'L'},
{"logo-padding-top", 0, T_INT, OFF(logoPadT),0,NULL,"<num>", "0",
 "Set the top padding of the logo", NULL, 'L'},
{"logo-padding-bottom", 0, T_INT, OFF(logoPadB),0,NULL,"<num>", "0",
 "Set the bottom padding of the logo", NULL, 'L'},
{"logo-print-remaining", 0, T_BOOL, OFF(logoPrintRemaining),0,NULL,
 "[bool]", "true",
 "Print the remaining logo lines when the logo is taller than the "
 "module list", NULL, 'L'},
{"logo-position", 0, T_ENUM, OFF(logoPos),0,"auto|left|top|right",
 "<pos>", "auto",
 "Set the display position of the logo",
 "\"auto\" picks left when the terminal is wide enough, else top", 'L'},
{"logo-animation-frame", 0, T_INT, OFF(logoAnimFrame),0,NULL,"<num>", "0",
 "Render frame <num> of the animation as a still image and exit",
 "0 plays the animation; 1 or higher renders that frame as a still "
 "image (fastfetch compatible)", 'L'},
{"logo-spin-speed-per-round", 0, T_DOUBLE, OFF(spinSpeedPerRound),0,NULL,
 "<sec>", "6",
 "Set how many seconds one revolution of the cube takes",
 "Read from the clock, so a slow refresh turns further instead of "
 "slowing the logo down", 'L'},
{"logo-spin-speed-per-frame", 0, T_DOUBLE, OFF(spinSpeedPerFrame),0,NULL,
 "<deg>", "0",
 "Set the rotation of the cube in degrees per frame",
 "Used only when --logo-spin-speed-per-round is not given explicitly",
 'L'},
{"logo-spin-tilt", 0, T_DOUBLE, OFF(spinTilt),0,NULL,"<deg>", "30",
 "Set the camera tilt of the cube, in degrees", NULL, 'L'},
{"logo-spin-angle", 0, T_DOUBLE, OFF(spinAngle),0,NULL,"<deg>", "0",
 "Set the rotation of the first frame, in degrees",
 "360 is the same as 0", 'L'},
{"file", 0, T_SPECIAL, 0,0,NULL,"<path>", NULL,
 "Short for --logo-type file --logo <path>",
 "Loads an animation file - see \"dynfetch --help animation\"", 'L'},
{"file-raw", 0, T_SPECIAL, 0,0,NULL,"<path>", NULL,
 "Like --file, but directives in the file header are ignored", NULL, 'L'},
{"hide-logo", 0, T_SPECIAL, 0,0,NULL,"[bool]", "false",
 "Shortcut for --logo-type none", NULL, 'L'},
{"fps", 0, T_SPECIAL, 0,0,NULL,"<fps>", "15",
 "Set the animation frame rate",
 "0 renders a single still frame; --dynamic-interval overrides this",
 'L'},

/* Display ----------------------------------------------------------- */
{"structure", 's', T_SPECIAL, 0,0,NULL,"<keys>", NULL,
 "Set the structure of the fetch",
 "Colon or semicolon separated list of module keys; "
 "see \"dynfetch --list-modules\"", 'D'},
{"structure-disabled", 0, T_SPECIAL, 0,0,NULL,"<keys>", NULL,
 "Disable specific modules in the structure",
 "Colon or semicolon separated list of module keys", 'D'},
{"stat", 0, T_BOOL, OFF(stat),0,NULL,"[bool]", "false",
 "Show execution time (ms) of individual modules", NULL, 'D'},
{"pipe", 0, T_SPECIAL, 0,0,NULL,"[bool]", "auto",
 "Disable colors and animation",
 "Auto-detected from isatty(1); --pipe false forces colors when piping",
 'D'},
{"color", 0, T_SPECIAL, 0,0,NULL,"<colors>", NULL,
 "Set the logo colors (semicolon separated list)",
 "Alias for --logo-color-1 ... --logo-color-9", 'D'},
{"color-keys", 0, T_COLOR, OFF(colKeys),0,NULL,"<color>", "default",
 "Set the color of the keys",
 "See \"dynfetch --help colors\" for the list of available colors", 'D'},
{"color-title", 0, T_COLOR, OFF(colTitle),0,NULL,"<color>", "default",
 "Set the color of the title",
 "See \"dynfetch --help colors\" for the list of available colors", 'D'},
{"color-output", 0, T_COLOR, OFF(colOutput),0,NULL,"<color>", "default",
 "Set the color of module output",
 "See \"dynfetch --help colors\" for the list of available colors", 'D'},
{"color-separator", 0, T_COLOR, OFF(colSeparator),0,NULL,"<color>",
 "default",
 "Set the color of the key-value separator",
 "See \"dynfetch --help colors\" for the list of available colors", 'D'},
{"duration-abbreviation", 0, T_BOOL, OFF(durAbbrev),0,NULL,"[bool]",
 "false",
 "Abbreviate duration values (\"1h 2m\" instead of \"1 hour, 2 mins\")",
 NULL, 'D'},
{"duration-space-before-unit", 0, T_ENUM, OFF(durSpace),0,
 "default|always|never","<mode>", "default",
 "Specify whether to put a space before the unit in duration values",
 NULL, 'D'},
{"key-width", 0, T_INT, OFF(keyWidth),0,NULL,"<num>", "0",
 "Align the width of keys to <num> characters",
 "0 = auto (widest key in the structure)", 'D'},
{"key-padding-left", 0, T_INT, OFF(keyPadLeft),0,NULL,"<num>", "0",
 "Set the left padding of keys", NULL, 'D'},
{"key-type", 0, T_SPECIAL, 0,0,NULL,"<type>", "string",
 "Specify whether to show an icon before string keys",
 "Values: none | string | icon | both | both-0 ... both-4 "
 "(icons require a Nerd Font)", 'D'},
{"bright-color", 0, T_BOOL, OFF(brightColor),0,NULL,"[bool]", "true",
 "Print keys, title and logo in bright color", NULL, 'D'},
{"separator", 0, T_STR, OFF(separator),sizeof(((Options *)0)->separator),
 NULL,"<str>", "\": \"",
 "Set the separator between key and value", NULL, 'D'},
{"show-errors", 0, T_BOOL, OFF(showErrors),0,NULL,"[bool]", "false",
 "Print errors when they occur", NULL, 'D'},
{"disable-linewrap", 0, T_BOOL, OFF(disableLinewrap),0,NULL,"[bool]",
 "true",
 "Specify whether to disable line wrap during execution", NULL, 'D'},
{"hide-cursor", 0, T_BOOL, OFF(hideCursor),0,NULL,"[bool]", "true",
 "Specify whether to hide the cursor during execution",
 "dynfetch defaults to true because the logo animates; fastfetch "
 "defaults to false", 'D'},
{"percent-type", 0, T_INT, OFF(pctType),0,NULL,"<num>", "9",
 "Set the percentage output style",
 "1 = number, 2 = multi-color bar, 3 = both, 6 = bar only, "
 "9 = colored number, 10 = monochrome bar", 'D'},
{"percent-ndigits", 0, T_INT, OFF(pctNdigits),0,NULL,"<num>", "0",
 "Set the number of decimal places to use when formatting percentages",
 NULL, 'D'},
{"percent-color-green", 0, T_COLOR, OFF(pctGreen),0,NULL,"<color>",
 "green",
 "Set color used for the green state of percentage bars and numbers",
 NULL, 'D'},
{"percent-color-yellow", 0, T_COLOR, OFF(pctYellow),0,NULL,"<color>",
 "light_yellow",
 "Set color used for the yellow state of percentage bars and numbers",
 NULL, 'D'},
{"percent-color-red", 0, T_COLOR, OFF(pctRed),0,NULL,"<color>",
 "light_red",
 "Set color used for the red state of percentage bars and numbers",
 NULL, 'D'},
{"percent-space-before-unit", 0, T_ENUM, OFF(pctSpace),0,
 "default|always|never","<mode>", "default",
 "Specify whether to put a space before the percentage symbol", NULL, 'D'},
{"percent-width", 0, T_INT, OFF(pctWidth),0,NULL,"<num>", "0",
 "Set the width of the percentage number, in characters",
 "This option affects only percentage numbers, not bars", 'D'},
{"bar-char-elapsed", 0, T_STR, OFF(barCharElapsed),
 sizeof(((Options *)0)->barCharElapsed), NULL,"<str>", "■",
 "Set the character used for the elapsed part of percentage bars",
 NULL, 'D'},
{"bar-char-total", 0, T_STR, OFF(barCharTotal),
 sizeof(((Options *)0)->barCharTotal), NULL,"<str>", "-",
 "Set the character used for the total part of percentage bars",
 NULL, 'D'},
{"bar-border-left", 0, T_STR, OFF(barBorderL),
 sizeof(((Options *)0)->barBorderL), NULL,"<string>", "\"[ \"",
 "Set the string to use at the left border of percentage bars",
 NULL, 'D'},
{"bar-border-right", 0, T_STR, OFF(barBorderR),
 sizeof(((Options *)0)->barBorderR), NULL,"<string>", "\" ]\"",
 "Set the string to use at the right border of percentage bars",
 NULL, 'D'},
{"bar-color-elapsed", 0, T_COLOR, OFF(barElapsed),0,NULL,"<color>",
 "auto",
 "Set color used for the elapsed part of percentage bars",
 "By default this is auto-selected from "
 "percent-color-{green,yellow,red}", 'D'},
{"bar-color-total", 0, T_COLOR, OFF(barTotal),0,NULL,"<color>",
 "light_white",
 "Set color used for the total part of percentage bars", NULL, 'D'},
{"bar-color-border", 0, T_COLOR, OFF(barBorder),0,NULL,"<color>",
 "light_white",
 "Set color used for percentage bar borders", NULL, 'D'},
{"bar-width", 0, T_INT, OFF(barWidth),0,NULL,"<num>", "10",
 "Set the width of percentage bars in characters", NULL, 'D'},
{"no-buffer", 0, T_BOOL, OFF(noBuffer),0,NULL,"[bool]", "false",
 "Specify whether stdout buffering should be disabled", NULL, 'D'},
{"size-ndigits", 0, T_INT, OFF(sizeNdigits),0,NULL,"<num>", "2",
 "Set the number of decimal places to use when formatting sizes",
 NULL, 'D'},
{"size-binary-prefix", 0, T_ENUM, OFF(sizePrefix),0,"IEC|SI|JEDEC",
 "<prefix>", "IEC",
 "Set the binary prefix system to use when formatting sizes",
 "IEC: 1024 Bytes = 1 KiB, SI: 1000 Bytes = 1 kB, "
 "JEDEC: 1024 Bytes = 1 KB", 'D'},
{"size-max-prefix", 0, T_SPECIAL, 0,0,NULL,"<unit>", "YiB",
 "Set the largest binary prefix to use when formatting sizes",
 "B, kB/KiB, MB/MiB, GB/GiB, TB/TiB, PB/PiB, EB/EiB, ZB/ZiB, YB/YiB",
 'D'},
{"size-space-before-unit", 0, T_ENUM, OFF(sizeSpace),0,
 "default|always|never","<mode>", "default",
 "Specify whether to put a space before the unit in size values",
 NULL, 'D'},
{"freq-ndigits", 0, T_INT, OFF(freqNdigits),0,NULL,"<num>", "2",
 "Set the number of decimal places to use when formatting frequencies",
 NULL, 'D'},
{"freq-space-before-unit", 0, T_ENUM, OFF(freqSpace),0,
 "default|always|never","<mode>", "default",
 "Specify whether to put a space before the unit in frequency values",
 NULL, 'D'},
{"detect-version", 0, T_BOOL, OFF(detectVersion),0,NULL,"[bool]", "true",
 "Specify whether to detect and display versions for shell and others",
 NULL, 'D'},

/* Development ------------------------------------------------------- */
{"dump-frames", 0, T_SPECIAL, 0,0,NULL,"<dir>", NULL,
 "Write rendered animation frames as ANSI text files into <dir>",
 "Used by scripts/make-demo-gif.py to record the demo GIF", 'V'},
{"dump-count", 0, T_INT, OFF(dumpCount),0,NULL,"<num>", "60",
 "Set the number of frames written by --dump-frames", NULL, 'V'},
};

#define NOPTS ((int)(sizeof(kOpts) / sizeof(kOpts[0])))

static const struct { const char *in, *out; } kAliases[] = {
    {"keyscolor",     "colorkeys"},
    {"colorvalues",   "coloroutput"},
    {"valuescolor",   "coloroutput"},
    {"logoimport",    "file"},
    {"nologo",        "hidelogo"},
};

static const char *kCats[] = {NULL, "Informative", "Config", "Logo",
                              "Display", "Development"};
/* index: 0 unused, 1=I 2=C 3=L 4=D 5=V */

/* ------------------------------------------------------------------ */
/* lookup                                                              */
/* ------------------------------------------------------------------ */

static const OptDef *find_opt(const char *norm)
{
    for (int i = 0; i < NOPTS; i++) {
        char t[128];
        opt_normalize(kOpts[i].name, t, sizeof(t));
        if (strcmp(t, norm) == 0)
            return &kOpts[i];
    }
    return NULL;
}

static void canon_name(const char *raw, char *out, size_t n)
{
    char norm[128];
    opt_normalize(raw, norm, sizeof(norm));
    for (size_t i = 0; i < sizeof(kAliases) / sizeof(kAliases[0]); i++) {
        if (strcmp(norm, kAliases[i].in) == 0) {
            snprintf(out, n, "%s", kAliases[i].out);
            return;
        }
    }
    snprintf(out, n, "%s", raw);
}

static bool is_color_level(const char *norm, int *idx)
{
    if (strncmp(norm, "logocolor", 9) != 0)
        return false;
    if (!isdigit((unsigned char)norm[9]) || norm[10] != '\0')
        return false;
    int v = norm[9] - '0';
    if (v < 1 || v > 9)
        return false;
    *idx = v;
    return true;
}

static bool is_bool_word(const char *s, int *val)
{
    if (!s)
        return false;
    if (!strcasecmp(s, "true") || !strcasecmp(s, "1") ||
        !strcasecmp(s, "yes") || !strcasecmp(s, "on")) {
        *val = 1;
        return true;
    }
    if (!strcasecmp(s, "false") || !strcasecmp(s, "0") ||
        !strcasecmp(s, "no") || !strcasecmp(s, "off")) {
        *val = 0;
        return true;
    }
    return false;
}

/* does this option require a value on the command line? */
static bool needs_value(const char *norm)
{
    int dummy;
    if (is_color_level(norm, &dummy))
        return true;

    const OptDef *d = find_opt(norm);
    if (d) {
        switch (d->t) {
        case T_BOOL:
        case T_ACTION:
            return false;
        case T_SPECIAL:
            break; /* fall through to the list below */
        default:
            return true;
        }
    }

    static const char *required[] = {
        "structure", "structuredisabled", "logo", "file", "fileraw",
        "color", "dumpframes", "sizemaxprefix", "keytype", "fps", "config",
        "logopadding",
    };
    for (size_t i = 0; i < sizeof(required) / sizeof(required[0]); i++)
        if (strcmp(norm, required[i]) == 0)
            return true;
    return false;
}

/* options that optionally eat a following boolean word */
static bool is_bool_opt(const char *norm)
{
    const OptDef *d = find_opt(norm);
    if (d && d->t == T_BOOL)
        return true;
    return !strcmp(norm, "pipe") || !strcmp(norm, "hidelogo") ||
           !strcmp(norm, "logopreserveaspectratio");
}

/* options that optionally eat a following positional word */
static bool is_positional_opt(const char *norm)
{
    return !strcmp(norm, "help") || !strcmp(norm, "genconfig") ||
           !strcmp(norm, "watch");
}

/* ------------------------------------------------------------------ */
/* apply                                                               */
/* ------------------------------------------------------------------ */

static int opt_error(bool fromCli, const char *name, const char *fmt, ...)
{
    if (fromCli) {
        char msg[512];
        va_list ap;
        va_start(ap, fmt);
        vsnprintf(msg, sizeof(msg), fmt, ap);
        va_end(ap);
        fprintf(stderr, "dynfetch: --%s: %s\n", name, msg);
    }
    return -1;
}

/* split "a;b,c:d" into tokens (max 32) */
static int split_list(const char *s, char out[][128], int max)
{
    int n = 0;
    char buf[4096];
    snprintf(buf, sizeof(buf), "%s", s ? s : "");
    for (char *tok = strtok(buf, ";,:"); tok && n < max;
         tok = strtok(NULL, ";,:")) {
        str_trim(tok);
        if (tok[0])
            snprintf(out[n++], 128, "%s", tok);
    }
    return n;
}

static bool module_key_known(const char *key)
{
    return module_find(key) != NULL;
}

static int apply_structure(Options *o, const char *name, const char *value,
                           bool hasValue, bool fromCli, char *dst,
                           size_t dstn)
{
    (void)o;
    if (!hasValue || !value[0])
        return opt_error(fromCli, name, "requires a list of module keys");
    char keys[32][128];
    int n = split_list(value, keys, 32);
    if (n == 0)
        return opt_error(fromCli, name, "empty module list");
    for (int i = 0; i < n; i++) {
        if (!module_key_known(keys[i])) {
            if (fromCli)
                fprintf(stderr, "dynfetch: unknown module '%s' "
                        "(see dynfetch --list-modules)\n", keys[i]);
            return -1;
        }
    }
    snprintf(dst, dstn, "%s", value);
    return 0;
}

static void action_list_config_paths(void)
{
    const char *env = getenv("DYNFETCH_CONFIG");
    if (env && env[0])
        puts(env);
    const char *xdg = getenv("XDG_CONFIG_HOME");
    if (xdg && xdg[0])
        printf("%s/dynfetch/config.conf\n", xdg);
    else {
        const char *home = getenv("HOME");
        printf("%s/.config/dynfetch/config.conf\n",
               home ? home : "~");
    }
    puts("/etc/dynfetch/config.conf");
}

static void action_list_data_paths(void)
{
    char dirs[16][512];
    int n = logo_anim_dirs(dirs, 16);
    for (int i = 0; i < n; i++)
        puts(dirs[i]);
}

static void action_list_presets(void)
{
    const char *home = getenv("HOME");
    char base[512];
    const char *xdg = getenv("XDG_CONFIG_HOME");
    if (xdg && xdg[0])
        snprintf(base, sizeof(base), "%s/dynfetch/presets", xdg);
    else
        snprintf(base, sizeof(base), "%s/.config/dynfetch/presets",
                 home ? home : "");

    const char *dirs[4];
    char d1[512], d2[512];
    snprintf(d1, sizeof(d1), "%s", base);
    snprintf(d2, sizeof(d2), "/usr/local/share/dynfetch/presets");
    dirs[0] = d1;
    dirs[1] = "presets";
    dirs[2] = d2;
    dirs[3] = "/usr/share/dynfetch/presets";

    int found = 0;
    for (int i = 0; i < 4; i++) {
        DIR *dp = opendir(dirs[i]);
        if (!dp)
            continue;
        struct dirent *e;
        while ((e = readdir(dp))) {
            size_t l = strlen(e->d_name);
            if (l > 5 && strcmp(e->d_name + l - 5, ".conf") == 0) {
                char name[256];
                snprintf(name, sizeof(name), "%.*s", (int)(l - 5),
                         e->d_name);
                printf("%-20s %s/%s\n", name, dirs[i], e->d_name);
                found++;
            }
        }
        closedir(dp);
    }
    if (!found)
        puts("no presets found");
}

static void action_list_features(void)
{
    puts("animation");
    puts("logo-import");
    puts("json-output");
    puts("percentage-bars");
    puts("truecolor-logos");
    puts("presets");
    puts("stat");
    puts("watch");
    puts("nerd-font-key-icons");
    puts("gen-config");
    puts("pipe-mode");
    puts("frame-dump");
}

static void action_print_logos(const Options *o)
{
    Logo lg;
    if (!logo_load_builtin(&lg, "cube"))
        return;
    Frame f = {0};
    logo_render(&lg, o, 0, 0.0, &f);
    bool color = isatty(STDOUT_FILENO) && !getenv("NO_COLOR");
    printf("# cube\n");
    for (int y = 0; y < f.h; y++) {
        for (int x = 0; x < f.w; x++) {
            const Cell *c = &f.c[y * f.w + x];
            if (c->len == 0) {
                putchar(' ');
                continue;
            }
            if (color) {
                char ansi[40];
                logo_lvl_ansi(o, &lg, c->lvl, ansi, sizeof(ansi));
                fputs(ansi, stdout);
            }
            fwrite(c->b, 1, c->len, stdout);
            if (color)
                fputs("\033[0m", stdout);
        }
        putchar('\n');
    }
    free(f.c);
    logo_free(&lg);
}

int options_apply(Options *o, const char *rawName, const char *value,
                  bool hasValue, bool fromCli)
{
    char name[128];
    canon_name(rawName, name, sizeof(name));
    char norm[128];
    opt_normalize(name, norm, sizeof(norm));

    /* actions ------------------------------------------------------- */
    if (!strcmp(norm, "help")) {
        if (!fromCli)
            return -1;
        options_help(hasValue ? value : NULL);
        return 1;
    }
    if (!strcmp(norm, "version")) {
        if (!fromCli)
            return -1;
        printf("%s %s\n", DYNFETCH_NAME, DYNFETCH_VERSION);
        printf("animated ASCII system fetch for Linux, written in C\n");
        printf("https://github.com/BDadmehr0/dynfetch\n");
        return 1;
    }
    if (!strcmp(norm, "listconfigpaths")) {
        if (!fromCli) return -1;
        action_list_config_paths();
        return 1;
    }
    if (!strcmp(norm, "listdatapaths")) {
        if (!fromCli) return -1;
        action_list_data_paths();
        return 1;
    }
    if (!strcmp(norm, "listlogos")) {
        if (!fromCli) return -1;
        char names[64][64], paths[64][512];
        int n = logo_scan_names(names, paths, 64);
        for (int i = 0; i < n; i++)
            printf("%-16s %s\n", names[i], paths[i]);
        return 1;
    }
    if (!strcmp(norm, "listmodules")) {
        if (!fromCli) return -1;
        int n = module_count();
        for (int i = 0; i < n; i++) {
            const Module *m = module_at(i);
            printf("%-14s %s\n", m->key, m->desc);
        }
        return 1;
    }
    if (!strcmp(norm, "listpresets")) {
        if (!fromCli) return -1;
        action_list_presets();
        return 1;
    }
    if (!strcmp(norm, "listfeatures")) {
        if (!fromCli) return -1;
        action_list_features();
        return 1;
    }
    if (!strcmp(norm, "printlogos")) {
        if (!fromCli) return -1;
        action_print_logos(o);
        return 1;
    }
    if (!strcmp(norm, "printstructure")) {
        if (!fromCli) return -1;
        puts(options_default_structure());
        return 1;
    }

    /* specials ------------------------------------------------------ */
    if (!strcmp(norm, "config")) {
        /* already consumed during the config-loading pass */
        return 0;
    }
    if (!strcmp(norm, "genconfig")) {
        if (!fromCli)
            return opt_error(fromCli, name,
                             "not allowed inside config files");
        o->genConfig = true;
        if (hasValue)
            snprintf(o->genConfigPath, sizeof(o->genConfigPath), "%s",
                     value);
        return 0;
    }
    if (!strcmp(norm, "structure"))
        return apply_structure(o, name, value, hasValue, fromCli,
                               o->structure, sizeof(o->structure));
    if (!strcmp(norm, "structuredisabled"))
        return apply_structure(o, name, value, hasValue, fromCli,
                               o->structureDisabled,
                               sizeof(o->structureDisabled));
    if (!strcmp(norm, "logo")) {
        if (!hasValue || !value[0])
            return opt_error(fromCli, name,
                             "requires a logo name, a path, or \"none\"");
        if (!strcasecmp(value, "none")) {
            o->logoType = LT_NONE;
            o->logoTypeSet = true;
            o->logoName[0] = '\0';
        } else {
            snprintf(o->logoName, sizeof(o->logoName), "%s", value);
        }
        return 0;
    }
    if (!strcmp(norm, "color")) {
        if (!hasValue || !value[0])
            return opt_error(fromCli, name, "requires a color list");
        char list[16][128];
        int n = split_list(value, list, 16);
        if (n < 1 || n > 9)
            return opt_error(fromCli, name,
                             "expected 1-9 colors separated by ';'");
        for (int i = 0; i < n; i++) {
            if (!color_parse(list[i], &o->logoColor[i]))
                return opt_error(fromCli, name, "invalid color '%s'",
                                 list[i]);
            o->logoColorSet[i] = true;
        }
        return 0;
    }
    {
        int idx;
        if (is_color_level(norm, &idx)) {
            if (!hasValue || !value[0])
                return opt_error(fromCli, name, "requires a color");
            if (!color_parse(value, &o->logoColor[idx - 1]))
                return opt_error(fromCli, name, "invalid color '%s'",
                                 value);
            o->logoColorSet[idx - 1] = true;
            return 0;
        }
    }
    if (!strcmp(norm, "file") || !strcmp(norm, "fileraw")) {
        if (!hasValue || !value[0])
            return opt_error(fromCli, name,
                             "requires a path to an animation file");
        snprintf(o->importPath, sizeof(o->importPath), "%s", value);
        o->logoType = !strcmp(norm, "fileraw") ? LT_FILE_RAW : LT_FILE;
        o->logoTypeSet = true;
        return 0;
    }
    if (!strcmp(norm, "hidelogo")) {
        int b = 1;
        if (hasValue && !is_bool_word(value, &b))
            return opt_error(fromCli, name, "expected true or false");
        o->logoType = b ? LT_NONE : LT_AUTO;
        o->logoTypeSet = true;
        return 0;
    }
    if (!strcmp(norm, "logopreserveaspectratio")) {
        int b = 1;
        if (hasValue && !is_bool_word(value, &b))
            return opt_error(fromCli, name, "expected true or false");
        return 0; /* accepted, art is never scaled */
    }
    if (!strcmp(norm, "pipe")) {
        int b = 1;
        if (hasValue && !is_bool_word(value, &b))
            return opt_error(fromCli, name, "expected true or false");
        o->pipeMode = b ? 1 : 0;
        return 0;
    }
    if (!strcmp(norm, "watch")) {
        if (!hasValue) {
            o->watch = 1;
            return 0;
        }
        char *end = NULL;
        long v = strtol(value, &end, 10);
        if (!end || *end || end == value || v < 0)
            return opt_error(fromCli, name, "expected seconds >= 0");
        o->watch = v;
        return 0;
    }
    if (!strcmp(norm, "fps")) {
        if (!hasValue)
            return opt_error(fromCli, name, "requires a number");
        char *end = NULL;
        long v = strtol(value, &end, 10);
        if (!end || *end || end == value || v < 0 || v > 1000)
            return opt_error(fromCli, name, "expected 0-1000");
        o->fps = (int)v;
        o->fpsSet = true;
        return 0;
    }
    if (!strcmp(norm, "keytype")) {
        if (!hasValue)
            return opt_error(fromCli, name, "requires a type");
        struct { const char *n; KeyType t; int gap; } map[] = {
            {"none", KEY_NONE, 0},   {"string", KEY_STRING, 0},
            {"icon", KEY_ICON, 0},   {"both", KEY_BOTH, 1},
            {"both-0", KEY_BOTH, 0}, {"both-1", KEY_BOTH, 1},
            {"both-2", KEY_BOTH, 2}, {"both-3", KEY_BOTH, 3},
            {"both-4", KEY_BOTH, 4},
        };
        for (size_t i = 0; i < sizeof(map) / sizeof(map[0]); i++) {
            if (!strcasecmp(value, map[i].n)) {
                o->keyType = map[i].t;
                o->keyBothGap = map[i].gap;
                return 0;
            }
        }
        return opt_error(fromCli, name,
                         "expected none|string|icon|both|both-0..both-4");
    }
    if (!strcmp(norm, "sizemaxprefix")) {
        if (!hasValue)
            return opt_error(fromCli, name, "requires a unit");
        static const char *units[] = {"b", "kb", "kib", "mb", "mib", "gb",
                                     "gib", "tb", "tib", "pb", "pib",
                                     "eb", "eib", "zb", "zib", "yb",
                                     "yib"};
        int idxs[] = {0, 1, 1, 2, 2, 3, 3, 4, 4, 5, 5, 6, 6, 7, 7, 8, 8};
        char v[32];
        snprintf(v, sizeof(v), "%s", value);
        str_to_lower(v);
        for (size_t i = 0; i < sizeof(units) / sizeof(units[0]); i++) {
            if (!strcmp(v, units[i])) {
                o->sizeMaxPrefix = idxs[i];
                return 0;
            }
        }
        return opt_error(fromCli, name,
                         "expected B, kB/KiB, ... or YB/YiB");
    }
    if (!strcmp(norm, "dumpframes")) {
        if (!hasValue || !value[0])
            return opt_error(fromCli, name, "requires a directory path");
        snprintf(o->dumpDir, sizeof(o->dumpDir), "%s", value);
        return 0;
    }

    if (!strcmp(norm, "logopadding")) {
        if (!hasValue)
            return opt_error(fromCli, name, "requires a number");
        char *end = NULL;
        long v = strtol(value, &end, 10);
        if (!end || *end || end == value || v < 0)
            return opt_error(fromCli, name, "expected a number >= 0");
        o->logoPadL = o->logoPadR = (int)v;
        return 0;
    }

    /* table-driven value options ------------------------------------ */
    const OptDef *d = find_opt(norm);
    if (!d)
        return opt_error(fromCli, name, "unknown option (see dynfetch "
                         "--help)");

    switch (d->t) {
    case T_BOOL: {
        int b = 1;
        if (hasValue && !is_bool_word(value, &b))
            return opt_error(fromCli, name, "expected true or false");
        *(bool *)((char *)o + d->off) = b != 0;
        return 0;
    }
    case T_INT: {
        if (!hasValue)
            return opt_error(fromCli, name, "requires a number");
        char *end = NULL;
        long v = strtol(value, &end, 10);
        if (!end || *end || end == value)
            return opt_error(fromCli, name, "invalid number '%s'", value);
        *(int *)((char *)o + d->off) = (int)v;
        return 0;
    }
    case T_LONG: {
        if (!hasValue)
            return opt_error(fromCli, name, "requires a number");
        char *end = NULL;
        long v = strtol(value, &end, 10);
        if (!end || *end || end == value || v < 0)
            return opt_error(fromCli, name, "invalid number '%s'", value);
        *(long *)((char *)o + d->off) = v;
        return 0;
    }
    case T_DOUBLE: {
        if (!hasValue)
            return opt_error(fromCli, name, "requires a number");
        char *end = NULL;
        double v = strtod(value, &end);
        if (!end || *end || end == value)
            return opt_error(fromCli, name, "invalid number '%s'", value);
        *(double *)((char *)o + d->off) = v;
        return 0;
    }
    case T_STR: {
        if (!hasValue)
            return opt_error(fromCli, name, "requires a value");
        snprintf((char *)o + d->off, d->sz, "%s", value);
        return 0;
    }
    case T_ENUM: {
        if (!hasValue)
            return opt_error(fromCli, name, "requires a value");
        char enums[256];
        snprintf(enums, sizeof(enums), "%s", d->enums ? d->enums : "");
        int idx = 0, found = -1;
        for (char *tok = strtok(enums, "|"); tok;
             tok = strtok(NULL, "|"), idx++) {
            if (!strcasecmp(tok, value)) {
                found = idx;
                break;
            }
        }
        if (found < 0)
            return opt_error(fromCli, name, "expected one of: %s",
                             d->enums);
        if (!strcmp(d->name, "logo-type") && found == 5)
            found = LT_BUILTIN; /* "animation" alias */
        *(int *)((char *)o + d->off) = found;
        return 0;
    }
    case T_COLOR: {
        if (!hasValue)
            return opt_error(fromCli, name, "requires a color");
        if (!color_parse(value, (Color *)((char *)o + d->off)))
            return opt_error(fromCli, name, "invalid color '%s' "
                             "(see dynfetch --help colors)", value);
        return 0;
    }
    case T_ACTION:
    case T_SPECIAL:
        break;
    }

    return opt_error(fromCli, name, "internal: unhandled option");
}

/* ------------------------------------------------------------------ */
/* config files                                                        */
/* ------------------------------------------------------------------ */

static void strip_config_comment(char *s)
{
    char quote = 0;
    for (size_t i = 0; s[i]; i++) {
        char c = s[i];
        if (quote) {
            if (c == quote)
                quote = 0;
        } else if (c == '"' || c == '\'') {
            quote = c;
        } else if (c == '#' && (i == 0 || isspace((unsigned char)s[i - 1]))) {
            s[i] = '\0';
            return;
        }
    }
}

static void unquote(char *s)
{
    size_t l = strlen(s);
    if (l >= 2 && ((s[0] == '"' && s[l - 1] == '"') ||
                   (s[0] == '\'' && s[l - 1] == '\''))) {
        memmove(s, s + 1, l - 2);
        s[l - 2] = '\0';
    }
}

int options_load_config(Options *o, const char *path, bool fromCli)
{
    FILE *fp;
    bool isStdin = !strcmp(path, "-");
    if (isStdin) {
        fp = stdin;
    } else {
        fp = fopen(path, "r");
        if (!fp) {
            if (fromCli)
                fprintf(stderr, "dynfetch: cannot open config file "
                        "'%s'\n", path);
            return fromCli ? -1 : 0;
        }
    }

    char *line = NULL;
    size_t cap = 0;
    ssize_t len;
    int lineno = 0, rc = 0;

    while ((len = getline(&line, &cap, fp)) > 0) {
        lineno++;
        while (len > 0 && (line[len - 1] == '\n' || line[len - 1] == '\r'))
            line[--len] = '\0';

        strip_config_comment(line);
        str_trim(line);
        if (!line[0])
            continue;

        /* key */
        char key[128];
        size_t ki = 0;
        size_t i = 0;
        for (; line[i] && !isspace((unsigned char)line[i]) && line[i] != '='
               && ki + 1 < sizeof(key); i++)
            key[ki++] = line[i];
        key[ki] = '\0';
        while (line[i] && (isspace((unsigned char)line[i]) || line[i] == '='))
            i++;

        char *val = line + i;
        str_trim(val);
        bool quoted = val[0] == '"' || val[0] == '\'';
        unquote(val);
        bool hasValue = val[0] != '\0' || quoted;

        int r = options_apply(o, key, val, hasValue, false);
        if (r != 0) {
            fprintf(stderr, "dynfetch: %s:%d: invalid entry '%s'\n",
                    isStdin ? "<stdin>" : path, lineno, key);
            rc = -1;
            if (fromCli)
                break;
        }
    }

    free(line);
    if (!isStdin)
        fclose(fp);

    /* config file problems are fatal only for explicit -c */
    if (fromCli && rc < 0)
        return -1;
    return 0;
}

int options_load_default_config(Options *o)
{
    const char *env = getenv("DYNFETCH_CONFIG");
    if (env && env[0] && path_exists(env))
        return options_load_config(o, env, false);

    char p[512];
    const char *xdg = getenv("XDG_CONFIG_HOME");
    if (xdg && xdg[0])
        snprintf(p, sizeof(p), "%s/dynfetch/config.conf", xdg);
    else {
        const char *home = getenv("HOME");
        snprintf(p, sizeof(p), "%s/.config/dynfetch/config.conf",
                 home ? home : "");
    }
    if (p[0] && path_exists(p))
        return options_load_config(o, p, false);

    if (path_exists("/etc/dynfetch/config.conf"))
        return options_load_config(o, "/etc/dynfetch/config.conf", false);

    return 0;
}

/* ------------------------------------------------------------------ */
/* command line scan                                                   */
/* ------------------------------------------------------------------ */

typedef struct {
    char name[160];
    char value[1024];
    bool hasValue;
} ArgItem;

static int cli_scan(int argc, char **argv, ArgItem **outItems, int *outN)
{
    ArgItem *items = calloc((size_t)argc + 1, sizeof(ArgItem));
    if (!items)
        return -1;
    int n = 0;
    int i = 1;
    int rc = 0;

    while (i < argc && rc == 0) {
        const char *t = argv[i];
        if (t[0] != '-' || t[1] == '\0') {
            fprintf(stderr, "dynfetch: unexpected argument '%s'\n", t);
            rc = -1;
            break;
        }

        char raw[128];
        const char *value = NULL;
        bool hasValue = false;

        if (t[1] == '-') {
            const char *p = t + 2;
            const char *eq = strchr(p, '=');
            if (eq) {
                size_t l = (size_t)(eq - p);
                if (l >= sizeof(raw))
                    l = sizeof(raw) - 1;
                memcpy(raw, p, l);
                raw[l] = '\0';
                value = eq + 1;
                hasValue = true;
            } else {
                snprintf(raw, sizeof(raw), "%s", p);
            }
        } else {
            char letter = t[1];
            const OptDef *d = NULL;
            for (int k = 0; k < NOPTS; k++)
                if (kOpts[k].s == letter) {
                    d = &kOpts[k];
                    break;
                }
            if (!d) {
                fprintf(stderr, "dynfetch: unknown option '-%c'\n",
                        letter);
                rc = -1;
                break;
            }
            snprintf(raw, sizeof(raw), "%s", d->name);
            if (t[2] == '=') {
                value = t + 3;
                hasValue = true;
            } else if (t[2]) {
                value = t + 2;
                hasValue = true;
            }
        }

        char name[128];
        canon_name(raw, name, sizeof(name));
        char norm[128];
        opt_normalize(name, norm, sizeof(norm));

        int colorIdx;
        if (!find_opt(norm) && !is_color_level(norm, &colorIdx)) {
            fprintf(stderr, "dynfetch: unknown option '--%s' "
                    "(see dynfetch --help)\n", name);
            rc = -1;
            break;
        }

        if (!hasValue) {
            if (needs_value(norm)) {
                if (i + 1 >= argc) {
                    fprintf(stderr, "dynfetch: option '--%s' requires "
                            "a value\n", name);
                    rc = -1;
                    break;
                }
                value = argv[++i];
                hasValue = true;
            } else if (is_positional_opt(norm)) {
                if (i + 1 < argc && argv[i + 1][0] != '-')
                    value = argv[++i], hasValue = true;
            } else if (is_bool_opt(norm)) {
                int b;
                if (i + 1 < argc && is_bool_word(argv[i + 1], &b))
                    value = argv[++i], hasValue = true;
            }
        }

        snprintf(items[n].name, sizeof(items[n].name), "%s", name);
        items[n].value[0] = '\0';
        if (hasValue)
            snprintf(items[n].value, sizeof(items[n].value), "%s",
                     value ? value : "");
        items[n].hasValue = hasValue;
        n++;
        i++;
    }

    if (rc != 0) {
        free(items);
        return -1;
    }
    *outItems = items;
    *outN = n;
    return 0;
}

/* Resolve a --config argument: a path, "-", or a preset name looked up
 * in the preset directories. */
static void resolve_config_arg(const char *v, char *out, size_t n)
{
    if (!strcmp(v, "-") || strchr(v, '/') || v[0] == '.') {
        snprintf(out, n, "%.511s", v);
        return;
    }

    const char *home = getenv("HOME");
    const char *xdg = getenv("XDG_CONFIG_HOME");
    char d0[512];
    if (xdg && xdg[0])
        snprintf(d0, sizeof(d0), "%s/dynfetch/presets", xdg);
    else
        snprintf(d0, sizeof(d0), "%s/.config/dynfetch/presets",
                 home ? home : "");

    const char *dirs[5] = {d0, "presets",
                           "/usr/local/share/dynfetch/presets",
                           "/usr/share/dynfetch/presets", NULL};
    for (int i = 0; dirs[i]; i++) {
        char p[2048];
        snprintf(p, sizeof(p), "%.511s/%.1023s", dirs[i], v);
        if (path_exists(p)) {
            snprintf(out, n, "%.511s", p);
            return;
        }
        snprintf(p, sizeof(p), "%.511s/%.1023s.conf", dirs[i], v);
        if (path_exists(p)) {
            snprintf(out, n, "%.511s", p);
            return;
        }
    }
    snprintf(out, n, "%.511s", v);
}

int options_parse_cli(Options *o, int argc, char **argv)
{
    ArgItem *items = NULL;
    int n = 0;
    if (cli_scan(argc, argv, &items, &n) < 0)
        return -1;

    /* locate the config option (last one wins) */
    int cfgIdx = -1;
    for (int i = 0; i < n; i++) {
        char norm[128];
        opt_normalize(items[i].name, norm, sizeof(norm));
        if (!strcmp(norm, "config"))
            cfgIdx = i;
    }

    int rc = 0;
    if (cfgIdx >= 0) {
        const char *v = items[cfgIdx].value;
        if (!items[cfgIdx].hasValue) {
            fprintf(stderr, "dynfetch: option '--config' requires a "
                    "path, \"-\", or \"none\"\n");
            rc = -1;
        } else if (!strcmp(v, "none")) {
            o->configDisabled = true;
        } else {
            char resolved[512];
            resolve_config_arg(v, resolved, sizeof(resolved));
            rc = options_load_config(o, resolved, true);
        }
    } else if (!o->configDisabled) {
        options_load_default_config(o);
    }

    if (rc == 0) {
        for (int i = 0; i < n; i++) {
            char norm[128];
            opt_normalize(items[i].name, norm, sizeof(norm));
            if (!strcmp(norm, "config"))
                continue; /* already handled */
            int r = options_apply(o, items[i].name,
                                  items[i].hasValue ? items[i].value : NULL,
                                  items[i].hasValue, true);
            if (r < 0) {
                rc = -1;
                break;
            }
            if (r > 0) {
                free(items);
                return 1; /* action handled, exit successfully */
            }
        }
    }

    free(items);
    if (rc < 0)
        return -1;
    return options_validate(o);
}

/* ------------------------------------------------------------------ */

const char *options_default_structure(void)
{
    return "title:separator:os:host:kernel:uptime:packages:shell:display:"
           "de:wm:terminal:cpu:gpu:memory:swap:disk:battery:locale:"
           "initsystem:break";
}

int options_validate(Options *o)
{
    char keys[64][128];
    int n = split_list(o->structure, keys, 64);
    for (int i = 0; i < n; i++) {
        if (!module_key_known(keys[i])) {
            fprintf(stderr, "dynfetch: unknown module '%s' in structure "
                    "(see dynfetch --list-modules)\n", keys[i]);
            return -1;
        }
    }
    n = split_list(o->structureDisabled, keys, 64);
    for (int i = 0; i < n; i++) {
        if (!module_key_known(keys[i])) {
            fprintf(stderr, "dynfetch: unknown module '%s' in "
                    "structure-disabled (see dynfetch --list-modules)\n",
                    keys[i]);
            return -1;
        }
    }
    if (o->logoAnimFrame < 0)
        o->logoAnimFrame = 0;
    if (o->fps < 0)
        o->fps = 0;
    return 0;
}

/* ------------------------------------------------------------------ */
/* defaults & gen-config                                               */
/* ------------------------------------------------------------------ */

static void set_color(Color *c, const char *text)
{
    color_parse(text, c);
}

void options_init(Options *o)
{
    memset(o, 0, sizeof(*o));

    o->pipeMode = -1;
    o->detectVersion = true;
    o->disableLinewrap = true;
    o->hideCursor = true;
    o->brightColor = true;
    o->fps = 15;
    o->dumpCount = 60;

    snprintf(o->structure, sizeof(o->structure), "%s",
             options_default_structure());

    o->logoType = LT_AUTO;
    set_color(&o->logoColor[0], "light_black");
    set_color(&o->logoColor[1], "light_white");
    for (int i = 2; i < 9; i++)
        set_color(&o->logoColor[i], "light_white");
    o->logoPrintRemaining = true;
    o->spinSpeedPerRound = 6.0;
    o->spinTilt = 30.0;

    set_color(&o->colKeys, "default");
    set_color(&o->colTitle, "default");
    set_color(&o->colOutput, "default");
    set_color(&o->colSeparator, "default");
    snprintf(o->separator, sizeof(o->separator), ": ");

    o->pctType = 9;
    set_color(&o->pctGreen, "green");
    set_color(&o->pctYellow, "light_yellow");
    set_color(&o->pctRed, "light_red");
    snprintf(o->barCharElapsed, sizeof(o->barCharElapsed), "\xe2\x96\xa0");
    snprintf(o->barCharTotal, sizeof(o->barCharTotal), "-");
    snprintf(o->barBorderL, sizeof(o->barBorderL), "[ ");
    snprintf(o->barBorderR, sizeof(o->barBorderR), " ]");
    /* barElapsed.input stays empty = auto */
    set_color(&o->barTotal, "light_white");
    set_color(&o->barBorder, "light_white");
    o->barWidth = 10;

    o->sizeNdigits = 2;
    o->sizePrefix = PREFIX_IEC;
    o->sizeMaxPrefix = 8;
    o->freqNdigits = 2;
    o->keyBothGap = 1;
}

void options_gen_config(const Options *o, const char *path)
{
    FILE *fp = stdout;
    bool closeFp = false;
    if (path && path[0] && strcmp(path, "-")) {
        fp = fopen(path, "w");
        if (!fp) {
            fprintf(stderr, "dynfetch: cannot write '%s'\n", path);
            exit(1);
        }
        closeFp = true;
    }

    fprintf(fp, "# dynfetch configuration\n");
    fprintf(fp, "# %s %s - https://github.com/BDadmehr0/dynfetch\n",
            DYNFETCH_NAME, DYNFETCH_VERSION);
    fprintf(fp, "#\n# Format: <option-name> <value>\n");
    fprintf(fp, "# Option names are the same as the CLI flags without "
            "\"--\" (colorKeys == --color-keys).\n");
    fprintf(fp, "# Quote values that contain spaces:  separator \": \"\n");
    fprintf(fp, "# Hex colors must be quoted:          colorOutput "
            "\"#ff8800\"\n\n");

    fprintf(fp, "# --- logo -------------------------------------------------");
    fprintf(fp, "\n%-26s %s\n", "logo",
            o->logoName[0] ? o->logoName : "cube");
    fprintf(fp, "%-26s %s\n", "logoType",
            o->logoType == LT_NONE ? "none" :
            o->logoType == LT_FILE ? "file" :
            o->logoType == LT_FILE_RAW ? "file-raw" : "builtin");
    if (o->logoW > 0)
        fprintf(fp, "%-26s %d\n", "logoWidth", o->logoW);
    if (o->logoH > 0)
        fprintf(fp, "%-26s %d\n", "logoHeight", o->logoH);
    fprintf(fp, "%-26s %s\n", "logoPosition",
            o->logoPos == POS_LEFT ? "left" :
            o->logoPos == POS_TOP ? "top" :
            o->logoPos == POS_RIGHT ? "right" : "auto");
    fprintf(fp, "%-26s %s\n", "logoPrintRemaining",
            o->logoPrintRemaining ? "true" : "false");
    fprintf(fp, "%-26s %.2f\n", "logoSpinSpeedPerRound",
            o->spinSpeedPerRound);
    fprintf(fp, "%-26s %.2f\n", "logoSpinTilt", o->spinTilt);
    for (int i = 0; i < 9; i++) {
        if (o->logoColorSet[i]) {
            char key[32];
            snprintf(key, sizeof(key), "logoColor%d", i + 1);
            fprintf(fp, "%-26s %s\n", key, o->logoColor[i].input);
        }
    }

    fprintf(fp, "\n# --- animation --------------------------------------------");
    fprintf(fp, "\n%-26s %d\n", "fps", o->fps);
    if (o->dynamicInterval > 0)
        fprintf(fp, "%-26s %ld\n", "dynamicInterval", o->dynamicInterval);
    if (o->watch > 0)
        fprintf(fp, "%-26s %ld\n", "watch", o->watch);

    fprintf(fp, "\n# --- structure -------------------------------------------");
    fprintf(fp, "\n%-26s %s\n", "structure", o->structure);
    if (o->structureDisabled[0])
        fprintf(fp, "%-26s %s\n", "structureDisabled",
                o->structureDisabled);

    fprintf(fp, "\n# --- colors ----------------------------------------------");
    fprintf(fp, "\n%-26s %s\n", "colorKeys", o->colKeys.input);
    fprintf(fp, "%-26s %s\n", "colorTitle", o->colTitle.input);
    fprintf(fp, "%-26s %s\n", "colorOutput", o->colOutput.input);
    fprintf(fp, "%-26s %s\n", "colorSeparator", o->colSeparator.input);
    fprintf(fp, "%-26s \"%s\"\n", "separator", o->separator);
    fprintf(fp, "%-26s %s\n", "brightColor",
            o->brightColor ? "true" : "false");

    fprintf(fp, "\n# --- keys -------------------------------------------------");
    fprintf(fp, "\n%-26s %d\n", "keyWidth", o->keyWidth);
    fprintf(fp, "%-26s %d\n", "keyPaddingLeft", o->keyPadLeft);
    fprintf(fp, "%-26s %s\n", "keyType",
            o->keyType == KEY_NONE ? "none" :
            o->keyType == KEY_ICON ? "icon" :
            o->keyType == KEY_BOTH ? "both" : "string");

    fprintf(fp, "\n# --- formatting ------------------------------------------");
    fprintf(fp, "\n%-26s %d\n", "percentType", o->pctType);
    fprintf(fp, "%-26s %d\n", "percentNdigits", o->pctNdigits);
    fprintf(fp, "%-26s %d\n", "barWidth", o->barWidth);
    fprintf(fp, "%-26s %d\n", "sizeNdigits", o->sizeNdigits);
    fprintf(fp, "%-26s %s\n", "sizeBinaryPrefix",
            o->sizePrefix == PREFIX_SI ? "SI" :
            o->sizePrefix == PREFIX_JEDEC ? "JEDEC" : "IEC");
    fprintf(fp, "%-26s %s\n", "durationAbbreviation",
            o->durAbbrev ? "true" : "false");

    fprintf(fp, "\n# --- behaviour -------------------------------------------");
    fprintf(fp, "\n%-26s %s\n", "hideCursor",
            o->hideCursor ? "true" : "false");
    fprintf(fp, "%-26s %s\n", "disableLinewrap",
            o->disableLinewrap ? "true" : "false");
    fprintf(fp, "%-26s %s\n", "showErrors",
            o->showErrors ? "true" : "false");
    fprintf(fp, "%-26s %s\n", "stat", o->stat ? "true" : "false");
    fprintf(fp, "%-26s %s\n", "detectVersion",
            o->detectVersion ? "true" : "false");
    if (o->pipeMode >= 0)
        fprintf(fp, "%-26s %s\n", "pipe", o->pipeMode ? "true" : "false");

    if (closeFp)
        fclose(fp);
}

/* ------------------------------------------------------------------ */
/* help                                                                */
/* ------------------------------------------------------------------ */

static void print_opt_line(const OptDef *d, FILE *f, int width)
{
    char left[160];
    if (d->s)
        snprintf(left, sizeof(left), "-%c, --%s%s%s", d->s, d->name,
                 d->arg ? " " : "", d->arg ? d->arg : "");
    else
        snprintf(left, sizeof(left), "--%s%s%s", d->name,
                 d->arg ? " " : "", d->arg ? d->arg : "");
    fprintf(f, "  %-*s %s\n", width, left, d->desc);
}

static void print_category(char cat, FILE *f)
{
    fprintf(f, "%s:\n", kCats[(int)(strchr("ICLDV", cat) - "ICLDV") + 1]);
    int width = 34;
    for (int i = 0; i < NOPTS; i++)
        if (kOpts[i].cat == cat)
            print_opt_line(&kOpts[i], f, width);
    fputc('\n', f);
}

static void print_detail_fixed(const OptDef *d)
{
    printf("dynfetch --%s", d->name);
    if (d->arg)
        printf(" %s", d->arg);
    if (d->s)
        printf("   (short: -%c)", d->s);
    printf("\n\n  %s\n", d->desc);
    if (d->remark)
        printf("\n  %s\n", d->remark);
    if (d->enums) {
        printf("\n  Values: ");
        char buf[256];
        snprintf(buf, sizeof(buf), "%s", d->enums);
        char *save = NULL;
        for (char *t = strtok_r(buf, "|", &save); t;
             t = strtok_r(NULL, "|", &save))
            printf("%s%s", t, save && *save ? " | " : "");
    }
    if (d->def)
        printf("\n  Default: %s\n", d->def);
    printf("\nCategory: %s\n",
           kCats[(int)(strchr("ICLDV", d->cat) - "ICLDV") + 1]);
}

static void print_modules_help(void)
{
    puts("Available structure modules (use with --structure):");
    puts("");
    int n = module_count();
    for (int i = 0; i < n; i++) {
        const Module *m = module_at(i);
        printf("  %-14s %s\n", m->key, m->desc);
    }
    puts("");
    puts("Example:");
    puts("  dynfetch -s title:separator:os:host:kernel:cpu:memory:disk:break");
    puts("");
    printf("Default structure:\n  %s\n", options_default_structure());
}

static void print_animation_help(void)
{
    puts("dynfetch animation files (import template)");
    puts("===========================================");
    puts("");
    puts("dynfetch only renders animated ASCII art - there is no static");
    puts("logo and no image support. Any animation is a plain text file");
    puts("with frames separated by a line containing only \"---\".");
    puts("");
    puts("File: animations/template.anim   (copy it to get started)");
    puts("");
    puts("Layout:");
    puts("");
    puts("  # dynfetch animation");
    puts("  # name: my-animation   (optional)");
    puts("  # fps: 20              (optional, default: --fps)");
    puts("  # ramp: \" .:-=+*#%@\"   (optional: char -> color level)");
    puts("  # colors: 90;97;...    (optional: level -> color)");
    puts("  ---");
    puts("  frame 1 ...");
    puts("  ---");
    puts("  frame 2 ...");
    puts("");
    puts("Rules:");
    puts("  * Lines starting with \"#\" before the first \"---\" are");
    puts("    directives/comments; inside frames \"#\" is normal art.");
    puts("  * Frames may have different sizes; they are padded.");
    puts("  * The first non-blank line of the file must start with \"#\"");
    puts("    for directives to be parsed (otherwise the whole file is");
    puts("    treated as raw frames).");
    puts("  * Use --file-raw / --logo-type file-raw to ignore directives.");
    puts("");
    puts("Usage:");
    puts("  dynfetch --file my.anim");
    puts("  dynfetch --logo-import my.anim --logo-type file");
    puts("  dynfetch --logo my-anim-name        (searches data paths)");
    puts("");
    puts("Search paths for named logos: dynfetch --list-data-paths");
    puts("Full documentation: README.md section \"Animation format\"");
}

static void print_config_help(void)
{
    puts("dynfetch configuration");
    puts("======================");
    puts("");
    puts("Search order (first found is loaded automatically):");
    action_list_config_paths();
    puts("");
    puts("Format: one option per line, same names as the CLI flags");
    puts("without \"--\" (colorKeys == --color-keys):");
    puts("");
    puts("  # comment");
    puts("  logo              cube");
    puts("  fps               20");
    puts("  structure         title:separator:os:host:kernel:cpu:memory:disk:break");
    puts("  colorKeys         cyan");
    puts("  separator         \": \"");
    puts("  colorOutput       \"#ff8800\"");
    puts("");
    puts("Quote values that contain spaces or start with \"#\".");
    puts("");
    puts("Commands:");
    puts("  dynfetch --config <path|preset|->   load a config explicitly");
    puts("  dynfetch --config none              skip config loading");
    puts("  dynfetch --gen-config [path]        write current settings");
    puts("  dynfetch --list-presets             list bundled presets");
}

static void md_escape(const char *s, char *out, size_t n)
{
    size_t j = 0;
    for (size_t i = 0; s && s[i] && j + 2 < n; i++) {
        if (s[i] == '|')
            out[j++] = '\\';
        out[j++] = s[i];
    }
    out[j] = '\0';
}

static void print_markdown(void)
{
    static const char cats[] = {'I', 'C', 'L', 'D', 'V'};
    for (size_t c = 0; c < sizeof(cats); c++) {
        printf("### %s\n\n", kCats[c + 1]);
        printf("| Option | Argument | Default | Description |\n");
        printf("|:--|:--|:--|:--|\n");
        for (int i = 0; i < NOPTS; i++) {
            const OptDef *d = &kOpts[i];
            if (d->cat != cats[c])
                continue;
            char desc[768], arg[64], def[128];
            md_escape(d->desc, desc, sizeof(desc));
            if (d->remark) {
                char rem[512];
                md_escape(d->remark, rem, sizeof(rem));
                size_t l = strlen(desc);
                snprintf(desc + l, sizeof(desc) - l, "<br/>_%s_", rem);
            }
            if (d->arg) {
                snprintf(arg, sizeof(arg), "`%s`", d->arg);
            } else {
                snprintf(arg, sizeof(arg), "—");
            }
            if (d->def) {
                char tmp[96];
                md_escape(d->def, tmp, sizeof(tmp));
                snprintf(def, sizeof(def), "`%s`", tmp);
            } else {
                snprintf(def, sizeof(def), "—");
            }
            printf("| `--%s` | %s | %s | %s |\n", d->name, arg, def, desc);
        }
        putchar('\n');
    }
}

static void print_main_help(void)
{
    printf("%s %s - animated ASCII system fetch for Linux\n\n",
           DYNFETCH_NAME, DYNFETCH_VERSION);
    puts("Usage: dynfetch [options]");
    puts("");
    puts("dynfetch is a fastfetch/neofetch-like system information tool");
    puts("written in C. Instead of a static logo or an image it renders an");
    puts("animated ASCII logo next to the usual key/value info list, and it");
    puts("ships with a fastfetch-compatible option set, config files and");
    puts("presets.");
    puts("");
    puts("Examples:");
    puts("  dynfetch                          animate the default cube logo");
    puts("  dynfetch --logo-type none         info only, no logo");
    puts("  dynfetch --pipe                   one static frame, no colors");
    puts("  dynfetch --json                   system info as JSON");
    puts("  dynfetch --file my.anim           play your own animation");
    puts("  dynfetch -s title:os:cpu:memory   custom module structure");
    puts("  dynfetch --gen-config             write current settings as config");
    puts("");
    print_category('I', stdout);
    print_category('C', stdout);
    print_category('L', stdout);
    print_category('D', stdout);
    print_category('V', stdout);
    puts("Help topics:");
    puts("  dynfetch --help <option>    detailed help for one option");
    puts("  dynfetch --help logo        all logo options");
    puts("  dynfetch --help display     all display options");
    puts("  dynfetch --help animation   animation file format (import)");
    puts("  dynfetch --help config      config file format");
    puts("  dynfetch --help colors      available color names");
    puts("  dynfetch --help modules     available structure modules");
    puts("  dynfetch --help markdown    full option table as Markdown");
    puts("");
    puts("Docs: https://github.com/BDadmehr0/dynfetch#readme");
}

void options_help(const char *topic)
{
    if (!topic || !topic[0]) {
        print_main_help();
        return;
    }

    char norm[128];
    opt_normalize(topic, norm, sizeof(norm));

    if (!strcmp(norm, "color") || !strcmp(norm, "colors")) {
        fputs(color_help_text(), stdout);
        return;
    }
    if (!strcmp(norm, "animation") || !strcmp(norm, "logoformat") ||
        !strcmp(norm, "import")) {
        print_animation_help();
        return;
    }
    if (!strcmp(norm, "config")) {
        print_config_help();
        return;
    }
    if (!strcmp(norm, "modules") || !strcmp(norm, "structure")) {
        print_modules_help();
        return;
    }
    if (!strcmp(norm, "markdown")) {
        print_markdown();
        return;
    }
    if (!strcmp(norm, "informative") || !strcmp(norm, "configcat") ||
        !strcmp(norm, "logo") || !strcmp(norm, "display") ||
        !strcmp(norm, "development")) {
        char c = !strcmp(norm, "informative") ? 'I' :
                 !strcmp(norm, "configcat") ? 'C' :
                 !strcmp(norm, "logo") ? 'L' :
                 !strcmp(norm, "display") ? 'D' : 'V';
        print_category(c, stdout);
        return;
    }

    const OptDef *d = find_opt(norm);
    if (d) {
        print_detail_fixed(d);
        return;
    }

    fprintf(stderr, "dynfetch: unknown help topic '%s'\n", topic);
    fprintf(stderr, "Try \"dynfetch --help\" for a list of options.\n");
    exit(1);
}
