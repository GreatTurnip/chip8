//--------Includes and Defines--------//

#include <SDL2/SDL.h>
#include <stdio.h>
#include <stdlib.h>
#include "chip8.h"

#define SCALE 10    // each pixel is the 10 real pixel on screen
#define WIDTH 64 * SCALE
#define HEIGHT 32 * SCALE
#define FPS 60
#define CPU_SPEED 10 //instructions per frame (fast enough for most game)

//------KEYMAPS------//

int keymap[16] = {
    SDLK_x,  // 0
    SDLK_1,  // 1
    SDLK_2,  // 2
    SDLK_3,  // 3
    SDLK_q,  // 4
    SDLK_w,  // 5
    SDLK_e,  // 6
    SDLK_a,  // 7
    SDLK_s,  // 8
    SDLK_d,  // 9
    SDLK_z,  // A
    SDLK_c,  // B
    SDLK_4,  // C
    SDLK_r,  // D
    SDLK_f,  // E
    SDLK_v   // F
};

//----DRAW-----//

void draw(SDL_Renderer* renderer, Chip8 *c)
{
    //clear the screen to black
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255); //set the current colour to black
    SDL_RenderClear(renderer); //now the whole screen is smeared with black
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255); //now the colour is set to white
    //loop every slot in the display
    for(int i=0; i < 64 * 32; i++)
    {
        //check if any draw
        if(c->display[i])
        {
            // convert the display idx to x and y coordinates
            int x = (i % 64) * SCALE;
            int y = (i / 64) * SCALE;
            //create and fill rect
            SDL_Rect rect = {x, y, SCALE, SCALE};
            SDL_RenderFillRect(renderer, &rect);
        }
    }
    //show the finished frame 
    SDL_RenderPresent(renderer);
}

//---------Main---------//

int main(int argc, char* argv[])
{
    //handle no rom error case
    if(argc < 2)
    {
        printf("Usage: ./Chip8 <rom file>\n");
        return 1;
    }
    //start SDL
    if(SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO) != 0)
    {
        printf("SDL_Init failed : %s \n", SDL_GetError());
        return 1;
    }
    SDL_Window* window = SDL_CreateWindow(
        "CHIP-8",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        WIDTH,
        HEIGHT,
        0
    );
    if(!window)
    {
        printf("Window creation failed : %s", SDL_GetError());
        return 1;
    }

    //create the renderer
    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if(!renderer)
    {
        printf("Renderer creation failed : %s \n", SDL_GetError());
        return 1;
    }

    //boot the chip8
    Chip8 chip8;
    chip8_init(&chip8);
    //load the rom 
    chip8_loadrom(&chip8, argv[1]);
    //time the frames
    int frame_delay = 1000 / FPS;
    int running = 1;
    SDL_Event event;

    //-----The Main Loop------//

    while(running)
    {
        Uint32 frame_start = SDL_GetTicks();
        //Event Handling
        while(SDL_PollEvent(&event))
        {
            switch(event.type)
            {
                case SDL_QUIT:
                    running = 0;
                    break;
                
                case SDL_KEYDOWN:
                    // Escape key to quit
                    if(event.key.keysym.sym == SDLK_ESCAPE)
                    {
                        running = 0;
                        break;
                    }
                        //map the sdl keys to chip8 key
                    for(int i = 0; i < 16; i++)
                    {
                        if(event.key.keysym.sym == keymap[i])
                        {
                            chip8.keypad[i] = 1;
                            break;
                        }
                    }
                    break;

                case SDL_KEYUP:
                    for(int i = 0; i < 16; i++)
                    {
                        if(event.key.keysym.sym == keymap[i])
                        {
                            chip8.keypad[i] = 0;
                            break;
                        }
                    }
                    break;
            }
        }
        //---CPU Handling---//
        for(int i = 0; i < CPU_SPEED; i++)
        {
            chip8_cycle(&chip8);
        }
        //-----Timer----//
        if(chip8.delay_timer > 0)
        {
            chip8.delay_timer--;
        }
        if(chip8.sound_timer)
        {
            if(chip8.sound_timer == 1)
                printf("\a");
            chip8.sound_timer--;
        }
        //---Draw---//
        if(chip8.draw_flag)
        {
            draw(renderer, &chip8);
            chip8.draw_flag = 0;
        }
        Uint32 frame_time = SDL_GetTicks() - frame_start;
        if(frame_time < frame_delay)
        {
            SDL_Delay(frame_delay - frame_time);
        }
    }
    //---Clean and Exit---//
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}