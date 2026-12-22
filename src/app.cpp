#include "app.h"
#include "SDL.h"
#include "SDL_image.h"
#include "SDL_ttf.h"
#include "SDL_mixer.h"
#include "SDL_video.h"
#include "SDL_render.h"
#include "api.h"
#include "listeners.h"
#include <iostream>

SDL_Window* window=NULL;
SDL_Renderer* renderer=NULL;

bool tInit();
void tRun(){
    if (!tInit()){
        std::cerr << SDL_GetError() << "\n";
        return;
    }

    SDL_Event e;
    bool running=true;
    tImage img(74, 7, 66);
    tImage x[5];
    for (int i=0;i<5;i++){
        x[i].set("assets/red-x.png",false);
    }
    tImage o[4];
    for (int i=0;i<4;i++){
        o[i].set("assets/blue-circle.png",false);
    }
    tFont f("assets/font.ttf");
    int w=64,gap=24;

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
        auto mouse=tMGetRect();

        if (tKIsPr(SDLK_ESCAPE)){
            running = false;
        }
        if (mouse.x < 3*(w+gap) && mouse.y < 3*(w+gap)){
            if (tMIsPr(1)){
                x[0].autoset();
                x[0].r.x=((mouse.x/(w+gap)) * (w+gap))+gap/2;
                x[0].r.y=((mouse.y/(w+gap)) * (w+gap))+gap/2;        
            }
        }
        SDL_RenderClear(renderer);
        img.r.x=0;
        for (int i=1;i<=2;i++){
            img.r.h=4;
            img.r.y=i*(w+gap);
            img.r.w=(3*(w+gap));
            img.draw();
        }
        img.r.y=0;
        for (int i=1;i<=2;i++){
            img.r.w=4;
            img.r.x=i*(w+gap);
            img.r.h=(3*(w+gap));
            img.draw();
        }
        for (int i=0;i<5;i++){
            if (!(x[i].r.w == 0)){
                x[i].draw();
            }
        }
        for (int i=0;i<4;i++){
            if (!(o[i].r.w == 0)){
                o[i].draw();
            }
        }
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