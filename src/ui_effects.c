#include <ncurses.h>
#include <stdlib.h>
#include <string.h>
#include "ui_effects.h"
#include "timing.h"
#include "config.h"

void laser_bar_row(int y, int left_x, int right_x, long step_us, int tail, short pair_fg) {
    if(y < 0 || y >= LINES) return;
    if(left_x < 0) left_x = 0;
    if(right_x >= COLS) right_x = COLS - 1;
    attr_t save; short save_pair; attr_get(&save, &save_pair, NULL);
    if(pair_fg) color_set(pair_fg, NULL);

    for(int head = right_x; head >= left_x - tail; --head) {
        int cleanup = head + tail;
        if(cleanup >= left_x && cleanup <= right_x) {
            attrset(A_NORMAL); mvaddch(y, cleanup, ' ');
        }
        for(int t = 0; t < tail; ++t) {
            int x = head + t;
            if(x < left_x || x > right_x) continue;
            attrset(A_NORMAL);
            if(pair_fg) color_set(pair_fg, NULL);
            if(t == 0) attron(A_BOLD);
            else if(t > 2) attron(A_DIM);
            mvaddch(y, x, ACS_HLINE);
        }
        refresh();
        sleep_us(step_us);
    }
    attrset(A_NORMAL);
    mvhline(y, left_x, ' ', right_x - left_x + 1);
    refresh();
    attr_set(save, save_pair, NULL);
}

void draw_bloom_line(int y, int x, const char *s, long step_us) {
    int n = (int)strlen(s);
    attr_t save; short save_pair; attr_get(&save, &save_pair, NULL);
    attron(A_DIM); mvaddnstr(y, x, s, n); attroff(A_DIM); refresh();
    for(int i = 0; i < n; ++i) {
        attron(A_BOLD);
        mvaddnstr(y, x + i, &s[i], 1);
        attroff(A_BOLD);
        if(i - 2 >= 0) mvaddnstr(y, x + i - 2, &s[i - 2], 1);
        refresh(); sleep_us(step_us);
    }
    mvaddnstr(y, x, s, n);
    refresh();
    attr_set(save, save_pair, NULL);
}

void glitch_region(int y, int x, int w, int h, int bursts, long hold_us) {
    if (w <= 0 || h <= 0) return;

    // Clamp to screen
    if (y < 0) { h += y; y = 0; }
    if (x < 0) { w += x; x = 0; }
    if (y + h > LINES) h = LINES - y;
    if (x + w > COLS)  w = COLS - x;
    if (w <= 0 || h <= 0) return;

    // Snapshot original screen contents (chars + attrs)
    chtype *snap = (chtype*)malloc((size_t)w * (size_t)h * sizeof(chtype));
    if (!snap) return;
    for (int row = 0; row < h; ++row)
        for (int col = 0; col < w; ++col)
            snap[row * w + col] = mvinch(y + row, x + col);

    static const char GLYPHS[] = GLITCH_CHARS;
    int glyphs = (int)sizeof(GLYPHS) - 1;

    for (int b = 0; b < bursts; ++b) {
        int gy = y + (h > 0 ? rand() % h : 0);
        int gw = 3 + rand() % (w > 8 ? 8 : (w > 3 ? w - 1 : 1));
        int gx = x + (w > gw ? rand() % (w - gw) : 0);

        attron(A_REVERSE);
        for (int i = 0; i < gw; ++i) {
            unsigned char uc = (unsigned char)GLYPHS[rand() % glyphs];
            mvaddch(gy, gx + i, (chtype)uc);
        }
        attroff(A_REVERSE);
        refresh();
        sleep_us(hold_us);

        // restore touched span
        for (int i = 0; i < gw; ++i) {
            int sx = gx + i - x;
            int sy = gy - y;
            if (sx >= 0 && sx < w && sy >= 0 && sy < h)
                mvaddch(gy, gx + i, snap[sy * w + sx]);
        }
        refresh();
        sleep_us(GLITCH_RESTORE_US);
    }

    // Full restore
    for (int row = 0; row < h; ++row)
        for (int col = 0; col < w; ++col)
            mvaddch(y + row, x + col, snap[row * w + col]);
    refresh();
    free(snap);
}
