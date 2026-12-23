#include "api.h"
#include "SDL_mixer.h"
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
tText::tText(tFont& f,const char* te,SDL_Color color){
    set(f,te,color);
}
void tText::set(tFont& f,const char* te,SDL_Color color){
    if (!f.get().get()){
        std::cerr << "Invalid Font\n";
        return;
    }
    if (std::string(te).empty()){
        std::cerr << "Text cant be empty\n";
        return;
    }
    auto t = TTF_RenderUTF8_Blended(f.get().get(), te,color);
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

tSound::tSound(){

}
tSound::tSound(const char* name){
    set(name);
}
void tSound::set(const char* name){
    auto m = Mix_LoadWAV(name);
    if (!m){
        std::cerr << Mix_GetError() << "\n";
        return;
    }
    ptr.reset(m,Mix_FreeChunk);
}
void tSound::play(){
    if (get().get()){
        Mix_PlayChannel(-1, get().get(),false);
    }
}
void tSound::setVol(int v){
    if (get().get()){
        if (v >= 0 && v<= 128){
            vol=v;
            Mix_VolumeChunk(get().get(), vol);
        }
    }
}
int tSound::getVol(){
    return vol;
}
std::shared_ptr<Mix_Chunk> tSound::get(){
    return ptr;
}

tMusic::tMusic(){

}
tMusic::tMusic(const char* name){
    set(name);
}
void tMusic::set(const char* name){
    auto m = Mix_LoadMUS(name);
    if (!m){
        std::cerr << Mix_GetError() << "\n";
        return;
    }
    ptr.reset(m, Mix_FreeMusic);
}
void tMusic::play(bool loops){
    if (get().get()){
        Mix_PlayMusic(get().get(), (loops ? 999 : 0));
    }
}
void tMusic::pause(){
    if (get().get()){
        if (!Mix_PausedMusic()){
            Mix_PauseMusic();
        }
    }
}
void tMusic::resume(){
    if (get().get()){
        if (Mix_PausedMusic()){
            Mix_ResumeMusic();
        }
    }
}
void tMusic::halt(){
    if (get().get()){
        Mix_HaltMusic();
    }
}
void tMusic::setVol(int v){
    if (v >= 0 && v <= 128){
        vol=v;
        Mix_VolumeMusic(vol);
    }
}
int tMusic::getVol(){
    return vol;
}
std::shared_ptr<Mix_Music> tMusic::get(){
    return ptr;
}