#include <time.h>
#include "chip8.h"
#include "display.h"

int main(int argc, char** argv) {
  CHIP8 chip8;
  GFXDisplay display;

  chip8_init(&chip8);
  load_rom(&chip8, argv[1]);
  display_init(&display, 10); // 640x320 window
  audio_init();  

  SDL_Event event;
  int running = 1;

  srand(time(NULL));

  while (running) {
    while(SDL_PollEvent(&event)) {
      if (event.type == SDL_QUIT) running = 0;
      display_input(&chip8, &event);
    }

    for (int i = 0; i < 10; i++) { // 10 cycles per frame
      emulate_cycle(&chip8); 
    }

    audio_set(chip8.sound_timer > 0);

    if (chip8.delay_timer > 0) chip8.delay_timer--;
    if (chip8.sound_timer > 0) chip8.sound_timer--;

    if (chip8.draw_flag) {
      display_draw(&display, &chip8);
      chip8.draw_flag = 0;
    }

    SDL_Delay(16);
  }

  display_delete(&display);
  return 0;
}
