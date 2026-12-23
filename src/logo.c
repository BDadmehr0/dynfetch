/*
 * logo.c - animated ASCII logos: built-in cube + animation file import
 * SPDX-License-Identifier: GPL-2.0-only
 */
#define _GNU_SOURCE
#include "dynfetch.h"

#include <ctype.h>
#include <dirent.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

#define PI 3.14159265358979323846
#define MAX_FRAMES 512
#define MAX_TOTAL_CELLS 4000000
#define MAX_FRAME_W 400
#define MAX_FRAME_H 200
#define MAX_FILE_BYTES (1024 * 1024)

/* ------------------------------------------------------------------ */
/* frame helpers                                                       */
/* ------------------------------------------------------------------ */

static bool frame_ensure(Frame *f, int w, int h)
{
    if (w <= 0 || h <= 0)
        return false;
    if (f->c && f->w == w && f->h == h) {
        memset(f->c, 0, (size_t)w * h * sizeof(Cell));
        return true;
    }
    free(f->c);
    f->c = calloc((size_t)w * h, sizeof(Cell));
    if (!f->c) {
        f->w = f->h = 0;
        return false;
    }
    f->w = w;
    f->h = h;
    return true;
}

static void frame_set(Frame *f, int x, int y, const char *bytes, int len,
                      int lvl)
{
    if (x < 0 || y < 0 || x >= f->w || y >= f->h || len <= 0 ||
        len >= CELL_BYTES)
        return;
    Cell *c = &f->c[y * f->w + x];
    memcpy(c->b, bytes, (size_t)len);
    c->b[len] = '\0';
    c->len = (uint8_t)len;
    c->lvl = (uint8_t)(lvl < 0 ? 0 : (lvl > 8 ? 8 : lvl));
}

/* number of terminal columns of a utf-8 string (1 column per glyph) */
static int disp_width(const char *s)
{
    int w = 0;
    for (int i = 0; s[i];) {
        unsigned char b = (unsigned char)s[i];
        int len = 1;
        if ((b & 0xE0) == 0xC0)
            len = 2;
        else if ((b & 0xF0) == 0xE0)
            len = 3;
        else if ((b & 0xF8) == 0xF0)
            len = 4;
        i += len;
        w++;
    }
    return w;
}

/* ------------------------------------------------------------------ */
/* built-in: cube                                                      */
/* ------------------------------------------------------------------ */

static const double kVerts[8][3] = {
    {-1, -1, -1}, { 1, -1, -1}, { 1,  1, -1}, {-1,  1, -1},
    {-1, -1,  1}, { 1, -1,  1}, { 1,  1,  1}, {-1,  1,  1},
};

static const int kEdges[12][2] = {
    {0, 1}, {1, 2}, {2, 3}, {3, 0},
    {4, 5}, {5, 6}, {6, 7}, {7, 4},
    {0, 4}, {1, 5}, {2, 6}, {3, 7},
};

static void cube_line(Frame *f, int x0, int y0, double z0,
                      int x1, int y1, double z1)
{
    int dx = abs(x1 - x0), dy = abs(y1 - y0);
    int steps = dx > dy ? dx : dy;
    if (steps == 0) {
        frame_set(f, x0, y0, "+", 1, z0 > 0 ? 1 : 0);
        return;
    }
    for (int i = 0; i <= steps; i++) {
        double t = (double)i / steps;
        int x = (int)round(x0 + (x1 - x0) * t);
        int y = (int)round(y0 + (y1 - y0) * t);
        double z = z0 + (z1 - z0) * t;
        frame_set(f, x, y, ".", 1, z > 0 ? 1 : 0);
    }
}

