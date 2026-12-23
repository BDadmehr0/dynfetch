/*
 * info.c - system information modules (fastfetch-style)
 * SPDX-License-Identifier: GPL-2.0-only
 */
#define _GNU_SOURCE
#include "dynfetch.h"

#include <ctype.h>
#include <dirent.h>
#include <pwd.h>
#include <stdlib.h>
#include <string.h>
#include <sys/statvfs.h>
#include <sys/utsname.h>
#include <time.h>
#include <unistd.h>

/* ------------------------------------------------------------------ */
/* small helpers                                                       */
/* ------------------------------------------------------------------ */

static bool osrelease_get(const char *key, char *out, size_t n)
{
    FILE *fp = fopen("/etc/os-release", "r");
    if (!fp)
        return false;
    char line[1024];
    size_t kl = strlen(key);
    bool found = false;
    while (fgets(line, sizeof(line), fp)) {
        if (strncmp(line, key, kl) != 0 || line[kl] != '=')
            continue;
        char *v = line + kl + 1;
        size_t l = strlen(v);
        while (l && (v[l - 1] == '\n' || v[l - 1] == '\r'))
            v[--l] = '\0';
        if (l >= 2 && v[0] == '"' && v[l - 1] == '"') {
            memmove(v, v + 1, l - 2);
            v[l - 2] = '\0';
        } else if (l >= 2 && v[0] == '\'' && v[l - 1] == '\'') {
            memmove(v, v + 1, l - 2);
            v[l - 2] = '\0';
        }
        snprintf(out, n, "%s", v);
        found = true;
        break;
    }
    fclose(fp);
    return found;
}

static void short_hostname(char *out, size_t n)
{
    if (gethostname(out, n) != 0)
        snprintf(out, n, "unknown");
    out[n - 1] = '\0';
    char *dot = strchr(out, '.');
    if (dot)
        *dot = '\0';
}

static double meminfo_value(const char *key)
{
    FILE *fp = fopen("/proc/meminfo", "r");
    if (!fp)
        return -1;
    char line[256];
    size_t kl = strlen(key);
    double v = -1;
    while (fgets(line, sizeof(line), fp)) {
        if (strncmp(line, key, kl) != 0)
            continue;
        v = strtod(line + kl, NULL);
        break;
    }
    fclose(fp);
    return v;
}

static int count_dir_entries(const char *path, bool (*filter)(
                             const char *name))
{
    DIR *dp = opendir(path);
    if (!dp)
        return -1;
    int c = 0;
    struct dirent *e;
    while ((e = readdir(dp))) {
        if (e->d_name[0] == '.')
            continue;
        if (!filter || filter(e->d_name))
            c++;
    }
    closedir(dp);
    return c;
}

static bool not_dot(const char *name)
{
    (void)name;
    return true;
}

static bool ends_with(const char *s, const char *suffix)
{
    size_t l = strlen(s), sl = strlen(suffix);
    return l >= sl && !strcmp(s + l - sl, suffix);
}

/* percent parts: optional bar and " (NN%)" appended to a value */
static void append_pct(char *buf, size_t n, double p, bool hib,
                       const Options *o)
{
    char tmp[512];
    if (pct_wants_bar(o)) {
        fmt_percent_bar(tmp, sizeof(tmp), p, hib, o, true);
        size_t l = strlen(buf);
        if (l + 2 < n)
            snprintf(buf + l, n - l, " %s", tmp);
    }
    if (pct_wants_number(o)) {
        char num[128];
        fmt_percent_number(num, sizeof(num), p, hib, o, true);
        size_t l = strlen(buf);
        if (l + 4 < n)
            snprintf(buf + l, n - l, " (%s)", num);
    }
}

/* ------------------------------------------------------------------ */
/* modules                                                             */
/* ------------------------------------------------------------------ */

static bool det_title(char *buf, size_t n, const Options *o)
{
    (void)o;
    const char *user = getenv("USER");
    if (!user || !user[0])
        user = getenv("LOGNAME");
    if (!user || !user[0]) {
        struct passwd *pw = getpwuid(getuid());
        user = pw ? pw->pw_name : "unknown";
    }
    char host[256];
    short_hostname(host, sizeof(host));
    snprintf(buf, n, "%s@%s", user, host);
    return true;
}

static bool det_os(char *buf, size_t n, const Options *o)
{
    (void)o;
    if (osrelease_get("PRETTY_NAME", buf, n) && buf[0])
        return true;
    char name[128] = "", ver[64] = "";
    osrelease_get("NAME", name, sizeof(name));
    osrelease_get("VERSION_ID", ver, sizeof(ver));
    if (!name[0])
        return false;
    if (ver[0])
        snprintf(buf, n, "%s %s", name, ver);
    else
        snprintf(buf, n, "%s", name);
    return true;
}

