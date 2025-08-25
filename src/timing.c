/**
 * MUTHUR Terminal Interface - Timing Module
 * 
 * High-precision timing utilities for animations, effects, and scheduling.
 * Uses POSIX monotonic clock for reliable timing that isn't affected by
 * system clock adjustments.
 * 
 * Functions:
 * - now_us(): Get current time in microseconds
 * - sleep_us(): Sleep for specified microseconds
 * - future_after_seconds(): Calculate future timestamp for scheduling
 * 
 * All timing is done in microseconds for precise animation control.
 */

#define _POSIX_C_SOURCE 199309L
#include <time.h>
#include <stdlib.h>
#include "timing.h"

/**
 * Get current monotonic time in microseconds
 * 
 * Uses CLOCK_MONOTONIC which provides a steady clock that is not affected
 * by system time adjustments. Perfect for measuring intervals and animations.
 * 
 * @return Current time in microseconds since an arbitrary epoch
 */
long long now_us(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (long long)ts.tv_sec * 1000000LL + (long long)ts.tv_nsec / 1000LL;
}

/**
 * Sleep for specified number of microseconds
 * 
 * Provides precise sleep timing using nanosleep(). Handles interruption
 * by signals gracefully by continuing to sleep for the remaining time.
 * 
 * @param us Number of microseconds to sleep
 */
void sleep_us(long long us) {
    struct timespec req = {
        .tv_sec = us / 1000000LL,
        .tv_nsec = (us % 1000000LL) * 1000LL
    };
    struct timespec rem;
    
    // Handle interruption by signals - continue sleeping
    while (nanosleep(&req, &rem) == -1) {
        req = rem;  // Sleep for remaining time
    }
}

/**
 * Calculate a future timestamp for event scheduling
 * 
 * Generates a random time between min_seconds and max_seconds in the future.
 * Used for scheduling random glitch effects and other timed events.
 * 
 * @param min_sec Minimum seconds in the future
 * @param max_sec Maximum seconds in the future
 * @return Future timestamp in microseconds
 */
long long future_after_seconds(int min_sec, int max_sec) {
    int range = max_sec - min_sec;
    int delay = min_sec + (range > 0 ? rand() % range : 0);
    return now_us() + (long long)delay * 1000000LL;
}
