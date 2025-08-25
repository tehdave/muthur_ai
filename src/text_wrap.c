#include <ncurses.h>
#include <stdlib.h>
#include <string.h>
#include "text_wrap.h"
#include "ui_effects.h"
#include "config.h"

// Global output region variables
int content_top = 0, content_bot = 0, out_y = 0;

void set_output_region(int top, int bot) {
    content_top = top;
    content_bot = bot;
    out_y = top;
}

void advance_line(void) {
    if (out_y < content_top) out_y = content_top;

    if (out_y >= content_bot) {
        // Use deleteln() and insertln() for clean line-based scrolling
        move(content_top, 0);
        deleteln();  // Remove top line
        move(content_bot, 0);
        insertln();  // Insert blank line at bottom
        mvhline(content_bot, 0, ' ', COLS);  // Ensure it's clean
        out_y = content_bot;
        refresh();
    } else {
        out_y++;
    }
}

void free_wrapped(Wrapped w) { 
    for(int i = 0; i < w.count; ++i) 
        free(w.lines[i]); 
    free(w.lines); 
}

Wrapped wrap_text(const char *s, int width) {
    if(width < MIN_TEXT_WIDTH) width = MIN_TEXT_WIDTH;
    Wrapped w = {0}; 
    int cap = 8;
    w.lines = (char**)malloc((size_t)cap * sizeof(char*));
    if(!w.lines) return w;
    int L = (int)strlen(s); 
    int i = 0;
    
    while(i < L) {
        while(i < L && s[i] == ' ') i++;
        if(i >= L) break;
        int line_start = i, last_space = -1, col = 0;
        while(i < L && col < width) {
            char c = s[i]; 
            if(c == '\n') break;
            if(c == ' ') last_space = i;
            i++; col++;
        }
        int line_end;
        if(i < L && s[i] == '\n') { 
            line_end = i; i++; 
        }
        else if(col >= width && last_space >= line_start) { 
            line_end = last_space; i = last_space + 1; 
        }
        else line_end = i;
        
        int len = line_end - line_start; 
        if(len < 0) len = 0;
        char *line = (char*)malloc((size_t)len + 1);
        memcpy(line, s + line_start, (size_t)len); 
        line[len] = '\0';
        while(len > 0 && line[len - 1] == ' ') line[--len] = '\0';
        
        if(w.count == cap) { 
            cap *= 2; 
            w.lines = (char**)realloc(w.lines, (size_t)cap * sizeof(char*)); 
        }
        w.lines[w.count++] = line;
    }
    return w;
}

void print_user_wrapped(const char *s, short pair_fg) {
    int x = 8, width = COLS - x - 1;
    Wrapped w = wrap_text(s, width);
    for(int li = 0; li < w.count; ++li) {
        mvhline(out_y, 0, ' ', COLS);
        if(li == 0) { 
            attron(A_DIM); 
            mvaddstr(out_y, 2, USER_PREFIX); 
            attroff(A_DIM); 
        }
        if(pair_fg) attron(COLOR_PAIR(pair_fg));
        mvaddnstr(out_y, x, w.lines[li], (int)strlen(w.lines[li]));
        refresh(); 
        advance_line();
    }
    free_wrapped(w);
}

void render_muthur_reply_wrapped(const char *text, short pair_fg) {
    int x = 4, width = COLS - x - 1;
    Wrapped w = wrap_text(text, width);
    for(int li = 0; li < w.count; ++li) {
        int y = out_y;
        laser_bar_row(y, 0, COLS - 1, SWEEP_STEP_US, SWEEP_TAIL, pair_fg);
        mvhline(y, 0, ' ', COLS);
        if(pair_fg) attron(COLOR_PAIR(pair_fg));
        draw_bloom_line(y, x, w.lines[li], BLOOM_STEP_US);
        advance_line();
    }
    free_wrapped(w);
}

void sanitize_for_wrap(char *s) {
    if(!s) return;
    for(char *p = s; *p; ++p) { 
        if(*p == '\r') *p = ' '; 
        else if(*p == '\t') *p = ' '; 
        // Note: \n characters are now properly handled by wrap_text()
    }
}