static bool det_host(char *buf, size_t n, const Options *o)
{
    (void)o;
    char prod[128] = "";
    if (read_first_line("/sys/class/dmi/id/product_name", prod,
                        sizeof(prod))) {
        str_trim(prod);
        static const char *bad[] = {"None", "To be filled by O.E.M.",
            "Default string", "System Product Name", "Unknown", "empty",
            "System manufacturer", "Product Name", NULL};
        for (int i = 0; bad[i]; i++)
            if (!strcmp(prod, bad[i])) {
                prod[0] = '\0';
                break;
            }
    }
    char host[256];
    short_hostname(host, sizeof(host));
    if (prod[0])
        snprintf(buf, n, "%s (%s)", prod, host);
    else
        snprintf(buf, n, "%s", host);
    return true;
}

static bool det_kernel(char *buf, size_t n, const Options *o)
{
    (void)o;
    struct utsname u;
    if (uname(&u) != 0)
        return false;
    snprintf(buf, n, "%s", u.release);
    return true;
}

static bool det_uptime(char *buf, size_t n, const Options *o)
{
    char tmp[64];
    if (!read_first_line("/proc/uptime", tmp, sizeof(tmp)))
        return false;
    double secs = strtod(tmp, NULL);
    human_duration(buf, n, secs, o);
    return true;
}

static bool det_packages(char *buf, size_t n, const Options *o)
{
    (void)o;
    char parts[8][96];
    int np = 0;
    char num[64];

    int c = count_dir_entries("/var/lib/dpkg/info", NULL);
    /* only count *.list files */
    if (c > 0) {
        DIR *dp = opendir("/var/lib/dpkg/info");
        if (dp) {
            c = 0;
            struct dirent *e;
            while ((e = readdir(dp)))
                if (ends_with(e->d_name, ".list"))
                    c++;
            closedir(dp);
        }
    }
    if (c > 0)
        snprintf(parts[np++], 96, "%d (dpkg)", c);

    c = count_dir_entries("/var/lib/pacman/local", not_dot);
    if (c > 0)
        snprintf(parts[np++], 96, "%d (pacman)", c);

    /* xbps: count pkgver keys in the plist database */
    {
        DIR *dp = opendir("/var/db/xbps");
        if (dp) {
            struct dirent *e;
            while ((e = readdir(dp)) && np < 8) {
                if (strncmp(e->d_name, "pkgdb", 5) != 0)
                    continue;
                char p[512];
                snprintf(p, sizeof(p), "/var/db/xbps/%s", e->d_name);
                char *data = malloc(1024 * 1024);
                if (data && read_text_file(p, data, 1024 * 1024)) {
                    int cnt = 0;
                    for (char *s = strstr(data, "<key>pkgver</key>"); s;
                         s = strstr(s + 1, "<key>pkgver</key>"))
                        cnt++;
                    if (cnt > 0)
                        snprintf(parts[np++], 96, "%d (xbps)", cnt);
                }
                free(data);
            }
            closedir(dp);
        }
    }

    /* apk */
    if (path_exists("/lib/apk/db/installed")) {
        char *data = malloc(1024 * 1024);
        if (data && read_text_file("/lib/apk/db/installed", data,
                                   1024 * 1024)) {
            int cnt = 0;
            for (char *s = data; *s; s++)
                if (s[0] == 'P' && s[1] == ':' &&
                    (s == data || s[-1] == '\n'))
                    cnt++;
            if (cnt > 0)
                snprintf(parts[np++], 96, "%d (apk)", cnt);
        }
        free(data);
    }

    /* rpm: only when no cheap directory-based manager was found */
    if (np == 0 && which_bin("rpm")) {
        char out[128];
        if (run_cmd("rpm -qa 2>/dev/null | wc -l", out, sizeof(out)) == 0) {
            int cnt = atoi(out);
            if (cnt > 0)
                snprintf(parts[np++], 96, "%d (rpm)", cnt);
        }
    }

    /* flatpak */
    c = count_dir_entries("/var/lib/flatpak/app", not_dot);
    int c2 = 0;
    {
        char home[512];
        const char *h = getenv("HOME");
        if (h) {
            snprintf(home, sizeof(home), "%s/.local/share/flatpak/app", h);
            c2 = count_dir_entries(home, not_dot);
        }
    }
    if (c < 0)
        c = 0;
    if (c2 < 0)
        c2 = 0;
    if (c + c2 > 0 && np < 8)
        snprintf(parts[np++], 96, "%d (flatpak)", c + c2);

    /* snap */
    if (np < 8) {
        DIR *dp = opendir("/var/lib/snapd/snaps");
        if (dp) {
            int cnt = 0;
            struct dirent *e;
            while ((e = readdir(dp)))
                if (ends_with(e->d_name, ".snap"))
                    cnt++;
            closedir(dp);
            if (cnt > 0)
                snprintf(parts[np++], 96, "%d (snap)", cnt);
        }
    }

    if (np == 0)
        return false;
    buf[0] = '\0';
    for (int i = 0; i < np; i++) {
        size_t l = strlen(buf);
        snprintf(buf + l, n - l, "%s%s", i ? ", " : "", parts[i]);
    }
    (void)num;
    return true;
}

