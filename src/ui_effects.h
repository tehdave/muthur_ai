/**
 * MUTHUR Terminal Interface - UI Effects Module Header
 * 
 * Visual effects system for creating retro-futuristic terminal animations.
 * Includes glitch effects, laser bars, and text bloom animations.
 */

#ifndef UI_EFFECTS_H
#define UI_EFFECTS_H

#include <ncurses.h>

/**
 * Draw animated laser bar sweep effect across a row
 * Creates a sci-fi scanning line effect
 * 
 * @param y Row to draw the laser bar on
 * @param left_x Starting column
 * @param right_x Ending column
 * @param step_us Microseconds between animation steps
 * @param tail Length of the trailing effect
 * @param pair_fg Color pair to use for the effect
 */
void laser_bar_row(int y, int left_x, int right_x, long step_us, int tail, short pair_fg);

/**
 * Draw text with bloom animation effect
 * Characters appear one by one with a glowing effect
 * 
 * @param y Row to draw text on
 * @param x Starting column
 * @param s Text to draw with bloom effect
 * @param step_us Microseconds between character reveals
 */
void draw_bloom_line(int y, int x, const char *s, long step_us);

/**
 * Create random glitch effect in a screen region
 * Simulates data corruption and electronic interference
 * 
 * @param y Starting row of the region
 * @param x Starting column of the region
 * @param w Width of the region
 * @param h Height of the region
 * @param bursts Number of glitch bursts to apply
 * @param hold_us Duration to hold each glitch frame (microseconds)
 */
void glitch_region(int y, int x, int w, int h, int bursts, long hold_us);

#endif // UI_EFFECTS_H
