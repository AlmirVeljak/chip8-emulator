# Make for CHIP-8 Emulator                                                                
                                                                                
gcc_opt = -D DEBUG -std=c99 -pedantic -Wimplicit-function-declaration -Wreturn-type -Wformat -g -c

SDL_FLAGS = $(shell pkg-config --cflags --libs sdl2)

all: chip8_emulator

chip8_emulator: chip8.o display.o main.o
	gcc chip8.o display.o main.o -o chip8_emulator $(SDL_FLAGS)

main.o: display.h chip8.h
	gcc $(gcc_opt) main.c -o main.o

display.o: display.h
	gcc $(gcc_opt) display.c -o display.o

chip8.o: chip8.h
	gcc $(gcc_opt) chip8.c -o chip8.o

clean:
	rm -rf *.o chip8_emulator