static bool extract_version(const char *line, char *out, size_t n)
{
    char tmp[512];
    snprintf(tmp, sizeof(tmp), "%s", line);
    for (char *tok = strtok(tmp, " ,;()"); tok; tok = strtok(NULL, " ,;()")) {
        const char *s = tok;
        if (*s == 'v' || *s == 'V')
            s++;
        if (!isdigit((unsigned char)*s))
            continue;
        size_t i = 0;
        bool dot = false;
        while (s[i] && (isdigit((unsigned char)s[i]) || s[i] == '.')) {
            if (s[i] == '.')
                dot = true;
            if (i + 1 >= n)
                break;
            out[i] = s[i];
            i++;
        }
        out[i] = '\0';
        /* trim trailing dots */
        while (i && out[i - 1] == '.')
            out[--i] = '\0';
        if (dot && i)
            return true;
    }
    return false;
}

static bool det_shell(char *buf, size_t n, const Options *o)
{
    const char *sh = getenv("SHELL");
    if (!sh || !sh[0])
        return false;
    const char *base = strrchr(sh, '/');
    base = base ? base + 1 : sh;

    char ver[64] = "";
    if (o->detectVersion && which_bin(sh)) {
        char cmd[600], out[512];
        snprintf(cmd, sizeof(cmd), "'%s' --version 2>/dev/null | head -n1",
                 sh);
        if (run_cmd(cmd, out, sizeof(out)) == 0)
            extract_version(out, ver, sizeof(ver));
    }
    if (ver[0])
        snprintf(buf, n, "%s %s", base, ver);
    else
        snprintf(buf, n, "%s", base);
    return true;
}

static bool det_display(char *buf, size_t n, const Options *o)
{
    (void)o;
    if (which_bin("xrandr")) {
        char out[512];
        const char *cmd =
            "xrandr 2>/dev/null | grep -m1 -E "
            "' connected (primary )?[0-9]+x[0-9]+'";
        if (run_cmd(cmd, out, sizeof(out)) == 0 && out[0]) {
            char *p = strstr(out, " connected");
            if (p) {
                int w = 0, h = 0;
                if (sscanf(p, "%*s %*s %dx%d", &w, &h) == 2 ||
                    sscanf(p, "%*s %dx%d", &w, &h) == 2) {
                    snprintf(buf, n, "%dx%d", w, h);
                    return true;
                }
            }
        }
    }
    /* fallback: sysfs connectors */
    DIR *dp = opendir("/sys/class/drm");
    if (dp) {
        struct dirent *e;
        while ((e = readdir(dp))) {
            if (strncmp(e->d_name, "card", 4) != 0 ||
                !strchr(e->d_name, '-'))
                continue;
            char p[512], status[64] = "";
            snprintf(p, sizeof(p), "/sys/class/drm/%s/status", e->d_name);
            if (!read_first_line(p, status, sizeof(status)))
                continue;
            if (strncmp(status, "connected", 9) != 0)
                continue;
            snprintf(p, sizeof(p), "/sys/class/drm/%s/modes", e->d_name);
            if (read_first_line(p, buf, n) && buf[0])
                return true;
        }
        closedir(dp);
    }
    return false;
}

static bool det_de(char *buf, size_t n, const Options *o)
{
    (void)o;
    const char *v = getenv("XDG_CURRENT_DESKTOP");
    if (!v || !v[0])
        v = getenv("XDG_SESSION_DESKTOP");
    if (!v || !v[0])
        return false;
    snprintf(buf, n, "%s", v);
    char *cut = strpbrk(buf, ":;");
    if (cut)
        *cut = '\0';
    return buf[0] != '\0';
}

