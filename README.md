# MUTHUR Terminal Interface

A retro-futuristic AI chat terminal inspired by the MUTHUR computer system from the Alien movie franchise. Experience AI conversations through an authentic 1970s sci-fi terminal interface.

![MUTHUR Screenshot](screenshot.png)

## Features

- 🖥️ **Authentic Terminal Aesthetics** - Green monospace text with vintage CRT feel
- 🎬 **Alien-Inspired Interface** - Boot sequence and UI modeled after the iconic MUTHUR system
- 🎨 **Dynamic Visual Effects** - Glitch effects, laser bars, and text bloom animations
- 🤖 **AI Integration** - Connects to n8n webhooks or compatible AI services
- ⚡ **Real-time Processing** - Asynchronous requests with animated "Collating..." indicator
- 🔧 **Configurable** - SSL settings, endpoints, and visual parameters
- 📱 **Responsive** - Handles terminal resizing and various screen sizes

## Quick Start

### Prerequisites
- Linux/Unix system with ncurses
- libcurl development libraries
- C compiler (gcc recommended)

### Installation
```bash
# Clone the repository
git clone <your-repo-url>
cd muthur-c

# Build the application
make

# Run MUTHUR
./bin/muthur
```

### Configuration
Set environment variables to customize behavior:
```bash
export MUTHUR_ENDPOINT="https://your-n8n-instance.com/webhook/your-id"
export MUTHUR_CTX="You are MUTHUR, the shipboard AI from Alien."
export MUTHUR_INSECURE="1"  # Disable SSL verification if needed
```

## Controls

| Key | Action |
|-----|--------|
| Enter | Send message to AI |
| F2 | Drop to shell |
| F4 | Trigger manual glitch effect |
| F10 | Exit program |
| Backspace | Delete characters |

## Architecture

The codebase is modularly organized:

- `src/main.c` - Main program and event loop
- `src/config.h` - Configuration constants and parameters
- `src/timing.c/h` - High-precision timing utilities
- `src/ui_effects.c/h` - Visual effects (glitch, laser, bloom)
- `src/text_wrap.c/h` - Text processing and display management
- `src/network.c/h` - HTTP networking and JSON processing
- `src/session.c/h` - Session management and payload construction
- `src/terminal_ui.c/h` - Terminal interface and input handling

## Development

### Building
```bash
make clean && make    # Clean build
make run             # Build and run
```

### Customization
- Modify `src/config.h` for timing, colors, and text
- Adjust visual effects in `src/ui_effects.c`
- Customize boot sequence in `src/main.c`

## License

Open source - feel free to modify and distribute.

## Credits

Built with assistance from GitHub Copilot. Inspired by the MUTHUR computer system from Ridley Scott's Alien (1979).
