#include "api.h"
#include "SDL_pixels.h"
#include "SDL_render.h"
#include <iostream>
#include <memory>
#include "SDL_image.h"
#include "SDL_ttf.h"
#include "app.h"

tImage::tImage(){

}
tImage::tImage(const char* name,bool autoS){
    set(name,autoS);
}
tImage::tImage(Uint8 re,Uint8 g,Uint8 b,bool autoS){
    set(re,g,b,autoS);
}
tImage::tImage(SDL_Texture* t,bool autoS){
  set(t,autoS);  
}
void tImage::set(const char* name,bool autoS){
    auto t = IMG_LoadTexture(tGetRenderer(), name);
    if (!t){
        std::cerr << IMG_GetError() << "\n";
        return;
    }
    ptr.reset(t,SDL_DestroyTexture);
    if (autoS){
        autoset();
    }

}
void tImage::set(Uint8 re,Uint8 g,Uint8 b,bool autoS){
    auto surf = SDL_CreateRGBSurface(0,32,32,32,0,0,0,0);
    if (!surf){
        std::cerr << SDL_GetError() << "\n";
    }
    auto color = SDL_MapRGB(surf->format, re, g, b);
    SDL_FillRect(surf,NULL,color);
    auto t = SDL_CreateTextureFromSurface(tGetRenderer(),surf);
    SDL_FreeSurface(surf);
    if (!t){
        std::cerr << SDL_GetError() << "\n";
        return;
    }
    ptr.reset(t,SDL_DestroyTexture);
    if (autoS){
        autoset();
    }
}
void tImage::set(SDL_Texture* t,bool autoS){
    if (t){
        ptr.reset(t,SDL_DestroyTexture);
        if (autoS){
            autoset();
        }
    }
}
void tImage::autoset(){
    if (get().get()){
        SDL_QueryTexture(get().get(), NULL, NULL, &r.w, &r.h);
    }
}
void tImage::draw(){
    if (get().get()){
        if (r.w == 0 || r.h == 0){
            SDL_RenderCopy(tGetRenderer(),get().get(),NULL,NULL);
        }
        else {
            SDL_RenderCopy(tGetRenderer(),get().get(),NULL,&r);
        }
    }
}
std::shared_ptr<SDL_Texture> tImage::get(){
    return ptr;
}

tFont::tFont(){

}
tFont::tFont(const char* name, int ptSize){
    set(name,ptSize);
}
tFont::tFont(TTF_Font* fo){
    set(fo);
}
void tFont::set(const char* name, int ptSize){
    auto f = TTF_OpenFont(name, ptSize);
    if (!f){
        std::cerr << TTF_GetError() << "\n";
        return;
    }
    ptr.reset(f,TTF_CloseFont);
}
void tFont::set(TTF_Font* fo){
    if (fo){
        ptr.reset(fo,TTF_CloseFont);
    }
}
std::shared_ptr<TTF_Font> tFont::get(){
    return ptr;
}

tText::tText(){

}
tText::tText(tFont& f,const char* te){
    set(f,te);
}
void tText::set(tFont& f,const char* te){
    if (!f.get().get()){
        std::cerr << "Invalid Font\n";
        return;
    }
    if (std::string(te).empty()){
        std::cerr << "Text cant be empty\n";
        return;
    }
    auto t = TTF_RenderUTF8_Blended(f.get().get(), te, {255,255,255,255});
    if (!t){
        std::cerr << TTF_GetError() << "\n";
        return;
    }
    auto tex = SDL_CreateTextureFromSurface(tGetRenderer(), t);
    if (!tex){
        std::cerr << SDL_GetError() << "\n";
        return;
    }
    i.set(tex);
    r=i.r;
}
void tText::draw(){
    i.r=r;
    i.draw();
}
std::string tText::get(){
    return text;
}