static const struct { const char *comm; const char *name; } kWms[] = {
    {"sway", "Sway"}, {"Hyprland", "Hyprland"}, {"hyprland", "Hyprland"},
    {"i3", "i3"}, {"i3-with-shmlog", "i3"}, {"openbox", "Openbox"},
    {"kwin_x11", "KWin"}, {"kwin_wayland", "KWin"},
    {"xfwm4", "Xfwm4"}, {"marco", "Marco"}, {"muffin", "Muffin"},
    {"bspwm", "bspwm"}, {"awesome", "awesome"}, {"dwm", "dwm"},
    {"river", "River"}, {"wayfire", "Wayfire"}, {"weston", "Weston"},
    {"qtile", "Qtile"}, {"herbstluftwm", "herbstluftwm"},
    {"fluxbox", "Fluxbox"}, {"icewm", "IceWM"}, {"jwm", "JWM"},
    {"xmonad", "xmonad"}, {"enlightenment", "Enlightenment"},
    {"gala", "Gala"}, {"mutter", "Mutter"}, {"matchbox", "Matchbox"},
    {"budgie-wm", "Budgie"}, {"labwc", "labwc"}, {"niri", "niri"},
    {NULL, NULL},
};

static const struct { const char *comm; const char *name; } kTerms[] = {
    {"gnome-terminal-server", "GNOME Terminal"}, {"gnome-terminal",
     "GNOME Terminal"},
    {"konsole", "Konsole"}, {"xterm", "xterm"}, {"uxterm", "uxterm"},
    {"alacritty", "Alacritty"}, {"kitty", "kitty"}, {"foot", "foot"},
    {"wezterm", "WezTerm"}, {"xfce4-terminal", "Xfce Terminal"},
    {"terminator", "Terminator"}, {"tilix", "Tilix"},
    {"mate-terminal", "MATE Terminal"}, {"lxterminal", "LXTerminal"},
    {"ghostty", "Ghostty"}, {"rio", "Rio"}, {"contour", "Contour"},
    {"warp-terminal", "Warp Terminal"}, {"blackbox", "Black Box"},
    {"guake", "Guake"}, {"tilda", "Tilda"}, {"terminology",
     "Terminology"},
    {"urxvt", "URxvt"}, {"rxvt", "URxvt"}, {"st", "st"},
    {"hyper", "Hyper"}, {"cool-retro-term", "Cool Retro Term"},
    {"deepin-terminal", "Deepin Terminal"}, {"yakuake", "Yakuake"},
    {"sakura", "Sakura"}, {"qterminal", "QTerminal"}, {"eterm",
     "Eterm"},
    {"kitty-ghostty", "Ghostty"}, {NULL, NULL},
};

static bool det_wm(char *buf, size_t n, const Options *o)
{
    (void)o;
    const char *env = getenv("WM");
    if (env && env[0]) {
        snprintf(buf, n, "%s", env);
        return true;
    }

    /* scan running processes */
    DIR *dp = opendir("/proc");
    if (dp) {
        struct dirent *e;
        while ((e = readdir(dp))) {
            if (!isdigit((unsigned char)e->d_name[0]))
                continue;
            char p[320], comm[64];
            snprintf(p, sizeof(p), "/proc/%.200s/comm", e->d_name);
            if (!read_first_line(p, comm, sizeof(comm)))
                continue;
            for (int i = 0; kWms[i].comm; i++)
                if (!strcmp(comm, kWms[i].comm)) {
                    snprintf(buf, n, "%s", kWms[i].name);
                    closedir(dp);
                    return true;
                }
        }
        closedir(dp);
    }

    /* desktop tokens (sway/hyprland set these) */
    const char *xd = getenv("XDG_CURRENT_DESKTOP");
    if (!xd)
        xd = getenv("XDG_SESSION_DESKTOP");
    if (xd && xd[0]) {
        char tmp[256];
        snprintf(tmp, sizeof(tmp), "%s", xd);
        for (char *tok = strtok(tmp, ":;"); tok; tok = strtok(NULL, ":;")) {
            for (int i = 0; kWms[i].comm; i++) {
                if (!strcasecmp(tok, kWms[i].comm) ||
                    !strcasecmp(tok, kWms[i].name)) {
                    snprintf(buf, n, "%s", kWms[i].name);
                    return true;
                }
            }
        }
    }
    return false;
}

