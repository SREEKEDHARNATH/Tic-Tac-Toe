#include "listeners.h"
#include "SDL_events.h"
#include "SDL_keycode.h"
#include "SDL_scancode.h"

bool keys[SDL_NUM_SCANCODES]={false};
bool prvkeys[SDL_NUM_SCANCODES]={false};

void tKReg(SDL_KeyboardEvent k){
    if (k.keysym.scancode > 0 && k.keysym.scancode < SDL_NUM_SCANCODES){
        keys[k.keysym.scancode]=(k.state==SDL_PRESSED);
    }
}
bool tKIsPr(SDL_KeyCode k){
    return tKIsPr(SDL_GetScancodeFromKey(k));
}
bool tKIsPr(SDL_Scancode sc){
    if (sc > 0 && sc < SDL_NUM_SCANCODES){
        return keys[sc] && !prvkeys[sc];
    }
    return false;
}
bool tKIsDo(SDL_KeyCode k){
    return tKIsDo(SDL_GetScancodeFromKey(k));
}
bool tKIsDo(SDL_Scancode sc){
    if (sc > 0 && sc < SDL_NUM_SCANCODES){
        return keys[sc];
    }
    return false;
}
void tKU(){
    for (int i=1;i<SDL_NUM_SCANCODES;i++){
        prvkeys[i] = keys[i];
    }
}