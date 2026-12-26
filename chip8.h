#ifndef CHIP8_H
#define CHIP8_H
#include <stdint.h>

#define MEMORY 4096         // 4,096 bytes of ram
#define NUM_OF_REGISTERS 16 // regisers V0-VF
#define STACK_SIZE 16       // the stack is an array of 16 16-bit values
#define SCREEN_WIDTH 64 
#define SCREEN_HEIGHT 32
#define NUM_OF_KEYS 16 
#define START_ADDRESS 0x200 // chip8 programs begin at 0x200
#define FONT_ADDRESS 0x50
#define FONT_SIZE 80


typedef struct {
  uint8_t memory[MEMORY];
  uint8_t V[NUM_OF_REGISTERS];
  uint16_t stack[STACK_SIZE];

  uint16_t index; // index register
  uint16_t pc;    // program counter
  uint16_t sp;    // stack pointer

  uint16_t opcode; // current opcode
  uint16_t keypad[NUM_OF_KEYS];

  uint8_t graphics[SCREEN_WIDTH * SCREEN_HEIGHT]; // graphics buffer
  uint8_t draw_flag;
  uint8_t delay_timer;
  uint8_t sound_timer;

} CHIP8;

void chip8_init(CHIP8* chip8);
void load_rom(CHIP8* chip8, const char* filename);
void emulate_cycle(CHIP8* chip8);


#endif
