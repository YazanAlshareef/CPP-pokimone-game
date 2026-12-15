# Makefile for the SFML Creature battle game
#
# Linux/macOS: install SFML 2.5+ (e.g. `sudo apt install libsfml-dev`), then `make`.
# Windows (MinGW): point SFML_DIR at your SFML folder, e.g.
#   make SFML_DIR=C:/SFML/SFML-2.5.1

CXX ?= g++
CXXFLAGS ?= -std=c++17 -g -Wall

SFML_DIR ?=
ifneq ($(SFML_DIR),)
  SFML_INCLUDE = -I$(SFML_DIR)/include
  SFML_LIB = -L$(SFML_DIR)/lib
endif
SFML_LIBS = -lsfml-graphics -lsfml-window -lsfml-audio -lsfml-system

ifeq ($(OS),Windows_NT)
  EXE = .exe
  RUN = .\\
  RM_ALL = del /Q
else
  EXE =
  RUN = ./
  RM_ALL = rm -f
endif

OUT = main$(EXE)
TEST_CREATURE_OUT = test_creature$(EXE)
TEST_GAME_OUT = test_game$(EXE)
TEST_BATTLE_OUT = test_battle$(EXE)
TEST_ASSETS_OUT = test_assets$(EXE)
TEST_ANIM_OUT = test_anim$(EXE)
CONSOLE_OUT = console_game$(EXE)
NAME_INPUT_OUT = trainer_input$(EXE)

HEADERS = $(wildcard *.h)

all: $(OUT)

$(OUT): main_sfml.cpp $(HEADERS)
	$(CXX) $(CXXFLAGS) main_sfml.cpp $(SFML_INCLUDE) $(SFML_LIB) $(SFML_LIBS) -o $@

# Earlier version: SFML name screen, then the battle in the terminal.
$(CONSOLE_OUT): main.cpp $(HEADERS)
	$(CXX) $(CXXFLAGS) main.cpp $(SFML_INCLUDE) $(SFML_LIB) $(SFML_LIBS) -o $@

# Stand-alone prototype of the trainer name screen.
$(NAME_INPUT_OUT): trainer_input.cpp
	$(CXX) $(CXXFLAGS) trainer_input.cpp $(SFML_INCLUDE) $(SFML_LIB) $(SFML_LIBS) -o $@

console: $(CONSOLE_OUT)
name_input: $(NAME_INPUT_OUT)
extras: console name_input

# The tests do not need SFML.
$(TEST_CREATURE_OUT): test_Creature.cpp $(HEADERS)
	$(CXX) $(CXXFLAGS) test_Creature.cpp -o $@

$(TEST_GAME_OUT): test_Game.cpp $(HEADERS)
	$(CXX) $(CXXFLAGS) test_Game.cpp -o $@

$(TEST_BATTLE_OUT): test_Battle.cpp $(HEADERS)
	$(CXX) $(CXXFLAGS) test_Battle.cpp -o $@

$(TEST_ASSETS_OUT): test_Assets.cpp Assets.h
	$(CXX) $(CXXFLAGS) test_Assets.cpp -o $@

$(TEST_ANIM_OUT): test_Anim.cpp Anim.h
	$(CXX) $(CXXFLAGS) test_Anim.cpp -o $@

test: $(TEST_CREATURE_OUT) $(TEST_GAME_OUT) $(TEST_BATTLE_OUT) $(TEST_ASSETS_OUT) $(TEST_ANIM_OUT)
	$(RUN)$(TEST_CREATURE_OUT)
	$(RUN)$(TEST_GAME_OUT)
	$(RUN)$(TEST_BATTLE_OUT)
	$(RUN)$(TEST_ASSETS_OUT)
	$(RUN)$(TEST_ANIM_OUT)

run_tests: test

# The same tests built with AddressSanitizer and UndefinedBehaviorSanitizer.
# Catches out-of-range reads, leaks and undefined behaviour. Linux/macOS only.
SAN_FLAGS = -std=c++17 -g -Wall -Wextra -fsanitize=address,undefined -fno-sanitize-recover=undefined -fno-omit-frame-pointer
sanitize:
	$(CXX) $(SAN_FLAGS) test_Creature.cpp -o san_creature
	$(CXX) $(SAN_FLAGS) test_Game.cpp -o san_game
	$(CXX) $(SAN_FLAGS) test_Battle.cpp -o san_battle
	$(CXX) $(SAN_FLAGS) test_Anim.cpp -o san_anim
	./san_creature > /dev/null
	./san_game > /dev/null
	./san_battle
	./san_anim

clean:
	$(RM_ALL) $(OUT) $(TEST_CREATURE_OUT) $(TEST_GAME_OUT) $(TEST_BATTLE_OUT) $(TEST_ASSETS_OUT) $(TEST_ANIM_OUT) $(CONSOLE_OUT) $(NAME_INPUT_OUT)

.PHONY: all test run_tests sanitize clean console name_input extras
