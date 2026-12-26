# CHIP-8 Emulator
 
A small [CHIP-8](https://en.wikipedia.org/wiki/CHIP-8) emulator written in C99, using SDL2 for graphics and keyboard input.
 
## Requirements
 
- GCC, Make and pkg-config
- SDL2 development libraries
 
```bash
# Debian / Ubuntu
sudo apt install build-essential pkg-config libsdl2-dev
 
# macOS (Homebrew)
brew install sdl2 pkg-config
```
 
## Build
 
```bash
git clone https://github.com/AlmirVeljak/chip8-emulator.git
cd chip8-emulator
make
```
 
On Apple Silicon, if the compiler can’t find `SDL2/SDL.h`, run `CPATH=/opt/homebrew/include make`.
 
## Run
 
Pass the path to a ROM. Quote paths that contain spaces.
 
```bash
./chip8_emulator ROMS/Cave.ch8
./chip8_emulator "ROMS/Pong (1 player).ch8"
```
 
Close the window to quit.
 
## Controls
 
The 16-key CHIP-8 keypad is mapped to the left side of the keyboard:
 
```
CHIP-8          Keyboard
1 2 3 C         1 2 3 4
4 5 6 D         Q W E R
7 8 9 E         A S D F
A 0 B F         Z X C V
```
 
## Project layout
 
| File | Purpose |
| --- | --- |
| `main.c` | Main loop and timing |
| `chip8.c`, `chip8.h` | CPU, memory and opcodes |
| `display.c`, `display.h` | SDL2 window, rendering and input |
| `ROMS/` | Sample programs |
 
## Known limitations
 
- Sound is only the terminal bell character.
- The delay and sound timers count down once per instruction, so they run faster than the standard 60 Hz.
- The emulator expects a ROM path and doesn’t handle a missing argument.
 
## References
 
- [Cowgod’s CHIP-8 Technical Reference](http://devernay.free.fr/hacks/chip8/C8TECH10.HTM)
- [chip8-roms](https://github.com/kripod/chip8-roms)
 
