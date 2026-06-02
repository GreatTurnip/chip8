#pragma once

#include <stdint.h>

typedef struct {
    uint8_t memory[4096]; //RAM - memory
    uint8_t V[16]; //V0 -VF registors
    uint16_t I; //memory pointers
    uint16_t PC; //program counter
    uint8_t SP; //stack pointer
    uint16_t stack[16]; //return addresses 
    uint8_t delay_timer;
    uint8_t sound_timer;
    uint8_t display[64 * 32];
    uint8_t keypad[16];
    uint8_t draw_flag;
}Chip8;

// ------The Three Functions-------//

void chip8_init(Chip8* c);
void chip8_loadrom(Chip8* c, char* path);
void chip8_cycle(Chip8* c);
