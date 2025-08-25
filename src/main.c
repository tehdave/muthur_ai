/**
 * MUTHUR Terminal Interface - Main Program
 * 
 * A retro-futuristic AI chat terminal inspired by the MUTHUR computer system
 * from the Alien movie franchise. Provides a sci-fi themed interface for
 * communicating with AI models via n8n webhooks.
 * 
 * Features:
 * - Authentic 1970s terminal aesthetics with green monospace text
 * - Animated boot sequence with system diagnostics
 * - Real-time glitch effects and visual distortions
 * - Cycling "Collating..." indicator during AI processing
 * - Dynamic status bar with session info and SSL status
 * - Smooth scrolling chat interface with proper text wrapping
 * - Function key shortcuts for shell access and manual effects
 * 
 * Key Controls:
 * - Enter: Send message to AI
 * - F2: Drop to shell
 * - F4: Trigger manual glitch effect
 * - F10: Exit program
 * 
 * Author: Built with GitHub Copilot assistance
 * License: Open source
 */

#define _XOPEN_SOURCE 700
#include <locale.h>
#include <ncurses.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <curl/curl.h>
#include <pthread.h>

#include "config.h"
#include "timing.h"
#include "ui_effects.h"
#include "text_wrap.h"
#include "network.h"
#include "session.h"
#include "terminal_ui.h"

// ---- Boot sequence text - displayed during startup -------------------------
// These messages emulate a spaceship computer's diagnostic sequence
static const char *boot_lines[] = {
  "MUTHUR " MUTHUR_VERSION " Shipboard Mainframe — Rev " MUTHUR_REVISION,
  "Firmware Build Date: " FIRMWARE_BUILD_DATE,
  "Primary Core ID: " CPU_MODEL " @ " CPU_FREQUENCY,
  "Memory Test: " MEMORY_SIZE " — OK",
  "Boot Device: " BOOT_DEVICE,
  "-----------------------------------------------",
  "[OK] Initializing core subsystems...",
  "[OK] Mounting memory volumes...",
  "[OK] Vector hash engine warmup...",
  "[OK] GPU telemetry handshake...",
  "[OK] Persona matrix online...",
  "[OK] Comms channel established...",
};

// ---- Main Program Entry Point ----------------------------------------------
/**
 * Main function - initializes the terminal interface and runs the event loop
 * 
 * Program flow:
 * 1. Initialize ncurses, networking, and random number generator
 * 2. Set up colors and terminal layout
 * 3. Generate session ID and load context from environment
 * 4. Display animated boot sequence
 * 5. Enter main event loop for user interaction
 * 6. Handle keyboard input, AI communication, and visual effects
 * 7. Clean up resources on exit
 */
