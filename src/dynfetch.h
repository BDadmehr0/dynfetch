/*
 * dynfetch - animated ASCII system fetch for Linux
 * https://github.com/BDadmehr0/dynfetch
 *
 * Copyright (C) 2025  dynfetch contributors
 * SPDX-License-Identifier: GPL-2.0-only
 */
#ifndef DYNFETCH_H
#define DYNFETCH_H

#include <signal.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

#define DYNFETCH_VERSION "0.1.0"
#define DYNFETCH_NAME "dynfetch"

/* ------------------------------------------------------------------ */
/* colors                                                              */
/* ------------------------------------------------------------------ */

typedef enum {
    COLOR_DEFAULT = 0, /* terminal default fg          */
    COLOR_STD,         /* 30-37                        */
    COLOR_BRIGHT,      /* 90-97                        */
    COLOR_INDEX,       /* 256-color  38;5;n            */
    COLOR_RGB          /* truecolor 38;2;r;g;b         */
} ColorKind;

typedef struct {
    ColorKind kind;
    int code;          /* 30-37 / 90-97 / 0-255       */
    unsigned rgb;      /* 0xRRGGBB                     */
    char input[48];    /* text as the user wrote it    */
} Color;

bool color_parse(const char *text, Color *out);
/* ANSI sequence for this color; `bright` maps std colors to bright ones */
void color_ansi(const Color *c, bool bright, char *out, size_t n);
void color_reset(char *out, size_t n);
const char *color_help_text(void);

/* ------------------------------------------------------------------ */
/* options                                                             */
/* ------------------------------------------------------------------ */

typedef enum { POS_AUTO = 0, POS_LEFT, POS_TOP, POS_RIGHT } LogoPos;

typedef enum {
    LT_AUTO = 0,
    LT_BUILTIN,
    LT_FILE,
    LT_FILE_RAW,
    LT_NONE
} LogoType;

typedef enum { KEY_STRING = 0, KEY_NONE, KEY_ICON, KEY_BOTH } KeyType;

typedef enum { SPACE_DEFAULT = 0, SPACE_ALWAYS, SPACE_NEVER } SpaceMode;

typedef enum { PREFIX_IEC = 0, PREFIX_SI, PREFIX_JEDEC } SizePrefix;

typedef struct {
    /* general ------------------------------------------------------ */
    int format;               /* 0 = default, 1 = json                    */
    bool json;                /* shortcut for --format json               */
    int pipeMode;             /* -1 auto, 0 force colors, 1 force plain   */
    bool showErrors;
    bool detectVersion;
    bool stat;
    bool noBuffer;
    bool disableLinewrap;     /* default true                             */
    bool hideCursor;          /* default true                             */
    bool brightColor;         /* default true                             */
    long dynamicInterval;     /* ms per frame, 0 = use fps                */
    long watch;               /* seconds between info refreshes, 0 = off  */
    int fps;                  /* default 15                               */
    bool fpsSet;
    int dumpCount;            /* development: frames written by dump      */
    char dumpDir[512];        /* development: --dump-frames <dir>         */

    /* config -------------------------------------------------------- */
    char configPath[512];     /* explicit -c value                        */
    bool configDisabled;
    bool genConfig;
    char genConfigPath[512];  /* empty = stdout                           */

    /* logo ---------------------------------------------------------- */
    char logoName[256];
    LogoType logoType;
    bool logoTypeSet;
    int logoW, logoH;         /* 0 = natural size                         */
    Color logoColor[9];
    bool logoColorSet[9];
    int logoPadL, logoPadR, logoPadT, logoPadB;
    bool logoPrintRemaining;  /* default true                             */
    LogoPos logoPos;
    int logoAnimFrame;        /* >=1 renders a still frame and exits      */
    double spinSpeedPerRound; /* seconds per revolution, default 6        */
    bool spinRoundSet;
    double spinSpeedPerFrame; /* degrees per frame                        */
    bool spinFrameSet;
    double spinTilt;          /* degrees, default 30                      */
    double spinAngle;         /* degrees of the first frame               */
    char importPath[512];     /* --file / --logo-import                   */

    /* display -------------------------------------------------------- */
    char structure[2048];
    char structureDisabled[512];
    Color colKeys, colTitle, colOutput, colSeparator;
    char separator[16];       /* between key and value, default ": "      */
    int keyWidth;             /* 0 = auto                                 */
    int keyPadLeft;
    KeyType keyType;
    int keyBothGap;

    /* percentages, bars, sizes, durations ---------------------------- */
    int pctType;              /* 1,2,3,6,9,10 - default 9                 */
    int pctNdigits;
    Color pctGreen, pctYellow, pctRed;
    SpaceMode pctSpace;
    int pctWidth;
    char barCharElapsed[16];
    char barCharTotal[16];
    char barBorderL[16];
    char barBorderR[16];
    Color barElapsed;         /* input "" = auto (threshold color)        */
    Color barTotal, barBorder;
    int barWidth;
    int sizeNdigits;          /* default 2                                */
    SizePrefix sizePrefix;
    int sizeMaxPrefix;        /* 1..8 (B .. YiB)                          */
    SpaceMode sizeSpace;
    bool durAbbrev;
    SpaceMode durSpace;
    int freqNdigits;          /* default 2                                */
    SpaceMode freqSpace;
} Options;

void options_init(Options *o);
/* Returns 0 ok, 1 handled (action printed / will exit), -1 error. */
int options_apply(Options *o, const char *name, const char *value,
                  bool hasValue, bool fromCli);
