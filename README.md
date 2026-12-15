# Pokemon-style battle game (C++ / SFML)

An unofficial fan-made turn-based battle game written for a university object-oriented programming course. It is not affiliated with or endorsed by Nintendo, Game Freak or The Pokémon Company, and uses none of their artwork, characters or music (see `ASSETS.md`). You enter a trainer name, pick Pokemon of different elemental types, give them nicknames, and battle a computer trainer. Type effectiveness changes how much damage each attack does.

The code shows the OOP ideas the course covered: a `Pokemon` base class with one subclass per type (`FireType`, `WaterType`, `LavaType` and so on), a `Trainer` that owns a team, a `TypeEffectiveness` table, and separate screen classes for each step of the game.

![Battle with the attack animation](docs/battle.gif)

| Welcome | Pick three | Battle |
| --- | --- | --- |
| ![Welcome screen](docs/welcome.png) | ![Selection screen](docs/select.png) | ![Battle screen](docs/battle.png) |

## Build and run

Needs a C++17 compiler and SFML 2.5 or 2.6 (not SFML 3).

Linux:

```bash
sudo apt install libsfml-dev
make
./main
```

Windows (MinGW): download SFML 2.6 for your MinGW version, then

```bash
make SFML_DIR=C:/SFML/SFML-2.6.1
main.exe
```

Copy the SFML `.dll` files from `SFML_DIR/bin` next to `main.exe`. Run the game from the repository folder so it can find `assets/`.

Windows notes: use the MinGW build of SFML that matches your compiler (same version and the same 32 or 64 bit), and `mingw32-make` if `make` is not installed. If the game closes at once, the usual cause is a missing `.dll` or running it from another folder. `make sanitize` is not available on MinGW. Without a sound device the game still runs and the music is skipped.

## Tests

The tests do not need SFML:

```bash
make test
```

To run the same tests with AddressSanitizer and UndefinedBehaviorSanitizer (Linux or macOS):

```bash
make sanitize
```

CI runs the tests, the sanitizer build, the SFML build and a short start-up check of the game on Ubuntu 24.04 for every push and pull request.

## Files

- `main_sfml.cpp`: the game loop and battle screen.
- `main.cpp`: earlier version with the battle in the terminal (`make console`, then `./console_game`).
- `trainer_input.cpp`: stand-alone prototype of the name screen (`make name_input`, then `./trainer_input`).
- `Anim.h`: the animation maths (easing, bobbing, health bar colour, the curved path of an attack). No SFML, so it has a test.
- `Effects.h`: drifting sparkles, buttons that light up under the mouse, the health bar and the colour of each type.
- `tools/make_music.py`: writes the background music loop `assets/bgm.ogg` from scratch (`pip install numpy`, needs `ffmpeg`).
- `tools/make_backgrounds.py`: draws the five screen backgrounds in `assets/` from gradients, shapes and the Pokemon images (`pip install pillow numpy`).
- `*Type.h`: one class per Pokemon type.
- `*Screen.h`, `InputScreens.h`: welcome, name, selection and nickname screens.
- `PokemonFactory.h`: builds a Pokemon from a type name and cleans typed names (printable ASCII, 20 characters).
- `GameManager.h`: the 3v3 battle rules. It owns both teams and has no SFML, so it is tested on its own.
- `test_Pokemon.cpp`, `test_Game.cpp`, `test_Battle.cpp`, `test_Anim.cpp`, `test_Assets.cpp`: tests.
- `assets/`: images, font and music. Sources and licences are in `ASSETS.md`.

## Notes

- If the music file is missing or there is no sound device, the game prints a message and runs without music.
- Names you type are cut to 20 printable ASCII characters.
- Git history still contains `assets/bgm.flac`, a commercial soundtrack track that is no longer used. It is not in the current files. Purging it from history needs a history rewrite by the repository owner.
