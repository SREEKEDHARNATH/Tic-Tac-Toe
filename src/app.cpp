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

class game{
    tImage img;
    tImage x[5];
    tImage o[4];
    int w=64,gap=24;
    int xi=0,oi=0;
    bool modex=true;
    int grid[3][3];
    tText pl1;
    tText pl2;
    tText turn;

    const int val=0;
    const int vval=1;

    int counter[8];
    
    public:
        game(tFont& f){
            img.set(74, 7, 66);
            for (int i=0;i<5;i++){
                x[i].set("assets/red-x.png",false);
            }
            
            for (int i=0;i<4;i++){
                o[i].set("assets/blue-circle.png",false);
            }
            
            for (auto& g : grid){
                for (auto& gg : g){
                    gg=val;
                }
            }
            pl1.set(f,"Player1 = X",{255,0,0,255});
            pl2.set(f,"Player2 = O",{0,0,255,255});
            turn.set(f,"Turn:- X",{255,0,0,255});
            
            pl1.r.x=3*(w+gap)+50;
            pl2.r.x=3*(w+gap)+50;
            turn.r.x=3*(w+gap)+50;
            
            pl2.r.y=50;
            turn.r.y=100;        

            for (auto& c : counter){
                c = 0;
            }
        }
        void update(tFont& f){
            auto mouse=tMGetRect();

            if (mouse.x < 3*(w+gap) && mouse.y < 3*(w+gap)){
                if (tMIsPr(1)){
                    if (modex && xi < 5){
                        if (!grid[(mouse.x/(w+gap))][(mouse.y/(w+gap))]){
                            x[xi].autoset();
                            x[xi].r.x=((mouse.x/(w+gap)) * (w+gap))+gap/2;
                            x[xi].r.y=((mouse.y/(w+gap)) * (w+gap))+gap/2;
                            xi++;

                            grid[(mouse.x/(w+gap))][(mouse.y/(w+gap))]=vval;
                            modex = !modex;
                            
                            if (xi == 5){
                                turn.set(f,"Turn:- ");
                            }
                            else {
                                turn.set(f,"Turn:- O",{0,0,255,255});
                            }
                            auto mx=mouse.x/(w+gap);
                            auto my=mouse.y/(w+gap);
                            
                            if ((mx+my) == 2){
                                counter[0]+=vval;
                            }
                            if (my == 2){
                                counter[1]+=vval;
                            }
                            if (my == 1){
                                counter[2]+=vval;
                            }
                            if (my == 0){
                                counter[3]+=vval;
                            }
                            if (mx == my){
                                counter[4]+=vval;
                            }
                            if (mx == 0){
                                counter[5]+=vval;
                            }
                            if (mx == 1){
                                counter[6]+=vval;
                            }
                            if (mx == 2){
                                counter[7]+=vval;
                            }
                        }
                    }
                    else if (oi < 4){
                        if (!grid[(mouse.x/(w+gap))][(mouse.y/(w+gap))]){
                            o[oi].autoset();
                            o[oi].r.x=((mouse.x/(w+gap)) * (w+gap))+gap/2;
                            o[oi].r.y=((mouse.y/(w+gap)) * (w+gap))+gap/2;
                            oi++;
                            
                            grid[(mouse.x/(w+gap))][(mouse.y/(w+gap))]=vval;
                            modex = !modex;
                            turn.set(f,"Turn:- X",{255,0,0,255});

                            auto mx=mouse.x/(w+gap);
                            auto my=mouse.y/(w+gap);
                            
                            if ((mx+my) == 2){
                                counter[0]-=vval;
                            }
                            if (my == 2){
                                counter[1]-=vval;
                            }
                            if (my == 1){
                                counter[2]-=vval;
                            }
                            if (my == 0){
                                counter[3]-=vval;
                            }
                            if (mx == my){
                                counter[4]-=vval;
                            }
                            if (mx == 0){
                                counter[5]-=vval;
                            }
                            if (mx == 1){
                                counter[6]-=vval;
                            }
                            if (mx == 2){
                                counter[7]-=vval;
                            }
                        }
                    }
                }
            }
        }
        void draw(){
            if (tKIsPr(SDLK_p)){
                for (auto& c : counter){
                    if (c == 3){
                        std::cout << "X won\n";
                        break;
                    }
                    else if (c == -3){
                        std::cout << "O won\n";
                        break;
                    }
                }
            }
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
            img.r.x=0;
            
            for (auto& xo : x){
                if (!(xo.r.w == 0)){
                    xo.draw();
                }
            }
            
            for (auto& oo : o){
                if (!(oo.r.w == 0)){
                    oo.draw();
                }
            }
            
            pl1.draw();
            pl2.draw();
            turn.draw();
        }
};
bool tInit();
void tRun(){
    if (!tInit()){
        std::cerr << SDL_GetError() << "\n";
        return;
    }

    SDL_Event e;
    bool running=true;
    tFont f("assets/font.ttf");
    game TicTacToe(f);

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