int options_parse_cli(Options *o, int argc, char **argv);
int options_load_config(Options *o, const char *path, bool fromCli);
int options_load_default_config(Options *o);
int options_validate(Options *o);
void options_gen_config(const Options *o, const char *path);
void options_help(const char *topic);
const char *options_default_structure(void);

/* ------------------------------------------------------------------ */
/* small utilities                                                     */
/* ------------------------------------------------------------------ */

char *xstrdup(const char *s);
void str_trim(char *s);
bool str_starts(const char *s, const char *prefix);
void str_to_lower(char *s);
/* normalize option keys: lowercase, drop '-' and '_' */
void opt_normalize(const char *in, char *out, size_t n);
int run_cmd(const char *cmd, char *buf, size_t n);   /* captures stdout  */
bool which_bin(const char *name);
bool read_text_file(const char *path, char *buf, size_t n);
bool read_first_line(const char *path, char *buf, size_t n);
void expand_home(const char *in, char *out, size_t n);
bool path_exists(const char *path);
/* terminal columns / rows (80x24 fallback) */
void term_size(int *cols, int *rows);
void human_size(char *out, size_t n, unsigned long long bytes, const Options *o);
void human_duration(char *out, size_t n, double seconds, const Options *o);
bool fmt_percent_number(char *out, size_t n, double p, bool higherIsBetter,
                        const Options *o, bool forceColor);
bool fmt_percent_bar(char *out, size_t n, double p, bool higherIsBetter,
                     const Options *o, bool forceColor);
bool pct_wants_number(const Options *o);
bool pct_wants_bar(const Options *o);
void json_escape(const char *in, char *out, size_t n);

/* ------------------------------------------------------------------ */
/* logos (animated ASCII)                                              */
/* ------------------------------------------------------------------ */

#define CELL_BYTES 8

typedef struct {
    char b[CELL_BYTES]; /* utf-8 bytes of the cell ("" = blank)          */
    uint8_t len;
    uint8_t lvl;        /* color level 0..8                              */
} Cell;

typedef struct {
    int w, h;
    Cell *c;            /* w * h, row-major                              */
} Frame;

typedef struct Logo {
    char name[64];
    bool builtin;
    int frameCount;     /* >0: frame list, 0: procedural (cube)          */
    int fps;            /* fps directive from an imported file, 0 = none */
    Frame *frames;      /* frameCount entries                            */
    int natW, natH;     /* natural size of imported art                  */
    char source[512];   /* file path for imported logos                  */
    Color lvlColor[9];  /* color levels from the file / gray ramp        */
    int lvlCount;       /* 0 = use the global logo colors                */
} Logo;

bool logo_load_builtin(Logo *lg, const char *name);
bool logo_load_file(Logo *lg, const char *path, bool raw, char *err, size_t errn);
void logo_free(Logo *lg);
/* Resolve --logo / --logo-type into a loaded logo. Returns false on error. */
bool logo_resolve(Options *o, Logo *lg, char *err, size_t errn);
/* Build the requested frame into `out` (caller owns out->c). */
void logo_render(const Logo *lg, const Options *o, int frameIndex,
                 double elapsedSec, Frame *out);
int logo_suggest_frame_count(const Logo *lg, const Options *o);
/* names of built-in logos + importable files found on the data path */
int logo_scan_names(char names[][64], char paths[][512], int max);
/* directories searched for importable animation files */
int logo_anim_dirs(char dirs[][512], int max);
/* ANSI color for a logo color level (CLI colors > file colors > default) */
void logo_lvl_ansi(const Options *o, const Logo *lg, int lvl,
                   char *out, size_t n);

/* ------------------------------------------------------------------ */
/* info modules                                                        */
/* ------------------------------------------------------------------ */

#define MAX_ROWS 64
#define ROW_VALUE_MAX 4096

enum { ROW_NORMAL = 0, ROW_TITLE, ROW_SEPARATOR, ROW_BREAK };

typedef struct {
    int kind;
    char key[48];                    /* module key, e.g. "os"            */
    char value[ROW_VALUE_MAX];
    double ms;                       /* detection time when --stat       */
} Row;

typedef struct {
    const char *key;
    const char *desc;
    const char *icon;                /* nerd-font glyph, may be NULL     */
    bool (*detect)(char *buf, size_t n, const Options *o);
} Module;

const Module *module_find(const char *key);
int module_count(void);
const Module *module_at(int i);
/* Builds rows from the structure; returns row count. */
int info_detect(const Options *o, Row *rows, int maxRows);

/* ------------------------------------------------------------------ */
/* display                                                             */
/* ------------------------------------------------------------------ */

extern bool g_use_color;   /* embedded SGR in values                    */
extern bool g_tty;         /* stdout is a terminal                      */

/* One static render (used by --pipe, --json helpers, still frames). */
void display_static(FILE *out, const Options *o, const Logo *lg,
                    const Frame *f, const Row *rows, int nrows);
/* One animated frame; `clear` emits the screen-clearing sequence. */
void display_frame(FILE *out, const Options *o, const Logo *lg,
                   const Frame *f, const Row *rows, int nrows, bool clear);
void display_json(FILE *out, const Options *o, const Row *rows, int nrows);
/* Effective key width used by the layout (auto-computed when 0). */
int display_key_width(const Options *o, const Row *rows, int nrows);

/* ------------------------------------------------------------------ */
/* main loop helpers                                                   */
/* ------------------------------------------------------------------ */

extern volatile sig_atomic_t g_running;
void install_signal_handlers(void);

#endif /* DYNFETCH_H */
