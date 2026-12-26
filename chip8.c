#include "chip8.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

static const uint8_t font[FONT_SIZE] = {
  0xF0, 0x90, 0x90, 0x90, 0xF0, // 0
  0x20, 0x60, 0x20, 0x20, 0x70, // 1
  0xF0, 0x10, 0xF0, 0x80, 0xF0, // 2
  0xF0, 0x10, 0xF0, 0x10, 0xF0, // 3
  0x90, 0x90, 0xF0, 0x10, 0x10, // 4
  0xF0, 0x80, 0xF0, 0x10, 0xF0, // 5
  0xF0, 0x80, 0xF0, 0x90, 0xF0, // 6
  0xF0, 0x10, 0x20, 0x40, 0x40, // 7 
  0xF0, 0x90, 0xF0, 0x90, 0xF0, // 8
  0xF0, 0x90, 0xF0, 0x10, 0xF0, // 9
  0xF0, 0x90, 0xF0, 0x90, 0x90, // a
  0xE0, 0x90, 0xE0, 0x90, 0xE0, // b
  0xF0, 0x80, 0x80, 0x80, 0xF0, // c
  0xE0, 0x90, 0x90, 0x90, 0xE0, // d
  0xF0, 0x80, 0xF0, 0x80, 0xF0, // e
  0xF0, 0x90, 0xF0, 0x80, 0x80, // f
};

void chip8_init(CHIP8* chip8) {
  memset(chip8, 0, sizeof(CHIP8));
  chip8->pc = START_ADDRESS; // programs start at 0x200
  memcpy(&chip8->memory[FONT_ADDRESS], font, FONT_SIZE); // load font at memory address 0x05
}

void load_rom(CHIP8* chip8, const char* filename) {
  FILE* fp = fopen(filename, "rb");
  
  if (fp == NULL) {
    fprintf(stderr, "Can not open ROM: '%s'\n", filename);
    return;
  }

  size_t bytes_read = fread(&chip8->memory[START_ADDRESS], 1, MEMORY - START_ADDRESS, fp);
  fclose(fp);

  if (bytes_read == 0) {
    fprintf(stderr, "ROM '%s' is empty or unreadable\n", filename);
  } else {
    fprintf(stderr, "ROM '%s' size is: <%zu bytes>\n", filename, bytes_read);
  }
}