static void render_cube(const Options *o, int frameIndex, double elapsed,
                        Frame *out)
{
    int W = o->logoW > 0 ? o->logoW : 28;
    int H = o->logoH > 0 ? o->logoH : 15;
    if (!frame_ensure(out, W, H))
        return;

    double yaw;
    if (o->spinRoundSet || !o->spinFrameSet) {
        double period = o->spinSpeedPerRound > 0 ? o->spinSpeedPerRound : 6.0;
        yaw = o->spinAngle + 360.0 * elapsed / period;
    } else {
        yaw = o->spinAngle + frameIndex * o->spinSpeedPerFrame;
    }
    double pitch = o->spinTilt;

    double cy = cos(yaw * PI / 180.0), sy = sin(yaw * PI / 180.0);
    double cp = cos(pitch * PI / 180.0), sp = sin(pitch * PI / 180.0);

    double sx[8], sy2[8], sz[8];
    for (int i = 0; i < 8; i++) {
        double x = kVerts[i][0], y = kVerts[i][1], z = kVerts[i][2];
        double x1 = x * cy + z * sy;
        double z1 = -x * sy + z * cy;
        double y1 = y * cp - z1 * sp;
        double z2 = y * sp + z1 * cp;
        sx[i]  = W / 2.0 + x1 * (W / 4.0);
        sy2[i] = H / 2.0 - y1 * (H / 4.3);
        sz[i]  = z2;
    }

    for (int e = 0; e < 12; e++) {
        int a = kEdges[e][0], b = kEdges[e][1];
        cube_line(out, (int)round(sx[a]), (int)round(sy2[a]), sz[a],
                  (int)round(sx[b]), (int)round(sy2[b]), sz[b]);
    }
    for (int i = 0; i < 8; i++)
        frame_set(out, (int)round(sx[i]), (int)round(sy2[i]), "+", 1,
                  sz[i] > 0 ? 1 : 0);
}

/* ------------------------------------------------------------------ */
/* built-in registry                                                   */
/* ------------------------------------------------------------------ */

bool logo_load_builtin(Logo *lg, const char *name)
{
    if (!lg || !name)
        return false;
    if (!strcasecmp(name, "cube")) {
        memset(lg, 0, sizeof(*lg));
        snprintf(lg->name, sizeof(lg->name), "cube");
        lg->builtin = true;
        return true;
    }
    return false;
}

void logo_free(Logo *lg)
{
    if (!lg)
        return;
    if (lg->frames) {
        for (int i = 0; i < lg->frameCount; i++)
            free(lg->frames[i].c);
        free(lg->frames);
    }
    memset(lg, 0, sizeof(*lg));
}

/* ------------------------------------------------------------------ */
/* animation file import                                               */
/* ------------------------------------------------------------------ */

static bool read_whole_file(const char *path, char **out, size_t *outLen,
                            char *err, size_t errn)
{
    FILE *fp = fopen(path, "rb");
    if (!fp) {
        snprintf(err, errn, "cannot open animation file '%s'", path);
        return false;
    }
    fseek(fp, 0, SEEK_END);
    long sz = ftell(fp);
    fseek(fp, 0, SEEK_SET);
    if (sz < 0 || sz > MAX_FILE_BYTES) {
        fclose(fp);
        snprintf(err, errn, "animation file '%s' is too large (max 1 MiB)",
                 path);
        return false;
    }
    char *buf = malloc((size_t)sz + 1);
    if (!buf) {
        fclose(fp);
        snprintf(err, errn, "out of memory");
        return false;
    }
    size_t got = fread(buf, 1, (size_t)sz, fp);
    fclose(fp);
    buf[got] = '\0';
    *out = buf;
    *outLen = got;
    return true;
}

static void trim_copy(const char *s, char *out, size_t n)
{
    snprintf(out, n, "%s", s ? s : "");
    str_trim(out);
}

static int utf8_seq_len(unsigned char b)
{
    if ((b & 0xE0) == 0xC0)
        return 2;
    if ((b & 0xF0) == 0xE0)
        return 3;
    if ((b & 0xF8) == 0xF0)
        return 4;
    return 1;
}

static void basename_no_ext(const char *path, char *out, size_t n)
{
    const char *base = strrchr(path, '/');
    base = base ? base + 1 : path;
    snprintf(out, n, "%s", base);
    char *dot = strrchr(out, '.');
    if (dot && dot != out)
        *dot = '\0';
}

