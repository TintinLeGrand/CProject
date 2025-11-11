CC = gcc
SRC_DIR = src
BUILD_DIR = build
BIN_DIR = bin
SOURCES = $(wildcard $(SRC_DIR)/*.c)

# Configuration pour Linux (par défaut)
LINUX_TARGET = $(BIN_DIR)/labyrinth
LINUX_OBJECTS = $(patsubst $(SRC_DIR)/%.c,$(BUILD_DIR)/linux/%.o,$(SOURCES))
LINUX_CFLAGS = -Wall -g -Isettings -Ientities
LINUX_LDFLAGS = -lm `sdl2-config --libs`

# Configuration pour Windows
WIN_TARGET = $(BIN_DIR)/labyrinth.exe
WIN_OBJECTS = $(patsubst $(SRC_DIR)/%.c,$(BUILD_DIR)/win/%.o,$(SOURCES))
SDL_PATH = C:/dev/SDL2/x86_64-w64-mingw32
WIN_CFLAGS = -Wall -g -Isettings -Ientities -I"$(SDL_PATH)/include"
WIN_LDFLAGS = -L"$(SDL_PATH)/lib" -lmingw32 -lSDL2main -lSDL2 -lm

.PHONY: all win clean rebuild run

all: $(LINUX_TARGET)

win: $(WIN_TARGET)

# Règles de compilation pour Linux
$(LINUX_TARGET): $(LINUX_OBJECTS) | $(BIN_DIR)
	$(CC) $(LINUX_CFLAGS) -o $@ $^ $(LINUX_LDFLAGS)

$(BUILD_DIR)/linux/%.o: $(SRC_DIR)/%.c | $(BUILD_DIR)/linux
	$(CC) $(LINUX_CFLAGS) -c $< -o $@

# Règles de compilation pour Windows
$(WIN_TARGET): $(WIN_OBJECTS) | $(BIN_DIR)
	$(CC) $(WIN_CFLAGS) -o $@ $^ $(WIN_LDFLAGS)

$(BUILD_DIR)/win/%.o: $(SRC_DIR)/%.c | $(BUILD_DIR)/win
	$(CC) $(WIN_CFLAGS) -c $< -o $@

# Création des répertoires
$(BIN_DIR):
	if not exist $(subst /,\,$(BIN_DIR)) mkdir $(subst /,\,$(BIN_DIR))

$(BUILD_DIR)/linux:
	mkdir -p $(BUILD_DIR)/linux

$(BUILD_DIR)/win:
	if not exist $(subst /,\,$(BUILD_DIR)) mkdir $(subst /,\,$(BUILD_DIR))
	if not exist $(subst /,\,$(BUILD_DIR))\win mkdir $(subst /,\,$(BUILD_DIR))\win

clean:
	@echo "Nettoyage des fichiers de build..."
	@if exist $(subst /,\,$(BUILD_DIR)) rd /s /q $(subst /,\,$(BUILD_DIR))
	@if exist $(subst /,\,$(BIN_DIR)) rd /s /q $(subst /,\,$(BIN_DIR))
	@echo "Nettoyage effectue."

rebuild: clean all

run: win
	bin\labyrinth.exe
