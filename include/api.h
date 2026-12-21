#pragma once

#include "SDL_rect.h"
#include "SDL_render.h"
#include <memory>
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