static bool build_frame(char **lines, int from, int to, const char *ramp,
                        int rampLen, Frame *out, char *err, size_t errn)
{
    /* drop trailing blank lines */
    while (to > from) {
        char t[8];
        trim_copy(lines[to - 1], t, sizeof(t));
        if (t[0])
            break;
        to--;
    }
    if (to <= from)
        return false;

    int w = 0, h = to - from;
    for (int y = from; y < to; y++) {
        int lw = disp_width(lines[y]);
        if (lw > w)
            w = lw;
    }
    if (w == 0 || h == 0)
        return false;
    if (w > MAX_FRAME_W || h > MAX_FRAME_H) {
        snprintf(err, errn, "frame too large (%dx%d, max %dx%d)", w, h,
                 MAX_FRAME_W, MAX_FRAME_H);
        return false;
    }

    if (!frame_ensure(out, w, h)) {
        snprintf(err, errn, "out of memory");
        return false;
    }

    for (int y = 0; y < h; y++) {
        const char *s = lines[from + y];
        int x = 0;
        for (int i = 0; s[i] && x < w;) {
            unsigned char b = (unsigned char)s[i];
            int len = utf8_seq_len(b);
            /* guard against truncated sequences at end of line */
            for (int k = 1; k < len; k++)
                if (!s[i + k])
                    len = k;
            if (b == ' ') {
                /* blank */
            } else {
                int lvl;
                if (ramp) {
                    const char *p = ramp ? strchr(ramp, (char)b) : NULL;
                    lvl = p ? (int)(p - ramp) : 0;
                    if (lvl > 8)
                        lvl = 8;
                } else {
                    lvl = 1;
                }
                frame_set(out, x, y, s + i, len, lvl);
            }
            i += len;
            x++;
        }
    }
    (void)rampLen;
    return true;
}

