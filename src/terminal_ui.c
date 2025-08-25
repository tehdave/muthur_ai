#include <ncurses.h>
#include <string.h>
#include <stdio.h>
#include "terminal_ui.h"
#include "config.h"

void redraw_input(int input_y, const char *ibuf, int ilen) {
    const int prompt_x = PROMPT_COLUMN;
    const char *prompt = PROMPT_TEXT;
    const int text_x = prompt_x + (int)strlen(prompt);
    int max_w = COLS - text_x - 1;        // avoid terminal autowrap
    if (max_w < 1) max_w = 1;

    int start = 0;
    if (ilen > max_w) start = ilen - max_w;
    int vis_len = ilen - start;
    if (vis_len < 0) vis_len = 0;
    if (vis_len > max_w) vis_len = max_w;

    mvhline(input_y, 0, ' ', COLS);
    mvaddstr(input_y, prompt_x, prompt);
    if (vis_len > 0) mvaddnstr(input_y, text_x, ibuf + start, vis_len);

    int cx = text_x + vis_len;
    if (cx >= COLS) cx = COLS - 1;
    move(input_y, cx);
    refresh();
}

void draw_status_bar(short pair_fg, const char *session_id, int ssl_disabled, int dot_count) {
    int status_y = LINES - 2;
    mvhline(status_y, 0, ' ', COLS);
    
    // Left side: Session ID
    char sidbuf[32]; 
    snprintf(sidbuf, sizeof(sidbuf), SID_DISPLAY_PREFIX "%.*s" SID_DISPLAY_SUFFIX, 
             SID_TRUNCATE_LENGTH, session_id);
    
    // Middle: SSL Status
    const char *ssl_status = ssl_disabled ? SSL_STATUS_DISABLED : SSL_STATUS_ENABLED;
    
    // Right side: Collating indicator with cycling dots (1-5)
    char thinking_text[32] = "";
    if (dot_count > 0) {
        char dots[8] = "";
        int actual_dots = ((dot_count - 1) % 5) + 1;  // cycle 1-5
        for (int i = 0; i < actual_dots && i < 5; i++) {
            strcat(dots, ".");
        }
        // Pad dots to always take same space (5 chars max)
        for (int i = actual_dots; i < 5; i++) {
            strcat(dots, " ");
        }
        snprintf(thinking_text, sizeof(thinking_text), "%s%s", THINKING_INDICATOR, dots);
    }
    
    // Calculate positions
    int sid_len = (int)strlen(sidbuf);
    int ssl_len = (int)strlen(ssl_status);
    int thinking_len = (int)strlen(thinking_text);
    
    // Position SSL status in center
    int ssl_x = (COLS - ssl_len) / 2;
    if (ssl_x < sid_len + 2) ssl_x = sid_len + 2;
    
    // Position thinking indicator on right
    int thinking_x = COLS - thinking_len - 2;
    if (thinking_x < ssl_x + ssl_len + 2) thinking_x = ssl_x + ssl_len + 2;
    
    if (pair_fg) attron(COLOR_PAIR(pair_fg));
    attron(A_DIM);
    
    // Draw session ID on left
    mvaddstr(status_y, 2, sidbuf);
    
    // Draw SSL status in center
    mvaddstr(status_y, ssl_x, ssl_status);
    
    // Draw thinking indicator on right (if active)
    if (dot_count > 0 && thinking_x < COLS - 1) {
        mvaddstr(status_y, thinking_x, thinking_text);
    }
    
    attroff(A_DIM);
    refresh();
}

short init_colors(void) {
    short pair_fg = 0;
    if(has_colors()) { 
        start_color(); 
        use_default_colors(); 
        short g = COLOR_GREEN;
        if(can_change_color()) { 
            if(COLORS > 16) g = GREEN_COLOR_INDEX; 
            init_color(g, 0, GREEN_RGB_VALUE, 0);
        }
        init_pair(COLOR_PAIR_GREEN, g, -1); 
        pair_fg = COLOR_PAIR_GREEN; 
        attron(COLOR_PAIR(pair_fg));
    }
    return pair_fg;
}

void reinit_colors(short *pair_fg) {
    if(has_colors()) {
        start_color(); 
        use_default_colors(); 
        short g = COLOR_GREEN;
        if(can_change_color()) { 
            if(COLORS > 16) g = GREEN_COLOR_INDEX; 
            init_color(g, 0, GREEN_RGB_VALUE, 0); 
        }
        init_pair(COLOR_PAIR_GREEN, g, -1); 
        *pair_fg = COLOR_PAIR_GREEN; 
        attron(COLOR_PAIR(*pair_fg));
    }
}