static bool det_terminal(char *buf, size_t n, const Options *o)
{
    (void)o;

    /* walk the parent process chain */
    pid_t pid = getpid();
    for (int depth = 0; depth < 16 && pid > 1; depth++) {
        char p[64], comm[64];
        snprintf(p, sizeof(p), "/proc/%d/comm", pid);
        if (read_first_line(p, comm, sizeof(comm))) {
            for (int i = 0; kTerms[i].comm; i++)
                if (!strcmp(comm, kTerms[i].comm)) {
                    snprintf(buf, n, "%s", kTerms[i].name);
                    return true;
                }
        }
        char stat[512];
        snprintf(p, sizeof(p), "/proc/%d/stat", pid);
        if (!read_text_file(p, stat, sizeof(stat)))
            break;
        char *rp = strrchr(stat, ')');
        int ppid = 0;
        if (!rp || sscanf(rp + 1, " %*c %d", &ppid) != 1 || ppid <= 1)
            break;
        pid = ppid;
    }

    /* environment fallbacks */
    struct { const char *env; const char *name; } envMap[] = {
        {"WT_SESSION", "Windows Terminal"},
        {"KONSOLE_DBUS_SESSION", "Konsole"},
        {"KONSOLE_VERSION", "Konsole"},
        {"ALACRITTY_WINDOW_ID", "Alacritty"},
        {"KITTY_WINDOW_ID", "kitty"},
        {"GHOSTTY_RESOURCES_DIR", "Ghostty"},
        {"WEZTERM_EXECUTABLE", "WezTerm"},
        {"ITERM_SESSION_ID", "iTerm2"},
        {NULL, NULL},
    };
    for (int i = 0; envMap[i].env; i++) {
        const char *v = getenv(envMap[i].env);
        if (v && v[0]) {
            snprintf(buf, n, "%s", envMap[i].name);
            return true;
        }
    }
    const char *tp = getenv("TERM_PROGRAM");
    if (tp && tp[0]) {
        if (!strcmp(tp, "Apple_Terminal"))
            snprintf(buf, n, "Apple Terminal");
        else if (!strcasecmp(tp, "vscode"))
            snprintf(buf, n, "VS Code");
        else
            snprintf(buf, n, "%s", tp);
        return true;
    }
    if (getenv("TMUX")) {
        snprintf(buf, n, "tmux");
        return true;
    }
    if (getenv("STY")) {
        snprintf(buf, n, "screen");
        return true;
    }
    const char *term = getenv("TERM");
    if (term && term[0]) {
        if (!strncmp(term, "xterm", 5)) {
            snprintf(buf, n, "xterm");
            return true;
        }
        if (!strncmp(term, "alacritty", 9)) {
            snprintf(buf, n, "Alacritty");
            return true;
        }
        if (!strncmp(term, "kitty", 5)) {
            snprintf(buf, n, "kitty");
            return true;
        }
        if (!strncmp(term, "foot", 4)) {
            snprintf(buf, n, "foot");
            return true;
        }
        if (!strncmp(term, "rxvt", 4)) {
            snprintf(buf, n, "URxvt");
            return true;
        }
        if (!strncmp(term, "screen", 6)) {
            snprintf(buf, n, "screen");
            return true;
        }
        if (!strncmp(term, "tmux", 4)) {
            snprintf(buf, n, "tmux");
            return true;
        }
    }
    if (getenv("VTE_VERSION")) {
        snprintf(buf, n, "VTE");
        return true;
    }
    return false;
}

static bool det_cpu(char *buf, size_t n, const Options *o)
{
    FILE *fp = fopen("/proc/cpuinfo", "r");
    if (!fp)
        return false;
    char line[1024];
    char model[256] = "";
    while (fgets(line, sizeof(line), fp)) {
        if (!strncmp(line, "model name", 10) || !strncmp(line, "Model", 5) ||
            !strncmp(line, "Processor", 9)) {
            char *c = strchr(line, ':');
            if (c) {
                snprintf(model, sizeof(model), "%s", c + 1);
                str_trim(model);
                if (model[0])
                    break;
            }
        }
    }
    fclose(fp);
    if (!model[0])
        snprintf(model, sizeof(model), "Unknown");

    long cores = sysconf(_SC_NPROCESSORS_ONLN);
    if (cores < 1)
        cores = 1;

    char freq[64] = "";
    char tmp[64];
    if (read_first_line("/sys/devices/system/cpu/cpu0/cpufreq/"
                        "scaling_max_freq", tmp, sizeof(tmp))) {
        double khz = strtod(tmp, NULL);
        if (khz > 0) {
            bool space = o->freqSpace == SPACE_ALWAYS;
            if (o->freqSpace == SPACE_NEVER)
                space = false;
            if (o->freqSpace == SPACE_DEFAULT)
                space = false; /* "4.10GHz" */
            snprintf(freq, sizeof(freq), " @ %.*f%sGHz", o->freqNdigits,
                     khz / 1e6, space ? " " : "");
        }
    }

    snprintf(buf, n, "%s (%ld)%s", model, cores, freq);
    return true;
}

