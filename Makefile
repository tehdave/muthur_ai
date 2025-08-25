# MUTHUR Terminal Interface - Build System
# 
# Professional Makefile with dependency tracking and development targets
#
APP=muthur
CFLAGS += -O2 -g -Wall -Wextra -Wshadow -Wconversion -Wdouble-promotion
LDLIBS=-lncursesw -lcurl -lpthread

SRCDIR=src
BUILDDIR=build
BINDIR=bin
SOURCES=$(SRCDIR)/main.c $(SRCDIR)/timing.c $(SRCDIR)/ui_effects.c $(SRCDIR)/text_wrap.c $(SRCDIR)/network.c $(SRCDIR)/session.c $(SRCDIR)/terminal_ui.c
OBJECTS=$(patsubst $(SRCDIR)/%.c,$(BUILDDIR)/%.o,$(SOURCES))
TARGET=$(BINDIR)/$(APP)

# Default target
all: $(TARGET)

# Link the final executable
$(TARGET): $(OBJECTS) | $(BINDIR)
	@echo "Linking $(APP)..."
	$(CC) $(CFLAGS) -o $@ $(OBJECTS) $(LDLIBS)
	@echo "Build complete: $@"

# Compile source files to objects with dependency tracking
$(BUILDDIR)/%.o: $(SRCDIR)/%.c | $(BUILDDIR)
	@echo "Compiling $<..."
	$(CC) $(CFLAGS) -c $< -o $@

# Create build directory
$(BUILDDIR):
	mkdir -p $(BUILDDIR)

# Create bin directory
$(BINDIR):
	mkdir -p $(BINDIR)

# Development targets
run: $(TARGET)
	@echo "Starting MUTHUR..."
	$(TARGET)

debug: CFLAGS += -DDEBUG -g3
debug: clean $(TARGET)
	@echo "Debug build complete"

install: $(TARGET)
	@echo "Installing to /usr/local/bin..."
	sudo cp $(TARGET) /usr/local/bin/
	@echo "Installation complete"

clean:
	@echo "Cleaning build artifacts..."
	rm -rf $(BUILDDIR) $(BINDIR)
	@echo "Clean complete"

# Check for required dependencies
check-deps:
	@echo "Checking dependencies..."
	@pkg-config --exists ncurses || (echo "ERROR: ncurses development libraries not found" && exit 1)
	@pkg-config --exists libcurl || (echo "ERROR: libcurl development libraries not found" && exit 1)
	@echo "All dependencies found"

.PHONY: all run debug install clean check-deps
