#pragma once

#include "SDL_mixer.h"
#include "SDL_rect.h"
#include "SDL_render.h"
#include <memory>
#include "SDL_ttf.h"
class tImage{
    std::shared_ptr<SDL_Texture> ptr;
    public:
        SDL_Rect r={0,0,0,0};
        tImage();
        tImage(const char* name,bool autoS=true);
        tImage(Uint8 r,Uint8 g,Uint8 b,bool autoS=true);
        tImage(SDL_Texture* t,bool autoS=true);
        void set(const char* name,bool autoS=true);
        void set(Uint8 r,Uint8 g,Uint8 b,bool autoS=true);
        void set(SDL_Texture* t,bool autoS=true);
        void autoset();
        void draw();
        std::shared_ptr<SDL_Texture> get();
};

class tFont{
    std::shared_ptr<TTF_Font> ptr;
    public:
        tFont();
        tFont(const char* name, int ptSize=32);
        tFont(TTF_Font* fo);
        void set(const char* name, int ptSize=32);
        void set(TTF_Font* fo);
        std::shared_ptr<TTF_Font> get();
};

class tText{
    std::string text;
    tImage i;
    public:
        SDL_Rect r={0,0,0,0};
        tText();
        tText(tFont& f,const char* te,SDL_Color color={255,255,255,255});
        void set(tFont& f,const char* te,SDL_Color color={255,255,255,255});
        void draw();
        std::string get();
};

class tSound{
    std::shared_ptr<Mix_Chunk> ptr;
    int vol=100;
    public:
        tSound();
        tSound(const char* name);
        void set(const char* name);
        void play();
        void setVol(int v);
        int getVol();
        std::shared_ptr<Mix_Chunk> get();
};

class tMusic{
    std::shared_ptr<Mix_Music> ptr;
    int vol=100;
    public:
        tMusic();
        tMusic(const char* name);
        void set(const char* name);
        void play(bool loops=true);
        void pause();
        void resume();
        void halt();
        void setVol(int v);
        int getVol();
        std::shared_ptr<Mix_Music> get();
};
