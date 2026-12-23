
#define _POSIX_C_SOURCE 199309L
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <signal.h>
#include <string.h>

#define W 28
#define H 15
#define PI 3.14159265358979323846

volatile sig_atomic_t running = 1;

typedef struct {
    double x, y, z;
} Vec3;

typedef struct {
    int x, y;
    double z;
} Point;

Vec3 vertices[8] = {
    {-1,-1,-1}, {1,-1,-1},
    {1,1,-1}, {-1,1,-1},
    {-1,-1,1}, {1,-1,1},
    {1,1,1}, {-1,1,1}
};

int edges[12][2] = {
    {0,1},{1,2},{2,3},{3,0},
    {4,5},{5,6},{6,7},{7,4},
    {0,4},{1,5},{2,6},{3,7}
};

char grid[H][W];
int shades[H][W];

void stop(int sig) {
    (void)sig;
    running = 0;
}

Point project(Vec3 v, double angle) {
    double ca = cos(angle);
    double sa = sin(angle);
    double cb = cos(angle * 0.7);
    double sb = sin(angle * 0.7);

    double x = v.x * ca - v.z * sa;
    double z = v.x * sa + v.z * ca;
    double y = v.y * cb - z * sb;
    z = v.y * sb + z * cb;

    Point p = {
        (int)(W / 2 + x * 7),
        (int)(H / 2 - y * 3.5),
        (int)(z * 10)
    };

    return p;
}

void plot(int x, int y, int z, char c) {
    if (x < 0 || x >= W || y < 0 || y >= H)
        return;

    grid[y][x] = c;
    shades[y][x] = z > 0 ? 97 : 90;
}

void draw_line(Point a, Point b) {
    int dx = abs(b.x - a.x);
    int dy = abs(b.y - a.y);
    int steps = dx > dy ? dx : dy;

    if (steps == 0) {
        plot(a.x, a.y, a.z, '+');
        return;
    }

    for (int i = 0; i <= steps; i++) {
        double t = (double)i / steps;

        int x = (int)round(a.x + (b.x - a.x) * t);
        int y = (int)round(a.y + (b.y - a.y) * t);
        int z = (int)round(a.z + (b.z - a.z) * t);

        plot(x, y, z, '.');
    }
}

void draw_cube(double angle) {
    memset(grid, ' ', sizeof(grid));
    memset(shades, 90, sizeof(shades));

    Point p[8];

    for (int i = 0; i < 8; i++)
        p[i] = project(vertices[i], angle);

    for (int i = 0; i < 12; i++)
        draw_line(p[edges[i][0]], p[edges[i][1]]);

    for (int i = 0; i < 8; i++)
        plot(p[i].x, p[i].y, p[i].z, '+');
}

int main(void) {
    signal(SIGINT, stop);
    signal(SIGTERM, stop);

    char info[8192] = {0};
    FILE *fp = popen("fastfetch --logo-type none", "r");

    if (fp) {
        size_t used = 0;
        while (used < sizeof(info) - 1) {
            size_t n = fread(info + used, 1,
                             sizeof(info) - 1 - used, fp);
            used += n;
            if (n == 0) break;
        }
        pclose(fp);
    }

    char *lines[100];
    int count = 0;

    char *saveptr;
    char *line = strtok_r(info, "\n", &saveptr);

    while (line && count < 100) {
        lines[count++] = line;
        line = strtok_r(NULL, "\n", &saveptr);
    }

    printf("\033[?25l");
    fflush(stdout);

    double angle = 0;

    while (running) {
        draw_cube(angle);

        int total = count > H ? count : H;
        int offset = (total - H) / 2;

        printf("\033[H\033[2J");

        for (int y = 0; y < total; y++) {
            if (y >= offset && y < offset + H) {
                int row = y - offset;

                for (int x = 0; x < W; x++) {
                    printf("\033[%dm%c", shades[row][x],
                           grid[row][x]);
                }
            } else {
                printf("%*s", W, "");
            }

            printf("\033[0m    ");

            if (y < count)
                printf("%s", lines[y]);

            putchar('\n');
        }

        fflush(stdout);

        angle += 0.045;

        struct timespec delay = {
            .tv_sec = 0,
            .tv_nsec = 60000000
        };

        nanosleep(&delay, NULL);
    }

    printf("\033[0m\033[?25h\n");
    return 0;
}

