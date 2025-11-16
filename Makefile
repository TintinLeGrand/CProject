#
# Makefile simplifié pour la compilation C du jeu de labyrinthe en terminal.
#
# Commandes :
#   make        - Compile pour Linux/Unix (mode débogage par défaut).
#   make win    - Compile pour Windows (mode débogage par défaut).
#   make clean  - Nettoie les fichiers de build et les exécutables.
#
# Mode Production (avec optimisations) :
#   make PROD=1
#   make win PROD=1
#

# --- Variables Générales ---
CC = gcc
SRC_DIR = src
BUILD_DIR = build
BIN_DIR = bin
SOURCES = $(wildcard $(SRC_DIR)/*.c)

# --- Mode de Compilation (Débogage par défaut, Production si PROD=1) ---
PROD ?= 0
ifeq ($(PROD), 1)
	# Mode Production : optimisations activées, pas de symboles de débogage.
	PERF_FLAGS = -O2 -DNDEBUG
else
	# Mode Débogage : symboles de débogage activés, pas d'optimisations.
	PERF_FLAGS = -g
endif

# --- Configuration pour Linux/Unix (par défaut) ---
LINUX_TARGET = $(BIN_DIR)/labyrinth
LINUX_OBJECTS = $(patsubst $(SRC_DIR)/%.c,$(BUILD_DIR)/linux/%.o,$(SOURCES))
LINUX_CFLAGS = -Wall $(PERF_FLAGS) -Isettings -Ientities
LINUX_LDFLAGS = -lm

# --- Configuration pour Windows ---
WIN_TARGET = $(BIN_DIR)/labyrinth.exe
WIN_OBJECTS = $(patsubst $(SRC_DIR)/%.c,$(BUILD_DIR)/win/%.o,$(SOURCES))
WIN_CFLAGS = -Wall $(PERF_FLAGS) -Isettings -Ientities
WIN_LDFLAGS = -lm

# --- Cibles Principales ---
.PHONY: all win clean

# Cible par défaut : compile pour Linux/Unix
all: $(LINUX_TARGET)

# Cible pour compiler pour Windows
win: $(WIN_TARGET)

# --- Règles de Compilation ---

# Création des répertoires (commande compatible Windows et Linux)
$(BIN_DIR):
	@if not exist $(BIN_DIR) mkdir $(BIN_DIR)

$(BUILD_DIR)\linux:
	@if not exist $(BUILD_DIR) mkdir $(BUILD_DIR)
	@if not exist $(BUILD_DIR)\linux mkdir $(BUILD_DIR)\linux

$(BUILD_DIR)\win:
	@if not exist $(BUILD_DIR) mkdir $(BUILD_DIR)
	@if not exist $(BUILD_DIR)\win mkdir $(BUILD_DIR)\win

# Cible de linkage pour Linux
$(LINUX_TARGET): $(LINUX_OBJECTS) | $(BIN_DIR)
	@echo "Création de l'exécutable Linux : $@"
	$(CC) $(LINUX_CFLAGS) -o $@ $^ $(LINUX_LDFLAGS)

# Règle de compilation des objets pour Linux
$(BUILD_DIR)/linux/%.o: $(SRC_DIR)/%.c | $(BUILD_DIR)\linux
	@echo "Compilation de $< pour Linux..."
	$(CC) $(LINUX_CFLAGS) -c $< -o $@

# Cible de linkage pour Windows
$(WIN_TARGET): $(WIN_OBJECTS) | $(BIN_DIR)
	@echo "Création de l'exécutable Windows : $@"
	$(CC) $(WIN_CFLAGS) -o $@ $^ $(WIN_LDFLAGS)

# Règle de compilation des objets pour Windows
$(BUILD_DIR)/win/%.o: $(SRC_DIR)/%.c | $(BUILD_DIR)\win
	@echo "Compilation de $< pour Windows..."
	$(CC) $(WIN_CFLAGS) -c $< -o $@

# --- Nettoyage ---
clean:
	@echo "Nettoyage des fichiers de build et des exécutables..."
	@if exist $(BUILD_DIR) rd /s /q $(BUILD_DIR)
	@if exist $(BIN_DIR) rd /s /q $(BIN_DIR)
	@echo "Nettoyage effectué."
