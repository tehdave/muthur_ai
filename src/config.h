/**
 * MUTHUR Terminal Interface - Configuration Header
 * 
 * Central configuration file containing all compile-time constants,
 * timing parameters, display text, and system settings for the
 * MUTHUR AI terminal interface.
 * 
 * This file defines the personality and behavior of the system,
 * from boot messages to visual effect timings. Modify these values
 * to customize the MUTHUR experience.
 * 
 * Sections:
 * - Configuration defines (networking, sessions, system commands)
 * - System info defines (version, hardware simulation)
 * - Timing configuration (all animation and effect timings)
 * - Display configuration (UI text, prefixes, status bar)
 * - Network configuration (HTTP, SSL, JSON handling)
 * - Glitch effect configuration (visual distortion parameters)
 * - Color configuration (terminal color scheme)
 * - Environment variables (runtime overrides)
 * - JSON field names (AI service response parsing)
 */

#ifndef CONFIG_H
#define CONFIG_H

// ---- Configuration defines -------------------------------------------------
// Core system configuration - networking, sessions, and external commands
#define DEFAULT_ENDPOINT_URL     "https://n8n.server.home.arpa/webhook/ee5ad3d6-0326-4907-a23d-3abd7b01bac5"
#define DEFAULT_CONTEXT          "[context:general]\nRegular conversation."
#define UUID_PROC_PATH           "/proc/sys/kernel/random/uuid"     // Linux UUID source
#define SESSION_ID_LENGTH        37                                 // Standard UUID length
#define AUTH_HEADER_MAX          1024                               // Max authorization header size
#define SHELL_COMMAND            "su -l -c bash"                   // Command for F2 shell access

// ---- System info defines ---------------------------------------------------
// Simulated hardware specifications displayed during boot sequence
// These create the illusion of a futuristic spaceship computer system
#define MUTHUR_VERSION           "2077"                            // System version
#define MUTHUR_REVISION          "12.4.88"                         // Firmware revision
#define FIRMWARE_BUILD_DATE      "2177-04-03 05:22:14 GST"        // Build timestamp
#define CPU_MODEL                "NX-7 Neural Processing Unit"     // Processor model
#define CPU_FREQUENCY            "52.3 THz"                        // Clock speed
#define MEMORY_SIZE              "131072 TB ECC"                   // RAM capacity
#define BOOT_DEVICE              "Vector Archive RAID-72 Array (Online)"  // Storage device

// ---- Timing configuration --------------------------------------------------
// All timing values are in microseconds for precise control of animations
// Adjust these to change the pace and feel of the interface
#define SWEEP_TAIL               10                                 // Laser bar trail length
#define SWEEP_STEP_US            1200L                              // Laser bar animation speed
#define BLOOM_STEP_US            12000L                             // Text bloom effect speed
#define INPUT_MAX                512                                // Maximum input line length
#define LOADER_FRAME_US          180000L      // 0.18s per "Collating" dot frame
#define MAIN_TICK_US             50000L       // ~20 FPS main loop for timed glitch checks
#define BOOT_LINE_DELAY_US       120000L      // Delay between boot messages
#define GLITCH_MIN_SECONDS       15           // Minimum seconds between auto-glitches
#define GLITCH_MAX_SECONDS       60           // Maximum seconds between auto-glitches
#define GLITCH_HOLD_US           28000L       // Individual glitch effect duration
#define IDLE_SLEEP_US            10000L       // Main loop idle sleep (CPU optimization)
#define WORKER_SLEEP_US          20000L       // Network thread sleep interval
#define GLITCH_RESTORE_US        6000L        // Time between glitch bursts

// ---- display configuration ------------------------------------------------
#define PROMPT_TEXT              "> "
#define PROMPT_COLUMN            2
#define USER_PREFIX              "YOU: "
#define MUTHUR_PREFIX            "MU/TH/UR: "
#define COLLATING_TEXT           "MU/TH/UR: Collating"
#define ERROR_PREFIX             "[error contacting Jill Core] "
#define ERROR_COLUMN             32
#define STATUS_BAR_TEXT          ""                   // Now dynamically generated
#define SESSION_PREFIX           "Session ID: "
#define SID_DISPLAY_PREFIX       "SID: "
#define SID_DISPLAY_SUFFIX       "…"
#define SID_TRUNCATE_LENGTH      8
#define SSL_STATUS_ENABLED       "SSL: Enabled"
#define SSL_STATUS_DISABLED      "SSL: Disabled"
#define THINKING_INDICATOR       "Collating"

// ---- network configuration ------------------------------------------------
#define HTTP_TIMEOUT_SECONDS     60L
#define CONTENT_TYPE_JSON        "Content-Type: application/json"
#define AUTH_HEADER_PREFIX       "Authorization: Bearer "
#define MIN_TEXT_WIDTH           4
#define JSON_INITIAL_CAPACITY    256
#define CURL_RESPONSE_MIN_OK     200
#define CURL_RESPONSE_MAX_OK     299
#define SSL_VERIFY_DISABLED      1            // Set to 1 to disable SSL verification by default

// ---- glitch effect configuration -------------------------------------------
#define GLITCH_CHARS             "/\\|_#=-+@"
#define GLITCH_MIN_WIDTH         3
#define GLITCH_MAX_WIDTH         8
#define GLITCH_MIN_BURSTS        2
#define GLITCH_MAX_BURSTS        3

// ---- color configuration ---------------------------------------------------
#define GREEN_COLOR_INDEX        10
#define GREEN_RGB_VALUE          1000
#define COLOR_PAIR_GREEN         1

// ---- environment variables ------------------------------------------------
#define ENV_SESSIONID            "MUTHUR_SESSIONID"
#define ENV_AUTH                 "MUTHUR_AUTH"
#define ENV_ENDPOINT             "MUTHUR_ENDPOINT"
#define ENV_INSECURE             "MUTHUR_INSECURE"
#define ENV_CTX                  "MUTHUR_CTX"

// ---- JSON field names -----------------------------------------------------
#define JSON_FIELD_OUTPUT        "\"output\""
#define JSON_FIELD_REPLY         "\"reply\""
#define JSON_FIELD_MESSAGE       "\"message\""

#endif // CONFIG_H