static bool det_gpu(char *buf, size_t n, const Options *o)
{
    (void)o;
    if (!which_bin("lspci"))
        return false;
    char out[8192];
    if (run_cmd("lspci 2>/dev/null", out, sizeof(out)) != 0)
        return false;

    buf[0] = '\0';
    char *save = NULL;
    for (char *line = strtok_r(out, "\n", &save); line;
         line = strtok_r(NULL, "\n", &save)) {
        const char *kind = NULL;
        if (strstr(line, "VGA compatible controller: "))
            kind = "VGA compatible controller: ";
        else if (strstr(line, "3D controller: "))
            kind = "3D controller: ";
        else if (strstr(line, "Display controller: "))
            kind = "Display controller: ";
        if (!kind)
            continue;
        char *p = strstr(line, kind);
        char *name = p + strlen(kind);
        char *rev = strstr(name, " (rev ");
        char gpu[256];
        size_t gl = rev ? (size_t)(rev - name) : strlen(name);
        if (gl >= sizeof(gpu))
            gl = sizeof(gpu) - 1;
        memcpy(gpu, name, gl);
        gpu[gl] = '\0';
        str_trim(gpu);
        if (!gpu[0])
            continue;
        size_t l = strlen(buf);
        if (l)
            snprintf(buf + l, n - l, ", %s", gpu);
        else
            snprintf(buf + l, n - l, "%s", gpu);
    }
    return buf[0] != '\0';
}

static bool det_memory(char *buf, size_t n, const Options *o)
{
    double total = meminfo_value("MemTotal:");
    double avail = meminfo_value("MemAvailable:");
    if (total < 0)
        return false;
    if (avail < 0) {
        double free_ = meminfo_value("MemFree:");
        double buffers = meminfo_value("Buffers:");
        double cached = meminfo_value("Cached:");
        double srecl = meminfo_value("SReclaimable:");
        avail = (free_ > 0 ? free_ : 0) + (buffers > 0 ? buffers : 0) +
                (cached > 0 ? cached : 0) + (srecl > 0 ? srecl : 0);
    }
    double used = total - avail;
    if (used < 0)
        used = 0;

    unsigned long long utotal = (unsigned long long)(total * 1024.0);
    unsigned long long uused = (unsigned long long)(used * 1024.0);
    char a[64], b[64];
    human_size(a, sizeof(a), uused, o);
    human_size(b, sizeof(b), utotal, o);
    double pct = utotal ? (double)uused * 100.0 / (double)utotal : 0;
    snprintf(buf, n, "%s / %s", a, b);
    append_pct(buf, n, pct, false, o);
    return true;
}

static bool det_swap(char *buf, size_t n, const Options *o)
{
    double total = meminfo_value("SwapTotal:");
    double free_ = meminfo_value("SwapFree:");
    if (total <= 0)
        return false;
    double used = total - (free_ > 0 ? free_ : 0);
    if (used < 0)
        used = 0;

    char a[64], b[64];
    human_size(a, sizeof(a), (unsigned long long)(used * 1024.0), o);
    human_size(b, sizeof(b), (unsigned long long)(total * 1024.0), o);
    snprintf(buf, n, "%s / %s", a, b);
    append_pct(buf, n, used * 100.0 / total, false, o);
    return true;
}

static bool fs_wanted(const char *fs)
{
    static const char *ok[] = {"ext2", "ext3", "ext4", "btrfs", "xfs",
        "f2fs", "vfat", "exfat", "ntfs", "ntfs3", "erofs", "jfs",
        "reiserfs", "fuseblk", "zfs", NULL};
    for (int i = 0; ok[i]; i++)
        if (!strcmp(fs, ok[i]))
            return true;
    return false;
}

