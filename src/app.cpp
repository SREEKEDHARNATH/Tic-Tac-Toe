#include "app.h"
#include "SDL.h"
#include "SDL_image.h"
#include "SDL_timer.h"
#include "SDL_ttf.h"
#include "SDL_mixer.h"
#include "SDL_video.h"
#include "SDL_render.h"
#include "api.h"
#include "game.h"
#include "listeners.h"
#include <iostream>

bool running=true;
SDL_Window* window=NULL;
SDL_Renderer* renderer=NULL;

bool tInit();
void tRun(){
    if (!tInit()){
        std::cerr << SDL_GetError() << "\n";
        return;
    }

    SDL_Event e;
    tFont f("assets/font.ttf");
    game TicTacToe(f);
    Uint64 start=0;

    SDL_ShowWindow(window);
    while (running){
        while (SDL_PollEvent(&e)){
            switch (e.type){
                case SDL_QUIT:
                    running=false;
                    break;
                case SDL_KEYUP:
                case SDL_KEYDOWN:
                    tKReg(e.key);
                    break;
                case SDL_MOUSEMOTION:
                    tMReg(e.motion);
                    break;
                case SDL_MOUSEWHEEL:
                    tMReg(e.wheel);
                    break;
                case SDL_MOUSEBUTTONUP:
                case SDL_MOUSEBUTTONDOWN:
                    tMReg(e.button);
                    break;
            }
        }
        if (tKIsPr(SDLK_ESCAPE)){
            running = false;
        }
        if (TicTacToe.hasfinished()){
            if (timeneeded==5000){
                if (tKIsPr(SDLK_r)){
                    TicTacToe.reset(f);
                    start=0;
                }
                if (!start){
                    start=SDL_GetTicks64();
                }
                if ((SDL_GetTicks64()-start) > timeneeded){
                    TicTacToe.reset(f);
                    start=0;
                }
            }
            else {
                TicTacToe.reset(f);
            }
        }
        TicTacToe.update(f);

        SDL_RenderClear(renderer);
        TicTacToe.draw();
        SDL_RenderPresent(renderer);

        tKU();
        tMU();
        SDL_Delay(16);
    }
}

bool tInit(){
    int img_flags=IMG_INIT_PNG | IMG_INIT_JPG;
    int sound_flags=MIX_INIT_MP3;
    if (SDL_Init(SDL_INIT_EVERYTHING)){
        return false;
    }
    if ((IMG_Init(img_flags) & img_flags) != img_flags){
        return false;
    }
    if (TTF_Init()){
        return false;
    }
    if ((Mix_Init(sound_flags) & sound_flags) != sound_flags){
        return false;
    }
    if (Mix_OpenAudio(MIX_DEFAULT_FREQUENCY, MIX_DEFAULT_FORMAT, MIX_DEFAULT_CHANNELS, 1024)){
        return false;
    }
    if (!(window = SDL_CreateWindow("Tic Tac Toe", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, tGetW(), tGetH(), SDL_WINDOW_HIDDEN))){
        return false;
    }
    if (!(renderer = SDL_CreateRenderer(window, -1, 0))){
        return false;
    }
    return true;
}
void tQuit(){
    if (renderer){
        SDL_DestroyRenderer(renderer);
    }
    if (window){
        SDL_DestroyWindow(window);
    }
    Mix_CloseAudio();
    Mix_Quit();
    TTF_Quit();
    IMG_Quit();
    SDL_Quit();
}
SDL_Window* tGetWindow(){
    return window;
}
SDL_Renderer* tGetRenderer(){
    return renderer;
}
int tGetW(){
    return 512;
}
int tGetH(){
    return 384;
}
void tClose(){
    running=false;
}