bool logo_load_file(Logo *lg, const char *path, bool raw, char *err,
                    size_t errn)
{
    char *data = NULL;
    size_t len = 0;
    if (!read_whole_file(path, &data, &len, err, errn))
        return false;

    memset(lg, 0, sizeof(*lg));
    err[0] = '\0';
    basename_no_ext(path, lg->name, sizeof(lg->name));
    snprintf(lg->source, sizeof(lg->source), "%s", path);

    /* split into lines (in place) */
    int maxLines = (int)len + 2;
    char **lines = calloc((size_t)maxLines, sizeof(char *));
    if (!lines) {
        free(data);
        snprintf(err, errn, "out of memory");
        return false;
    }
    int n = 0;
    lines[n++] = data;
    for (size_t i = 0; i < len; i++) {
        if (data[i] == '\n') {
            data[i] = '\0';
            if (i + 1 < len)
                lines[n++] = data + i + 1;
        }
    }
    for (int i = 0; i < n; i++) {
        size_t l = strlen(lines[i]);
        if (l && lines[i][l - 1] == '\r')
            lines[i][l - 1] = '\0';
    }

    /* header: leading blank / '#' lines */
    char ramp[64] = "";
    int rampLen = 0;
    char colText[256] = "";
    int start = 0;
    bool hasHeader = false;
    for (int i = 0; i < n; i++) {
        char t[512];
        trim_copy(lines[i], t, sizeof(t));
        if (!t[0])
            continue;
        hasHeader = t[0] == '#';
        break;
    }

    if (hasHeader && !raw) {
        int i = 0;
        while (i < n) {
            char t[1024];
            trim_copy(lines[i], t, sizeof(t));
            if (!t[0]) {
                i++;
                continue;
            }
            if (t[0] != '#')
                break;
            /* directive? "# key: value" */
            char *body = t + 1;
            while (*body == ' ')
                body++;
            char *colon = strchr(body, ':');
            if (colon) {
                char key[64];
                size_t kl = (size_t)(colon - body);
                if (kl >= sizeof(key))
                    kl = sizeof(key) - 1;
                memcpy(key, body, kl);
                key[kl] = '\0';
                str_trim(key);
                str_to_lower(key);
                char val[512];
                snprintf(val, sizeof(val), "%s", colon + 1);
                str_trim(val);
                size_t vl = strlen(val);
                bool quoted = val[0] == '"' || val[0] == '\'';
                if (quoted) {
                    if (vl >= 2 && val[vl - 1] == val[0]) {
                        memmove(val, val + 1, vl - 2);
                        val[vl - 2] = '\0';
                    } else {
                        i++; /* unclosed quote: documentation comment */
                        continue;
                    }
                } else if (strpbrk(val, " \t")) {
                    /* "# fps: some words here" is a comment, not a
                     * directive - directives carry a single token or a
                     * quoted value */
                    i++;
                    continue;
                }
                if (!strcmp(key, "name") && val[0]) {
                    snprintf(lg->name, sizeof(lg->name), "%s", val);
                } else if (!strcmp(key, "fps") && val[0]) {
                    int v = atoi(val);
                    if (v > 0 && v <= 1000)
                        lg->fps = v;
                } else if (!strcmp(key, "ramp") && val[0]) {
                    snprintf(ramp, sizeof(ramp), "%s", val);
                    rampLen = (int)strlen(ramp);
                } else if (!strcmp(key, "colors") && val[0]) {
                    snprintf(colText, sizeof(colText), "%s", val);
                }
                /* unknown directives are ignored (forward compatible) */
            }
            i++;
        }
        start = i;
    }

    /* split frames on lines that are exactly "---" */
    int fs[MAX_FRAMES + 1];
    int fe[MAX_FRAMES + 1];
    int nframes = 0;
    int segStart = start;
    bool overflow = false;
    for (int i = start; i <= n; i++) {
        bool sep = false;
        if (i < n) {
            char t[64];
            trim_copy(lines[i], t, sizeof(t));
            sep = !strcmp(t, "---");
        }
        if (sep || i == n) {
            if (i > segStart) {
                if (nframes >= MAX_FRAMES) {
                    overflow = true;
                    break;
                }
                fs[nframes] = segStart;
                fe[nframes] = i;
                nframes++;
            }
            segStart = i + 1;
        }
    }
    if (overflow) {
        snprintf(err, errn, "too many frames (max %d)", MAX_FRAMES);
        free(lines);
        free(data);
        return false;
    }

    /* drop empty segments (all-blank) */
    int kept = 0;
    int kfs[MAX_FRAMES], kfe[MAX_FRAMES];
    long totalCells = 0;
    for (int i = 0; i < nframes; i++) {
        bool empty = true;
        for (int j = fs[i]; j < fe[i]; j++) {
            char t[8];
            trim_copy(lines[j], t, sizeof(t));
            if (t[0]) {
                empty = false;
                break;
            }
        }
        if (empty)
            continue;
        kfs[kept] = fs[i];
        kfe[kept] = fe[i];
        kept++;
    }
    nframes = kept;

    if (nframes == 0) {
        snprintf(err, errn, "no frames found in '%s'", path);
        free(lines);
        free(data);
        return false;
    }

    /* color levels from the colors directive / gray ramp */
    Color cols[9];
    int ncol = 0;
    if (colText[0]) {
        char buf[256];
        snprintf(buf, sizeof(buf), "%s", colText);
        for (char *tok = strtok(buf, ";,"); tok && ncol < 9;
             tok = strtok(NULL, ";,")) {
            str_trim(tok);
            if (!tok[0])
                continue;
            if (!color_parse(tok, &cols[ncol])) {
                snprintf(err, errn, "invalid color '%s' in colors "
                         "directive", tok);
                free(lines);
                free(data);
                return false;
            }
            ncol++;
        }
    }
    if (ncol > 0) {
        memcpy(lg->lvlColor, cols, sizeof(Color) * (size_t)ncol);
        lg->lvlCount = ncol;
    } else if (rampLen > 0) {
        /* implicit grayscale ramp for ramped art without colors */
        lg->lvlCount = 9;
        for (int i = 0; i < 9; i++) {
            memset(&lg->lvlColor[i], 0, sizeof(Color));
            lg->lvlColor[i].kind = COLOR_INDEX;
            lg->lvlColor[i].code = 236 + i * 2;
            snprintf(lg->lvlColor[i].input, sizeof(lg->lvlColor[i].input),
                     "%d", lg->lvlColor[i].code);
        }
    }

    /* build frames */
    lg->frames = calloc((size_t)nframes, sizeof(Frame));
    if (!lg->frames) {
        snprintf(err, errn, "out of memory");
        free(lines);
        free(data);
        return false;
    }
    lg->frameCount = 0;
    for (int i = 0; i < nframes; i++) {
        Frame f = {0};
        if (!build_frame(lines, kfs[i], kfe[i], rampLen ? ramp : NULL,
                         rampLen, &f, err, errn)) {
            /* blank segment: skip silently unless it was a real error */
            if (err[0]) {
                for (int j = 0; j < lg->frameCount; j++)
                    free(lg->frames[j].c);
                free(lg->frames);
                free(lines);
                free(data);
                return false;
            }
            free(f.c);
            continue;
        }
        totalCells += (long)f.w * f.h;
        if (totalCells > MAX_TOTAL_CELLS) {
            snprintf(err, errn, "animation too large (max %d cells total)",
                     MAX_TOTAL_CELLS);
            for (int j = 0; j <= i && j < lg->frameCount; j++)
                free(lg->frames[j].c);
            free(lg->frames);
            free(lines);
            free(data);
            return false;
        }
        lg->frames[lg->frameCount++] = f;
        if (f.w > lg->natW)
            lg->natW = f.w;
        if (f.h > lg->natH)
            lg->natH = f.h;
    }

    free(lines);
    free(data);

    if (lg->frameCount == 0) {
        snprintf(err, errn, "no usable frames in '%s'", path);
        free(lg->frames);
        memset(lg, 0, sizeof(*lg));
        return false;
    }
    return true;
}