void emulate_cycle(CHIP8* chip8) {
  uint16_t opcode = (chip8->memory[chip8->pc] << 8) | chip8->memory[chip8->pc + 1];
  chip8->pc += 2; // grab two bytes and put them into 16 bit operand code, increment pc by 2

  uint8_t x    =  (opcode & 0x0F00) >> 8; // second nibble, register index
  uint8_t y    =  (opcode & 0x00F0) >> 4; // third nibble
  uint8_t n    =  (opcode & 0x000F); // fourth nibble
  uint8_t kk   =  (opcode & 0x00FF); // lower byte
  uint16_t nnn =  (opcode & 0x0FFF); // lower 12 bits

  switch (opcode & 0xF000) {
    
    case 0x000:
      switch (opcode & 0x00FF) {
        case 0x00E0: // clear screen
          memset(chip8->graphics, 0, SCREEN_WIDTH * SCREEN_HEIGHT);
          chip8->draw_flag = 1;
          break;
        case 0x00EE: // pop off stack
          chip8->pc = chip8->stack[--chip8->sp];
          break;
        default:
          fprintf(stderr, "Unknown opcode: 0x%04X\n", opcode);
          break;
      }
      break;

    case 0x1000:
      // jump to nnn
      chip8->pc = nnn;
      break;

    case 0x2000: // call routine at nnn, push pc onto stack first
      chip8->stack[chip8->sp++] = chip8->pc;
      chip8->pc = nnn;
      break;

    case 0x3000: // skip instruction if Vx == kk
      if (chip8->V[x] == kk) chip8->pc += 2;
      break;

    case 0x4000: // skip instruction if Vx != kk
      if (chip8->V[x] != kk) chip8->pc += 2;
      break;

    case 0x5000: // skip instruction if Vx == Vy
      if (chip8->V[x] == chip8->V[y]) chip8->pc += 2;
      break;

    case 0x6000: // set Vx = kk
      chip8->V[x] = kk;
      break;

    case 0x7000: // add kk to Vx, no carry
      chip8->V[x] += kk;
      break;

    case 0x8000:
      switch(n) {
        
        case 0x0:
          chip8->V[x] = chip8->V[y];
          break;
        
        case 0x1:
          chip8->V[x] |= chip8->V[y];
          break;

        case 0x2:
          chip8->V[x] &= chip8->V[y];
          break;

        case 0x3:
          chip8->V[x] ^= chip8->V[y];
          break;

        case 0x4: { // add with carry
                    uint16_t sum = chip8->V[x] + chip8->V[y];
                    if (sum > 0xFF) {
                      chip8->V[0xF] = 1; // carry
                    } else {
                      chip8->V[0xF] = 0; // no carry
                    }
                    chip8->V[x] = (uint8_t) sum;
                    break;
                  }
        
        case 0x5: // subtract with carry
          if (chip8->V[x] > chip8->V[y]) {
            chip8->V[0xF] = 1; // carry
          } else {
            chip8->V[0xF] = 0; // no carry
          }
          chip8->V[x] -= chip8->V[y];
        
        case 0x6: // shift right, save dropped bit into VF
          chip8->V[0xF] = chip8->V[x] & 0x01;
          chip8->V[x] >>= 1;
          break;

        case 0x7: // Vy - Vx, with carry
          if (chip8->V[y] > chip8->V[x]) {
            chip8->V[0xF] = 1;
          } else {
            chip8->V[0xF] = 0;
          }
          chip8->V[x] = chip8->V[y] - chip8->V[x];
          break;

        case 0xE: // shift left, save MSB into VF
          chip8->V[0xF] = (chip8->V[x] >> 7) & 0x01;
          chip8->V[x] <<= 1;
          break;

        default:
          fprintf(stderr, "Unknown 0x8000 opcode: 0x%04X\n", opcode);
          break;
      }
      break;

    case 0x9000: // skip if Vx != Vy
      if (chip8->V[x] != chip8->V[y]) chip8->pc += 2;
      break;

    case 0xA000: // set index register to nnn
      chip8->index = nnn;
      break;

    case 0xB000: // jump to nnn + V0
      chip8->pc = nnn + chip8->V[0];
      break;

    case 0xC000: // random byte AND with kk
      chip8->V[x] = (rand() % 256) & kk;
      break;

    case 0xD000: {
                   uint8_t x_location = chip8->V[x];
                   uint8_t y_location = chip8->V[y];
                   chip8->V[0xF] = 0;

                   for (int row = 0; row < n; row++) {
                     uint8_t sprite = chip8->memory[chip8->index + row];
                     for (int column = 0; column < 8; column++) {
                       if ((sprite & (0x80 >> column)) == 0) continue;

                       int screen_x = (x_location + column) % SCREEN_WIDTH;
                       int screen_y = (y_location + row)    % SCREEN_HEIGHT;
                       int screen_index = screen_x + (screen_y * SCREEN_WIDTH);

                       if (chip8->graphics[screen_index]) chip8->V[0xF] = 1;
                       chip8->graphics[screen_index] ^= 1;
                     }
                   }
                   chip8->draw_flag = 1;
                   break;
                 }

    case 0xE000:
      switch (kk) {

        case 0x9E:
          if (chip8->keypad[chip8->V[x]]) chip8->pc += 2;
          break;

        case 0xA1:
          if (!chip8->keypad[chip8->V[x]]) chip8->pc += 2;
          break;

        default:
          fprintf(stderr, "Unknown 0xE000 opcode: 0x%04X\n", opcode);
      }
      break;

    case 0xF000:
      switch(kk) {

        case 0x07:
          chip8->V[x] = chip8->delay_timer;
          break;
        
        case 0x0A: {
                     int key_pressed = 0;
                     for (int i = 0; i < NUM_OF_KEYS; i++) {
                       if (chip8->keypad[i]) {
                         chip8->V[x] = i;
                         key_pressed = 1;
                         break;
                       }
                     }
                     if (!key_pressed) chip8->pc -= 2;
                     break;
                   }
        
        case 0x15:
          chip8->delay_timer = chip8->V[x];
          break;

        case 0x18:
          chip8->sound_timer = chip8->V[x];
          break;
        
        case 0x1E:
          chip8->index += chip8->V[x];
          break;

        case 0x29:
          chip8->index = FONT_ADDRESS + (chip8->V[x] & 0x0F) * 5;
          break;

        case 0x33: {
                     uint8_t val = chip8->V[x];
                     chip8->memory[chip8->index] = val / 100;
                     chip8->memory[chip8->index + 1] = (val / 10) % 10;
                     chip8->memory[chip8->index + 2] = val % 10;
                     break;
                   }

        case 0x55:
          for (int i = 0; i <= x; i++) {
            chip8->memory[chip8->index + i] = chip8->V[i];
          }
          break;

        case 0x65:
          for (int i = 0; i <= x; i++) {
            chip8->V[i] = chip8->memory[chip8->index + i];
          }
          break;

        default:
          fprintf(stderr, "Unknown 0xF000 opcode: 0x%04X\n", opcode);
          break;
      }
      break;

    default:
      fprintf(stderr, "Unknown opcode: 0x%04X\n", opcode);
      break;
  }
}