static bool det_disk(char *buf, size_t n, const Options *o)
{
    FILE *fp = fopen("/proc/mounts", "r");
    if (!fp)
        return false;

    char devs[16][128];
    int ndev = 0;
    buf[0] = '\0';

    char line[1024];
    while (fgets(line, sizeof(line), fp)) {
        char dev[256] = "", mnt[256] = "", fs[64] = "";
        if (sscanf(line, "%255s %255s %63s", dev, mnt, fs) != 3)
            continue;
        if (strncmp(dev, "/dev/", 5) != 0)
            continue;
        if (!fs_wanted(fs))
            continue;
        if (!strcmp(mnt, "/boot") || !strncmp(mnt, "/boot/", 6))
            continue;

        bool dup = false;
        for (int i = 0; i < ndev; i++)
            if (!strcmp(devs[i], dev)) {
                dup = true;
                break;
            }
        if (dup)
            continue;
        if (ndev < 16)
            snprintf(devs[ndev++], 128, "%s", dev);

        struct statvfs st;
        if (statvfs(mnt, &st) != 0 || st.f_blocks == 0)
            continue;
        unsigned long long total =
            (unsigned long long)st.f_blocks * st.f_frsize;
        unsigned long long avail =
            (unsigned long long)st.f_bavail * st.f_frsize;
        unsigned long long used = total > avail ? total - avail : 0;
        if (total == 0)
            continue;

        char a[64], b[64];
        human_size(a, sizeof(a), used, o);
        human_size(b, sizeof(b), total, o);
        double pct = (double)used * 100.0 / (double)total;

        char one[1024];
        snprintf(one, sizeof(one), "(%s) %s / %s", mnt, a, b);
        append_pct(one, sizeof(one), pct, false, o);

        size_t l = strlen(buf);
        if (l)
            snprintf(buf + l, n - l, ", %s", one);
        else
            snprintf(buf + l, n - l, "%s", one);
    }
    fclose(fp);
    return buf[0] != '\0';
}

static bool det_battery(char *buf, size_t n, const Options *o)
{
    DIR *dp = opendir("/sys/class/power_supply");
    if (!dp)
        return false;

    buf[0] = '\0';
    struct dirent *e;
    while ((e = readdir(dp))) {
        if (e->d_name[0] == '.')
            continue;
        char base[300], type[64] = "";
        snprintf(base, sizeof(base), "/sys/class/power_supply/%s",
                 e->d_name);
        char p[340];
        snprintf(p, sizeof(p), "%s/type", base);
        if (!read_first_line(p, type, sizeof(type)))
            continue;
        str_trim(type);
        if (strcmp(type, "Battery") != 0)
            continue;

        snprintf(p, sizeof(p), "%s/capacity", base);
        char cap[32];
        if (!read_first_line(p, cap, sizeof(cap)))
            continue;
        double pct = strtod(cap, NULL);

        snprintf(p, sizeof(p), "%s/status", base);
        char status[64] = "";
        read_first_line(p, status, sizeof(status));
        str_trim(status);

        char one[512] = "";
        bool wantNum = pct_wants_number(o);
        if (wantNum || !pct_wants_bar(o)) {
            char num[128];
            fmt_percent_number(num, sizeof(num), pct, false, o, wantNum);
            snprintf(one, sizeof(one), "%s", num);
        }
        if (pct_wants_bar(o)) {
            char bar[256];
            fmt_percent_bar(bar, sizeof(bar), pct, false, o, true);
            size_t l = strlen(one);
            snprintf(one + l, sizeof(one) - l, "%s%s", l ? " " : "", bar);
        }
        if (status[0]) {
            size_t l = strlen(one);
            snprintf(one + l, sizeof(one) - l, " (%s)", status);
        }

        size_t l = strlen(buf);
        if (l)
            snprintf(buf + l, n - l, ", %s", one);
        else
            snprintf(buf + l, n - l, "%s", one);
    }
    closedir(dp);
    return buf[0] != '\0';
}

static bool det_locale(char *buf, size_t n, const Options *o)
{
    (void)o;
    const char *v = getenv("LC_ALL");
    if (!v || !v[0])
        v = getenv("LC_CTYPE");
    if (!v || !v[0])
        v = getenv("LANG");
    if (!v || !v[0])
        return false;
    snprintf(buf, n, "%s", v);
    return true;
}

static bool det_init(char *buf, size_t n, const Options *o)
{
    (void)o;
    char comm[64];
    if (!read_first_line("/proc/1/comm", comm, sizeof(comm)))
        return false;
    str_trim(comm);
    if (!comm[0])
        return false;
    if (!strcmp(comm, "systemd"))
        snprintf(buf, n, "systemd");
    else if (!strcmp(comm, "openrc-init"))
        snprintf(buf, n, "OpenRC");
    else if (!strcmp(comm, "runit"))
        snprintf(buf, n, "runit");
    else if (!strcmp(comm, "s6-svscan"))
        snprintf(buf, n, "s6");
    else if (!strcmp(comm, "init"))
        snprintf(buf, n, "SysVinit");
    else if (!strcmp(comm, "busybox"))
        snprintf(buf, n, "BusyBox init");
    else
        snprintf(buf, n, "%s", comm);
    return true;
}

