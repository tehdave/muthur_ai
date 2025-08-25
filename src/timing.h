/**
 * MUTHUR Terminal Interface - Timing Module Header
 * 
 * Function declarations for high-precision timing utilities.
 * All functions work with microsecond precision for smooth animations.
 */

#ifndef TIMING_H
#define TIMING_H

/**
 * Get current monotonic time in microseconds
 * @return Current time in microseconds since an arbitrary epoch
 */
long long now_us(void);

/**
 * Sleep for specified number of microseconds
 * @param us Number of microseconds to sleep
 */
void sleep_us(long long us);

/**
 * Calculate a future timestamp for event scheduling
 * @param min_sec Minimum seconds in the future
 * @param max_sec Maximum seconds in the future
 * @return Future timestamp in microseconds
 */
long long future_after_seconds(int min_sec, int max_sec);

#endif // TIMING_H