/* ------------------------------------------------------------------ */
/* search paths                                                        */
/* ------------------------------------------------------------------ */

int logo_anim_dirs(char dirs[][512], int max)
{
    int n = 0;
    const char *env = getenv("DYNFETCH_ANIM_DIR");
    if (env && env[0] && n < max)
        snprintf(dirs[n++], 512, "%s", env);

    const char *xdg = getenv("XDG_CONFIG_HOME");
    if (xdg && xdg[0] && n < max)
        snprintf(dirs[n++], 512, "%s/dynfetch/animations", xdg);
    else {
        const char *home = getenv("HOME");
        if (home && n < max)
            snprintf(dirs[n++], 512, "%s/.config/dynfetch/animations",
                     home);
    }
    if (n < max)
        snprintf(dirs[n++], 512, "animations");
    if (n < max)
        snprintf(dirs[n++], 512, "/usr/local/share/dynfetch/animations");
    if (n < max)
        snprintf(dirs[n++], 512, "/usr/share/dynfetch/animations");
    return n;
}

static bool find_anim_file(const char *name, char *out, size_t n)
{
    char dirs[16][512];
    int nd = logo_anim_dirs(dirs, 16);
    for (int i = 0; i < nd; i++) {
        char p[1040];
        snprintf(p, sizeof(p), "%.511s/%.400s", dirs[i], name);
        if (path_exists(p)) {
            snprintf(out, n, "%.511s", p);
            return true;
        }
        if (!strchr(name, '.')) {
            snprintf(p, sizeof(p), "%.511s/%.400s.anim", dirs[i], name);
            if (path_exists(p)) {
                snprintf(out, n, "%.511s", p);
                return true;
            }
        }
    }
    return false;
}

int logo_scan_names(char names[][64], char paths[][512], int max)
{
    int n = 0;
    if (max > 0) {
        snprintf(names[n], 64, "cube");
        snprintf(paths[n], 512, "built-in");
        n++;
    }
    char dirs[16][512];
    int nd = logo_anim_dirs(dirs, 16);
    for (int i = 0; i < nd && n < max; i++) {
        DIR *dp = opendir(dirs[i]);
        if (!dp)
            continue;
        struct dirent *e;
        while ((e = readdir(dp)) && n < max) {
            size_t l = strlen(e->d_name);
            if (l < 6 || strcmp(e->d_name + l - 5, ".anim") != 0)
                continue;
            char base[64];
            snprintf(base, sizeof(base), "%.*s", (int)(l - 5), e->d_name);
            bool dup = false;
            for (int k = 0; k < n; k++)
                if (!strcmp(names[k], base)) {
                    dup = true;
                    break;
                }
            if (dup)
                continue;
            snprintf(names[n], 64, "%s", base);
            snprintf(paths[n], 512, "%s/%s", dirs[i], e->d_name);
            n++;
        }
        closedir(dp);
    }
    return n;
}

