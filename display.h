#ifndef DISPLAY_H
#define DISPLAY_H

#include <SDL2/SDL.h>
#include "chip8.h"

typedef struct {
  SDL_Window* window;
  SDL_Renderer* renderer;
  SDL_Texture* texture;
} GFXDisplay;

void display_init(GFXDisplay* display, int scale);
void display_draw(GFXDisplay* display, CHIP8* chip8);
void display_delete(GFXDisplay* display);
void display_input(CHIP8* chip8, SDL_Event* event);
void audio_init();
void audio_set(int on);

#endif
