/**
 * MUTHUR Terminal Interface - Terminal UI Module Header
 * 
 * Terminal interface management including input handling, status bar,
 * and color system initialization.
 */

#ifndef TERMINAL_UI_H
#define TERMINAL_UI_H

#include <ncurses.h>

/**
 * Redraw the input line with current buffer content
 * Handles text scrolling for long input lines
 * 
 * @param input_y Row number for the input line
 * @param ibuf Input buffer containing user text
 * @param ilen Current length of input text
 */
void redraw_input(int input_y, const char *ibuf, int ilen);

/**
 * Draw the dynamic status bar with session info and activity indicator
 * Shows session ID, SSL status, and optional "Collating..." animation
 * 
 * @param pair_fg Color pair for styling
 * @param session_id Current session identifier
 * @param ssl_disabled Whether SSL verification is disabled
 * @param dot_count Number of dots for animation (0 = no animation)
 */
void draw_status_bar(short pair_fg, const char *session_id, int ssl_disabled, int dot_count);

/**
 * Initialize color system for terminal
 * Sets up green color scheme and returns color pair ID
 * 
 * @return Color pair ID for foreground text, 0 if colors not available
 */
short init_colors(void);

/**
 * Reinitialize colors after terminal operations
 * Used when returning from shell or other external programs
 * 
 * @param pair_fg Pointer to color pair variable to update
 */
void reinit_colors(short *pair_fg);

#endif // TERMINAL_UI_H
