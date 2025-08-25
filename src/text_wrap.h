#ifndef TEXT_WRAP_H
#define TEXT_WRAP_H

#include <ncurses.h>

// Text wrapping structure
typedef struct { 
    char **lines; 
    int count; 
} Wrapped;

// Function declarations
void free_wrapped(Wrapped w);
Wrapped wrap_text(const char *s, int width);
void print_user_wrapped(const char *s, short pair_fg);
void render_muthur_reply_wrapped(const char *text, short pair_fg);
void sanitize_for_wrap(char *s);

// Output region management
extern int content_top, content_bot, out_y;
void set_output_region(int top, int bot);
void advance_line(void);

#endif // TEXT_WRAP_H
