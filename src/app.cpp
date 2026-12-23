#include "app.h"
#include "SDL.h"
#include "SDL_image.h"
#include "SDL_keycode.h"
#include "SDL_rect.h"
#include "SDL_timer.h"
#include "SDL_ttf.h"
#include "SDL_mixer.h"
#include "SDL_video.h"
#include "SDL_render.h"
#include "api.h"
#include "game.h"
#include "listeners.h"
#include <filesystem>
#include <format>
#include <fstream>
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
    tImage playbutton("assets/play button.png");
    playbutton.r.x=125;
    playbutton.r.y=145;
    bool play=false;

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

        bool ctrl=tKIsDo(SDLK_LCTRL) || tKIsDo(SDLK_RCTRL);
        auto mouse = tMGetRect();
        SDL_RenderClear(renderer);
        if (play){
            if (tKIsPr(SDLK_m)){
                static bool mute=false;
                mute = !mute;
                if (mute){
                    Mix_Volume(-1,0);
                    Mix_VolumeMusic(0);
                }
                else {
                    Mix_Volume(-1,100);
                    Mix_VolumeMusic(50);
                }
            }
            static int vol=70;
            if (tKIsPr(SDLK_UP)){
                if (vol < 100){
                    vol+=5;
                    Mix_VolumeMusic(vol);
                }   
            }
            else if (tKIsPr(SDLK_DOWN)){
                if (vol > 0){
                    vol-=5;
                    Mix_VolumeMusic(vol);
                }
            }
            if (tKIsPr(SDLK_RIGHT)){
                auto dur = Mix_MusicDuration(bg.get().get());
                auto cur = Mix_GetMusicPosition(bg.get().get());
                if ((cur + 11) < dur){
                    Mix_SetMusicPosition(cur+10);
                }
            }
            if (tKIsPr(SDLK_LEFT)){
                auto dur = Mix_MusicDuration(bg.get().get());
                auto cur = Mix_GetMusicPosition(bg.get().get());
                if ((cur - 11) < dur){
                    Mix_SetMusicPosition(cur-10);
                }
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
            TicTacToe.draw();
        }
        else {
            playbutton.draw();
        }
        SDL_RenderPresent(renderer);

        if (SDL_HasIntersection(&mouse, &playbutton.r)){
            if (tMIsPr(1)){
                play=true;
                click.play();
            }
        }

        if (ctrl && tKIsPr(SDLK_s)){
            std::string fpath;
            const char* path = std::getenv("APPIMAGE");
            if (path != NULL && path[0] != '\0'){
                fpath = std::format("{}/save.txt",std::filesystem::path(path).parent_path().c_str());
            }
            else {
                fpath="save.txt";
            }
            std::ofstream save(fpath,std::ios::app);
            if (save.is_open()){
                if (pl1score > pl2score){
                    save << std::format("Player 1 won by {} score, ScorePoints:- P!: {}, P2: {}\n", pl1score-pl2score,pl1score,pl2score);
                }
                else if (pl1score < pl2score){
                   save << std::format("Player 2 won by {} score, ScorePoints:- P!: {}, P2: {}\n", pl2score-pl1score,pl1score,pl2score);
                }
                else {
                    save << std::format("Game is in a tie, ScorePoints:- P!: {}, P2: {}\n", pl1score,pl2score);
                }
                save.close();
            }
        }

        tKU();
        tMU();
        SDL_Delay(16);
    }
}
SDL_Surface* icon=NULL;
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
    icon=IMG_Load("assets/logo.png");
    SDL_SetWindowIcon(window, icon);
    return true;
}
void tQuit(){
    if (renderer){
        SDL_DestroyRenderer(renderer);
    }
    if (window){
        SDL_DestroyWindow(window);
    }
    if (icon){
        SDL_FreeSurface(icon);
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