/* ------------------------------------------------------------------ */
/* registry                                                            */
/* ------------------------------------------------------------------ */

static const Module kModules[] = {
    {"title", "user@host title line", NULL, det_title},
    {"separator", "line under the title", NULL, NULL},
    {"os", "operating system distribution", "\uf17c", det_os},
    {"host", "hostname and hardware model", "\uf109", det_host},
    {"kernel", "kernel release", "\uf31a", det_kernel},
    {"uptime", "time since boot", "\uf017", det_uptime},
    {"packages", "installed packages per manager", "\uf1c7",
     det_packages},
    {"shell", "current shell and version", "\uf120", det_shell},
    {"display", "monitor resolution", "\uf108", det_display},
    {"de", "desktop environment", "\uf1fc", det_de},
    {"wm", "window manager", "\uf24d", det_wm},
    {"terminal", "terminal emulator", "\uf121", det_terminal},
    {"cpu", "processor model, cores and frequency", "\uf2db", det_cpu},
    {"gpu", "graphics processor(s)", "\uf26b", det_gpu},
    {"memory", "RAM usage", "\uf233", det_memory},
    {"swap", "swap usage", "\uf0ec", det_swap},
    {"disk", "disk usage per mount", "\uf1e6", det_disk},
    {"battery", "battery level and status", "\uf240", det_battery},
    {"locale", "language and encoding", "\uf0ac", det_locale},
    {"initsystem", "init system (PID 1)", "\uf011", det_init},
    {"break", "empty line", NULL, NULL},
};

#define NMODULES ((int)(sizeof(kModules) / sizeof(kModules[0])))

const Module *module_find(const char *key)
{
    if (!key)
        return NULL;
    for (int i = 0; i < NMODULES; i++)
        if (!strcmp(kModules[i].key, key))
            return &kModules[i];
    return NULL;
}

int module_count(void)
{
    return NMODULES;
}

const Module *module_at(int i)
{
    return (i >= 0 && i < NMODULES) ? &kModules[i] : NULL;
}

/* ------------------------------------------------------------------ */

static bool key_disabled(const Options *o, const char *key)
{
    if (!o->structureDisabled[0])
        return false;
    char buf[512];
    snprintf(buf, sizeof(buf), "%s", o->structureDisabled);
    for (char *tok = strtok(buf, ";,:"); tok; tok = strtok(NULL, ";,:"))
        if (!strcmp(tok, key))
            return true;
    return false;
}

static double now_ms(void)
{
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec * 1000.0 + ts.tv_nsec / 1e6;
}

int info_detect(const Options *o, Row *rows, int maxRows)
{
    int n = 0;
    char buf[4096];
    char structBuf[2048];
    snprintf(structBuf, sizeof(structBuf), "%s", o->structure);

    /* Manual tokenization on purpose: the module detectors below may use
     * strtok() internally, which would clobber a strtok() loop here. */
    char *p = structBuf;
    while (p && *p && n < maxRows) {
        char *sep = strpbrk(p, ";,:");
        if (sep) {
            *sep = '\0';
        }
        char key[128];
        snprintf(key, sizeof(key), "%.127s", p);
        str_trim(key);
        p = sep ? sep + 1 : NULL;
        if (!key[0])
            continue;

        if (key_disabled(o, key))
            continue;

        const Module *m = module_find(key);
        if (!m)
            continue;

        Row *r = &rows[n];
        memset(r, 0, sizeof(*r));
        snprintf(r->key, sizeof(r->key), "%s", m->key);

        if (!strcmp(m->key, "break")) {
            r->kind = ROW_BREAK;
            n++;
            continue;
        }
        if (!strcmp(m->key, "separator")) {
            r->kind = ROW_SEPARATOR;
            n++;
            continue;
        }
        if (!strcmp(m->key, "title"))
            r->kind = ROW_TITLE;

        if (!m->detect)
            continue;

        double t0 = o->stat ? now_ms() : 0;
        buf[0] = '\0';
        bool ok = m->detect(buf, sizeof(buf), o);
        if (o->stat)
            r->ms = now_ms() - t0;
        if (!ok || !buf[0])
            continue;

        snprintf(r->value, sizeof(r->value), "%s", buf);
        n++;
    }
    return n;
}