/* ------------------------------------------------------------------ */
/* resolution                                                          */
/* ------------------------------------------------------------------ */

bool logo_resolve(Options *o, Logo *lg, char *err, size_t errn)
{
    memset(lg, 0, sizeof(*lg));
    err[0] = '\0';

    if (o->logoType == LT_NONE)
        return true;

    const char *src = o->importPath[0] ? o->importPath : o->logoName;

    if (o->logoType == LT_FILE || o->logoType == LT_FILE_RAW) {
        if (!src[0]) {
            snprintf(err, errn, "no animation file specified "
                     "(use --file <path>)");
            return false;
        }
        bool raw = o->logoType == LT_FILE_RAW;
        char path[512];
        if (path_exists(src)) {
            snprintf(path, sizeof(path), "%s", src);
        } else if (find_anim_file(src, path, sizeof(path))) {
            /* found on the data path */
        } else {
            snprintf(err, errn, "cannot read animation file '%s'", src);
            return false;
        }
        return logo_load_file(lg, path, raw, err, errn);
    }

    /* auto / builtin */
    if (src[0]) {
        if (logo_load_builtin(lg, src))
            return true;
        if (o->logoType == LT_BUILTIN) {
            snprintf(err, errn, "unknown built-in logo '%s' "
                     "(available: cube; see dynfetch --list-logos)", src);
            return false;
        }
        char path[512];
        if (path_exists(src)) {
            snprintf(path, sizeof(path), "%s", src);
        } else if (find_anim_file(src, path, sizeof(path))) {
            /* found */
        } else {
            snprintf(err, errn, "unknown logo '%s' (see dynfetch "
                     "--list-logos)", src);
            return false;
        }
        return logo_load_file(lg, path, false, err, errn);
    }

    /* default logo */
    logo_load_builtin(lg, "cube");
    return true;
}

/* ------------------------------------------------------------------ */
/* rendering                                                           */
/* ------------------------------------------------------------------ */

void logo_render(const Logo *lg, const Options *o, int frameIndex,
                 double elapsed, Frame *out)
{
    if (!lg || !lg->name[0] || lg->builtin) {
        if (lg && lg->builtin && !strcmp(lg->name, "cube")) {
            render_cube(o, frameIndex, elapsed, out);
            return;
        }
        /* no logo: zero-size frame */
        out->w = out->h = 0;
        return;
    }

    if (!lg->frames || lg->frameCount <= 0) {
        out->w = out->h = 0;
        return;
    }

    int idx = frameIndex % lg->frameCount;
    if (idx < 0)
        idx += lg->frameCount;
    const Frame *src = &lg->frames[idx];

    int W = o->logoW > 0 ? o->logoW : src->w;
    int H = o->logoH > 0 ? o->logoH : src->h;
    if (!frame_ensure(out, W, H))
        return;

    int cw = W < src->w ? W : src->w;
    int ch = H < src->h ? H : src->h;
    for (int y = 0; y < ch; y++)
        for (int x = 0; x < cw; x++)
            out->c[y * W + x] = src->c[y * src->w + x];
}

int logo_suggest_frame_count(const Logo *lg, const Options *o)
{
    (void)o;
    if (!lg || lg->builtin)
        return 0;
    return lg->frameCount;
}

/* ------------------------------------------------------------------ */
/* colors                                                              */
/* ------------------------------------------------------------------ */

void logo_lvl_ansi(const Options *o, const Logo *lg, int lvl, char *out,
                   size_t n)
{
    const Color *c;
    int setCount = 0;
    for (int i = 0; i < 9; i++)
        if (o->logoColorSet[i])
            setCount = i + 1;

    if (setCount > 0) {
        int idx = lvl < setCount ? lvl : setCount - 1;
        c = &o->logoColor[idx];
    } else if (lg && lg->lvlCount > 0) {
        int idx = lvl < lg->lvlCount ? lvl : lg->lvlCount - 1;
        c = &lg->lvlColor[idx];
    } else {
        c = &o->logoColor[lvl == 0 ? 0 : 1];
    }
    color_ansi(c, o->brightColor, out, n);
}
