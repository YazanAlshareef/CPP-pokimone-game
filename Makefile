# Makefile for the SFML Pokemon battle game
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
TEST_POKEMON_OUT = test_pokemon$(EXE)
TEST_GAME_OUT = test_game$(EXE)

HEADERS = $(wildcard *.h)

all: $(OUT)

$(OUT): main_sfml.cpp $(HEADERS)
	$(CXX) $(CXXFLAGS) main_sfml.cpp $(SFML_INCLUDE) $(SFML_LIB) $(SFML_LIBS) -o $@

# The tests do not need SFML.
$(TEST_POKEMON_OUT): test_Pokemon.cpp $(HEADERS)
	$(CXX) $(CXXFLAGS) test_Pokemon.cpp -o $@

$(TEST_GAME_OUT): test_Game.cpp $(HEADERS)
	$(CXX) $(CXXFLAGS) test_Game.cpp -o $@

test: $(TEST_POKEMON_OUT) $(TEST_GAME_OUT)
	$(RUN)$(TEST_POKEMON_OUT)
	$(RUN)$(TEST_GAME_OUT)

run_tests: test

clean:
	$(RM_ALL) $(OUT) $(TEST_POKEMON_OUT) $(TEST_GAME_OUT)

.PHONY: all test run_tests clean