int main(void){
    // Initialize core libraries and systems
    setlocale(LC_ALL,""); srand((unsigned)time(NULL)); curl_global_init(CURL_GLOBAL_DEFAULT);
    
    // Set up ncurses terminal interface
    initscr(); noecho(); cbreak(); keypad(stdscr,TRUE); curs_set(0);
    nodelay(stdscr, TRUE); // non-blocking input so we can time glitches
    
    // Initialize color scheme and calculate layout dimensions
    short pair_fg = init_colors();
    int input_y=LINES-1, status_y=LINES-2;
    set_output_region(0,status_y-1);

    // Session management and context setup
    char session_id[SESSION_ID_LENGTH]={0}; gen_session_id(session_id);
    const char *ctx=getenv(ENV_CTX);
    if(!ctx||!*ctx) ctx=DEFAULT_CONTEXT;

    // Animated boot sequence - displays system diagnostic messages
    for(int i=0;i<(int)(sizeof(boot_lines)/sizeof(boot_lines[0]));++i){
        if(i%2==0) attron(A_DIM);  // Alternate dimming for visual variety
        mvaddnstr(1+i,2,boot_lines[i],(int)strlen(boot_lines[i]));
        if(i%2==0) attroff(A_DIM); 
        refresh(); 
        sleep_us(BOOT_LINE_DELAY_US);  // Pause between each line
        out_y=1+i+1;
    }
    if(out_y<14) out_y=14;  // Ensure minimum spacing

    // Display session ID after boot sequence
    {
        char boot_sid[80];
        snprintf(boot_sid, sizeof(boot_sid), SESSION_PREFIX "%s", session_id);
        attron(A_DIM);
        mvaddnstr(out_y, 2, boot_sid, (int)strlen(boot_sid));
        attroff(A_DIM);
        refresh();
        advance_line();
    }

    // Initialize status bar and input field
    draw_status_bar(pair_fg, session_id, is_ssl_verification_disabled(), 0);

    // Input buffer for user typing
    char ibuf[INPUT_MAX+1]={0}; int ilen=0;
    redraw_input(input_y,ibuf,ilen);

    // Random glitch effect scheduler for ambient atmosphere
    long long next_glitch_us = future_after_seconds(GLITCH_MIN_SECONDS, GLITCH_MAX_SECONDS);

    // Main event loop - handles all user interaction and visual effects
    long long last_tick = now_us();
    while (1){
        int ch = getch();  // Non-blocking input check
        if (ch != ERR){
            // Process keyboard input
            if (ch == KEY_F(10)) break;  // Exit program

            if (ch == KEY_RESIZE){
                // Handle terminal resize - recalculate layout
                input_y  = LINES - 1;
                status_y = LINES - 2;
                set_output_region(0, status_y - 1);
                draw_status_bar(pair_fg, session_id, is_ssl_verification_disabled(), 0);
                redraw_input(input_y, ibuf, ilen);
                // Reschedule glitch timing to feel natural after resize
                next_glitch_us = future_after_seconds(GLITCH_MIN_SECONDS, GLITCH_MAX_SECONDS);
                continue;
            }

            if (ch=='\n' || ch=='\r'){
                // User pressed Enter - process and send their message
                
                // Capture input text and clear the input buffer immediately
                ibuf[ilen]='\0';
                char *sendtext = (ilen>0) ? strdup(ibuf) : NULL;
                ilen = 0; ibuf[0] = '\0';
                redraw_input(input_y, ibuf, ilen);   // Clear display right away

                if(sendtext && *sendtext){
                    // Display user's message in chat area
                    print_user_wrapped(sendtext, pair_fg);

                    // Prepare space for AI response
                    int y = out_y;
                    mvhline(y,0,' ',COLS);
                    out_y = y;

                    // Build JSON payload for AI request
                    char *payload = build_payload(session_id, sendtext, ctx);
                    free(sendtext); sendtext = NULL;

                    // Start asynchronous network request to AI service
                    WebJob job = {.payload=payload,.reply=NULL,.err=NULL,.rc=-1,.finished=0};
                    pthread_t tid; int thr_ok = (payload && pthread_create(&tid,NULL,webjob_run,&job)==0);

                    // Show animated "Collating..." indicator with cycling dots
                    int dot_count = 1;
                    draw_status_bar(pair_fg, session_id, is_ssl_verification_disabled(), dot_count);
                    long long last_frame = now_us();

                    // Wait for AI response while updating UI
                    while(!job.finished){
                        long long t = now_us();
                        
                        // Update collating indicator with cycling dots periodically
                        if (t - last_frame >= LOADER_FRAME_US){
                            dot_count = (dot_count % 5) + 1;  // cycle 1->2->3->4->5->1...
                            draw_status_bar(pair_fg, session_id, is_ssl_verification_disabled(), dot_count);
                            last_frame = t;
                        }

                        // Apply random glitch effects while waiting for response
                        if (t >= next_glitch_us){
                            int h=content_bot-content_top+1;
                            glitch_region(content_top, 2, COLS-4, h, GLITCH_MIN_BURSTS + rand()%GLITCH_MAX_BURSTS, GLITCH_HOLD_US);
                            next_glitch_us = future_after_seconds(GLITCH_MIN_SECONDS, GLITCH_MAX_SECONDS);
                            // Restore input cursor after glitch effect
                            redraw_input(input_y, ibuf, ilen);
                        }

                        sleep_us(WORKER_SLEEP_US);  // Small delay to prevent CPU spinning
                        if(!thr_ok) break; // Exit if thread didn't start to avoid infinite loop
                    }
                    
                    // Clean up network thread
                    if(thr_ok) pthread_join(tid,NULL);
                    if(payload) free(payload);

                    // Clear collating indicator and prepare to display response
                    draw_status_bar(pair_fg, session_id, is_ssl_verification_disabled(), 0);
                    mvhline(y,0,' ',COLS);
                    out_y = y;

                    // Process AI response
                    int rc = job.rc;
                    char *reply = job.reply;
                    char *err   = job.err;

                    if(rc==0 && reply){
                        // Success - extract and display AI response
                        reply = maybe_extract_text_field(reply);  // Parse JSON response
                        sanitize_for_wrap(reply);  // Clean up text for display

                        // Add MUTHUR prefix to response
                        const char *pfx=MUTHUR_PREFIX;
                        size_t m = strlen(pfx)+strlen(reply)+1;
                        char *line=(char*)malloc(m);
                        if(line){ strcpy(line,pfx); strcat(line,reply); }
                        else     { line=reply; }

                        // Display response with visual effects
                        render_muthur_reply_wrapped(line, pair_fg);

                        // Clean up memory
                        if(line!=reply) free(line);
                        free(reply);
                    }else{
                        // Error - display error message
                        attron(A_DIM);
                        mvaddstr(out_y,2,ERROR_PREFIX);
                        if(err){ mvaddnstr(out_y,ERROR_COLUMN,err,(int)strlen(err)); free(err); }
                        attroff(A_DIM); refresh();
                        advance_line();
                    }
                } else {
                    // User pressed Enter with empty input - just keep going
                }
                continue;
            }else if(ch==KEY_BACKSPACE || ch==127 || ch==8){
                // Handle backspace - remove last character from input
                if(ilen>0){ ilen--; ibuf[ilen]='\0'; }
                redraw_input(input_y,ibuf,ilen);
                continue;
            }else if(ch==KEY_F(2)){
                // F2 - Drop to shell (suspend MUTHUR interface)
                if(pair_fg) attroff(COLOR_PAIR(pair_fg));
                endwin(); (void)system(SHELL_COMMAND);
                // Restore interface after shell exit
                initscr(); noecho(); cbreak(); keypad(stdscr,TRUE); curs_set(0);
                nodelay(stdscr, TRUE);
                reinit_colors(&pair_fg);
                input_y=LINES-1; status_y=LINES-2;
                set_output_region(0,status_y-1);
                draw_status_bar(pair_fg, session_id, is_ssl_verification_disabled(), 0);
                redraw_input(input_y,ibuf,ilen);
                continue;
            }else if(ch==KEY_F(4)){
                // F4 - Manual glitch effect trigger
                int h=content_bot-content_top+1;
                glitch_region(content_top,2,COLS-4,h,GLITCH_MIN_BURSTS + rand()%GLITCH_MAX_BURSTS,GLITCH_HOLD_US);
                redraw_input(input_y,ibuf,ilen);
                // Reschedule next automatic glitch to prevent double-firing
                next_glitch_us = future_after_seconds(GLITCH_MIN_SECONDS, GLITCH_MAX_SECONDS);
                continue;
            }else if(ch>=0 && isprint(ch)){
                // Regular printable character - add to input buffer
                if(ilen<INPUT_MAX){ ibuf[ilen++]=(char)ch; }
                redraw_input(input_y,ibuf,ilen);
                continue;
            }
        }

        // Background tasks - automatic glitch effects for ambience
        long long now = now_us();
        if (now - last_tick >= MAIN_TICK_US){
            if (now >= next_glitch_us){
                // Trigger automatic glitch effect
                int h=content_bot-content_top+1;
                glitch_region(content_top,2,COLS-4,h,GLITCH_MIN_BURSTS + rand()%GLITCH_MAX_BURSTS,GLITCH_HOLD_US);
                next_glitch_us = future_after_seconds(GLITCH_MIN_SECONDS, GLITCH_MAX_SECONDS);
                redraw_input(LINES-1,ibuf,ilen); // Restore input cursor after glitch
            }
            last_tick = now;
        }

        // Small idle sleep to keep CPU usage reasonable
        sleep_us(IDLE_SLEEP_US);
    }

    // Clean shutdown
    endwin(); curl_global_cleanup();
    return 0;
}
