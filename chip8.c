#include "chip8.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

uint8_t font[80] =
{
    0xF0,0x90,0x90,0x90,0xF0, // 0
    0x20,0x60,0x20,0x20,0x70, // 1
    0xF0,0x10,0xF0,0x80,0xF0, // 2
    0xF0,0x10,0xF0,0x10,0xF0, // 3
    0x90,0x90,0xF0,0x10,0x10, // 4
    0xF0,0x80,0xF0,0x10,0xF0, // 5
    0xF0,0x80,0xF0,0x90,0xF0, // 6
    0xF0,0x10,0x20,0x40,0x40, // 7
    0xF0,0x90,0xF0,0x90,0xF0, // 8
    0xF0,0x90,0xF0,0x10,0xF0, // 9
    0xF0,0x90,0xF0,0x90,0x90, // A
    0xE0,0x90,0xE0,0x90,0xE0, // B
    0xF0,0x80,0x80,0x80,0xF0, // C
    0xE0,0x90,0x90,0x90,0xE0, // D
    0xF0,0x80,0xF0,0x80,0xF0, // E
    0xF0,0x80,0xF0,0x80,0x80  // F
};
//now to initialise the chip
void chip8_init(Chip8* c)
{
    // set eveything in the struct to 0
    memset(c, 0, sizeof(Chip8));
    //init program counter
    c->PC = 0x200; //it should start from 0x200 by convention
    //load the font in the memory
    memcpy(&c->memory[0x050], font, sizeof(font));
    //seed the srand
    srand((unsigned int)time(NULL));
}
//set things to load the rom
int chip8_loadrom(Chip8* c, char *path)
{
    //open the file
    FILE *f = fopen(path, "rb");
    //handle if error occurs
    if(!f)
    {
        printf("Could not open this ROM at %s \n",path);
        exit(1);
    }
    //read the ROM bytes directly into the memory
    fread(&c->memory[0x200], 1, 4096 - 0x200, f);
    fclose(f);
    return 0;
}
//now to run the cycle
void chip8_cycle(Chip8* c)
{
    //------FETCH------//
    uint16_t opcode = (c->memory[c->PC] << 8) | c->memory[c->PC + 1];
    //increment the counter now
    c->PC += 2;
    //DECODE
    uint8_t family = (opcode & 0xF000) >> 12;
    uint8_t reg_idx_x = (opcode & 0x0F00) >> 8;
    uint8_t reg_idx_y = (opcode & 0x00F0) >> 4;
    uint8_t nibble = (opcode & 0x000F);
    uint16_t address = (opcode & 0x0FFF);
    uint8_t byte = (opcode & 0x00FF);
    //EXECUTE
    switch(family)
    {
        case 0x0:  //sytem or display control (low level stuff)
        {
            if(opcode == 0x00E0)
            {
                //clear screen
                memset(c->display, 0, sizeof(c->display));
                c->draw_flag = 1;
            }
            else if(opcode == 0x00EE)
            {
                //return from subroutine 
                c->PC = c->stack[--c->SP]; //set the program counter to stack pointer
            }
            break;
        }
        case 0x1:   //jump to address 
            c->PC = address;
            break;
        case 0x2: //jump to a function but remember where you came from
            // save current position
            c->stack[c->SP++] = c->PC;
            // now jump
            c->PC = address;
            break;
        case 0x3://skip if vx == byte address
            if(c->V[reg_idx_x] == byte)
                c->PC += 2;
            break;
        case 0x4://skip if vx != byte address
            if(c->V[reg_idx_x] != byte)
                c->PC += 2;
            break;
        case 0x5://skip if vx = vy
            if(c->V[reg_idx_x] == c->V[reg_idx_y])
                c->PC += 2;
            break;
        case 0x6://set vx = byte address
            c->V[reg_idx_x] = byte;
            break;
        case 0x7://set vx = vx + byte address
            c->V[reg_idx_x] = c->V[reg_idx_x] + byte;
            break;
        case 0x8: //this is the arithmatic logic unit
            switch(nibble)
            {
                case 0x0: //copy
                    c->V[reg_idx_x] = c->V[reg_idx_y];
                    break;
                case 0x1: //Or operation
                    c->V[reg_idx_x] |= c->V[reg_idx_y];
                    break;
                case 0x2: //And operation
                    c->V[reg_idx_x] &= c->V[reg_idx_y];
                    break;
                case 0x3: //XOR operation
                    c->V[reg_idx_x] ^= c->V[reg_idx_y];
                    break;
                case 0x4: // ADD with overflow control
                    c->V[0xF] = (c->V[reg_idx_x] + c->V[reg_idx_y]) > 0xFF ? 1 : 0; //check before adding , set flag vf
                    c->V[reg_idx_x] += c->V[reg_idx_y];
                    break;
                case 0x5: //SUBTRACT operation
                    c->V[0xF] = (c->V[reg_idx_x] >= c->V[reg_idx_y]) ? 1 : 0; //set the borrow flag
                    c->V[reg_idx_x] -= c->V[reg_idx_y];
                    break;
                case 0x6: //RIGHT SHIFT operation
                    c->V[0xF] = c->V[reg_idx_x] & 0x1; //extract the last bit
                    //shift right
                    c->V[reg_idx_x] >>= 1;
                    break;
                case 0x7:// reverse Substract
                    c->V[0xF] = (c->V[reg_idx_y] >= c->V[reg_idx_x]) ? 1 : 0;
                    c->V[reg_idx_x] = c->V[reg_idx_y] - c->V[reg_idx_x];
                    break;
                case 0xE:
                    c->V[0xF] = (c->V[reg_idx_x] >> 7) & 0x1;
                    c->V[reg_idx_x] <<= 1;
                    break;
            }
            break;
        case 0x9://skip if vx != vy
            if(c->V[reg_idx_x] != c->V[reg_idx_y])
                c->PC += 2;
            break;
        case 0xA: //set I = address
            c->I = address; // I is memory pointer register
            break;
        case 0xB: // jump to v0 + address
            c->PC = c->V[0] + address;
            break;
        case 0xC: //set vx registor to a random number
            c->V[reg_idx_x] = (rand() % 256) & byte; //generate a rand from 0 to 256 then filter the byte only
            break;
        case 0xD: //handle sprite drawing here
            {
                uint8_t pixel_x = c->V[reg_idx_x] % 64; // % for wrapping around
                uint8_t pixel_y = c->V[reg_idx_y] % 32;
                c-> V[0xF] = 0; //v[0xF] works as a colision flag and it is set to zero as no colision
                for(int row = 0; row < nibble; row++)
                {
                    //insert into byte bcz each byte containes 8 pixel
                    uint8_t sprite_byte = c->memory[c->I + row]; //here I points to sprite in memory
                    //loop through the columns
                    for(int col = 0; col < 8; col++) // column is 8 cz 8 pixels
                    {
                        //check if that pixel is on . draw if only on
                        if(sprite_byte & (0x80 >> col))//check condition
                        {
                            int position = ((pixel_y + row) % 32) * 64 + ((pixel_x + col) % 64);
                            // now detect collision
                            if(c->display[position])    c->V[0xF] = 1;
                            // if colision draw xor method
                            c->display[position] ^= 1;
                        }
                    }
                }
                c->draw_flag = 1;
                break;
            }
        case 0xE:
            if(byte == 0x9E) {   
                if(c->keypad[c->V[reg_idx_x]])  c->PC += 2;
            }
            else if(byte == 0xA1) { 
                if(!c->keypad[c->V[reg_idx_x]]) c->PC += 2;
            }
            break;
        case 0xF:
        {
            switch(byte)
            {
                case 0x07: //timer store to x registor
                    c->V[reg_idx_x] = c->delay_timer;
                    break;
                case 0x15: //set reg x value as timer
                    c->delay_timer = c->V[reg_idx_x];
                    break;
                case 0x18: //set sound timer
                    c->sound_timer = c->V[reg_idx_x];
                    break;
                case 0x1E: // add Vx to I
                    c->I += c->V[reg_idx_x];
                    break;
                case 0x29: //load font sprite address
                    c->I = 0x050 + (c->V[reg_idx_x] * 5);
                    break;
                case 0x33:
                    {
                        uint8_t value = c->V[reg_idx_x];

                        c->memory[c->I] = value / 100;
                        c->memory[c->I + 1] = (value/10) % 10;
                        c->memory[c->I + 2] = value % 10; 
                        break;
                    }
                case 0x55: //store registers into memory
                    for(int i = 0; i <= reg_idx_x; i++)
                        c->memory[c->I + i] = c->V[i];
                    break;
                case 0x65: //load registers from memory
                    for(int i = 0; i <= reg_idx_x; i++)
                        c->V[i] = c->memory[c->I + i];
                    break;
                case 0x0A: //wait for keypress
                {
                    //assume not pressed
                    int pressed = 0;
                    //check for keypress
                    for(int i = 0; i < 16; i++)
                    {
                        if(c->keypad[i])
                        {
                            c->V[reg_idx_x] = i;
                            pressed = 1;
                            break;
                        }
                    }
                    //if no key is pressed - repeat that instruction again
                    if(!pressed)
                        c->PC -= 2;
                    
                    break;
                }
            }
            break;
        }
    }
}