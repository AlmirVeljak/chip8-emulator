#include "display.h"
#include <stdlib.h>

static const SDL_Scancode keys[NUM_OF_KEYS] = {
  SDL_SCANCODE_X, // 0x0
  SDL_SCANCODE_1, // 0x1
  SDL_SCANCODE_2, // 0x2
  SDL_SCANCODE_3, // 0x3
  SDL_SCANCODE_Q, // 0x4
  SDL_SCANCODE_W, // 0x5
  SDL_SCANCODE_E, // 0x6
  SDL_SCANCODE_A, // 0x7
  SDL_SCANCODE_S, // 0x8
  SDL_SCANCODE_D, // 0x9
  SDL_SCANCODE_Z, // 0xA
  SDL_SCANCODE_C, // 0xB
  SDL_SCANCODE_4, // 0xC
  SDL_SCANCODE_R, // 0xD
  SDL_SCANCODE_F, // 0xE
  SDL_SCANCODE_V  // 0xF
};

static SDL_AudioDeviceID audio_device; 

/**
 * Display initializer
 * Creates window, renderer, and texture
 */

void display_init(GFXDisplay* display, int scale) {
  if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO) < 0) {
    fprintf(stderr, "Display init failed: %s\n", SDL_GetError());
    return;
  }

  display->window = SDL_CreateWindow(
      "CHIP-8 EMULATOR", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, SCREEN_WIDTH * scale, SCREEN_HEIGHT * scale, SDL_WINDOW_SHOWN
      );

  if (!display->window) {
    fprintf(stderr, "Window failed: %s\n", SDL_GetError());
    return;
  }

  display->renderer = SDL_CreateRenderer(display->window, -1, SDL_RENDERER_ACCELERATED);
  if (!display->renderer) {
    fprintf(stderr, "Renderer failed: %s\n", SDL_GetError());
    return;
  }

  SDL_RenderSetLogicalSize(display->renderer, SCREEN_WIDTH, SCREEN_HEIGHT);

  display->texture = SDL_CreateTexture(display->renderer, SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_STREAMING, SCREEN_WIDTH, SCREEN_HEIGHT);
  if (!display->texture) {
    fprintf(stderr, "Texture failed: %s\n", SDL_GetError());
    return;
  }
}

/**
 * Display graphics buffer to screen
 */
void display_draw(GFXDisplay* display, CHIP8* chip8) {
  uint32_t pixels[SCREEN_WIDTH * SCREEN_HEIGHT];
  int const size = SCREEN_WIDTH * SCREEN_HEIGHT;
  
  for (int i = 0; i < size; i++) {
    if (chip8->graphics[i]) {
      pixels[i] = 0xFFFFFFFF; // white
    } else {
      pixels[i] = 0x000000FF; // white
    }
  }

  SDL_UpdateTexture(display->texture, NULL, pixels, SCREEN_WIDTH * sizeof(uint32_t));
  SDL_RenderClear(display->renderer);
  SDL_RenderCopy(display->renderer, display->texture, NULL, NULL);
  SDL_RenderPresent(display->renderer);
}

/**
 * Map keys to CHIP8 keypad
 */
void display_input(CHIP8* chip8 , SDL_Event* event) {
  if (event->type != SDL_KEYDOWN && event->type != SDL_KEYUP) {
    return;
  }

  for (int i = 0; i < NUM_OF_KEYS; i++) {
    if (event->key.keysym.scancode == keys[i]) {
      if (event->type == SDL_KEYDOWN) {
        chip8->keypad[i] = 1;  // key was pressed
      } else {
        chip8->keypad[i] = 0; // key was released
      }
      break;
    }
  }
}

/**
 * SDL Cleanup
 */
void display_delete(GFXDisplay *display) {
  if (display->texture) SDL_DestroyTexture(display->texture);

  if (display->renderer) SDL_DestroyRenderer(display->renderer);

  if (display->window) SDL_DestroyWindow(display->window);

  SDL_Quit();
}

static void audio_callback(void* userdata, uint8_t* stream, int len) {
  static int phase = 0;
  Sint16* out = (Sint16*) stream;

  for (int i = 0; i < len; i++) {
    if (phase < 50) {
      out[i] =  3000;
    } else {
      out[i] = -3000;
    }
    phase = (phase + 1) % 100;
  }
}

void audio_init() {
  SDL_AudioSpec want;
  SDL_zero(want);
  want.freq = 44100;
  want.format = AUDIO_S16SYS;
  want.channels = 1;
  want.samples = 512;
  //want.callback = audio_callback();
  

  audio_device = SDL_OpenAudioDevice(NULL, 0, &want, NULL, 0);
  if (!audio_device) {
    fprintf(stderr, "Audio failed: %s\n", SDL_GetError());
  }
}

void audio_set(int on) {
  if (audio_device) SDL_PauseAudioDevice(audio_device, !on);
}
