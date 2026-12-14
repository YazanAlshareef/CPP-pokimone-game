# Pokemon-style battle game (C++ / SFML)

A turn-based battle game written for a university object-oriented programming course. You enter a trainer name, pick creatures of different elemental types, give them nicknames, and battle a computer trainer. Type effectiveness changes how much damage each attack does.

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

## Tests

The tests do not need SFML:

```bash
make test
```

CI runs the tests and the SFML build on Ubuntu 24.04 for every push and pull request.

## Files

- `main_sfml.cpp`: the game loop and battle screen.
- `main.cpp`: earlier version with the battle in the terminal (`make console`, then `./console_game`).
- `trainer_input.cpp`: stand-alone prototype of the name screen (`make name_input`, then `./trainer_input`).
- `Anim.h`: the animation maths (easing, bobbing, health bar colour, the curved path of an attack). No SFML, so it has a test.
- `Effects.h`: drifting sparkles, buttons that light up under the mouse, the health bar and the colour of each type.
- `tools/make_backgrounds.py`: draws the five screen backgrounds in `assets/` from gradients, shapes and the creature images (`pip install pillow numpy`).
- `*Type.h`: one class per creature type.
- `*Screen.h`, `InputScreens.h`: welcome, name, selection and nickname screens.
- `test_Pokemon.cpp`, `test_Game.cpp`, `test_Anim.cpp`, `test_Assets.cpp`: tests.
- `assets/`: images, font and music. The font is Liberation Sans, under the SIL Open Font License (`assets/OFL.txt`).
