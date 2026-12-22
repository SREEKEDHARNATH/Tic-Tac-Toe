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

bool buttons[3]={false};
bool prvbuttons[3]={false};
int x=0,y=0;
float scrlx=0,scrly=0;

void tMReg(SDL_MouseMotionEvent m){
    x=m.x;
    y=m.y;
}
void tMReg(SDL_MouseWheelEvent w){
    scrlx=w.preciseX;
    scrly=w.preciseY;

    if (w.direction == SDL_MOUSEWHEEL_FLIPPED){
        scrlx*=-1;
        scrly*=-1;
    }
}
void tMReg(SDL_MouseButtonEvent b){
    if (b.button > 0 && b.button < 4){
        buttons[b.button-1]=(b.state==SDL_PRESSED);
    }
}
bool tMIsPr(int b){
    if (b > 0 && b < 4){
        return buttons[b-1] && !prvbuttons[b-1];
    }
    return false;
}
bool tMIsDo(int b){
    if (b > 0 && b < 4){
        return buttons[b-1];
    }
    return false;
}
int tMGetX(){
    return x;
}
int tMGetY(){
    return y;
}
float tMGetScrlx(){
    return scrlx;
}
float tMGetScrly(){
    return scrly;
}
void tMU(){
    for (int i=0;i<3;i++){
        prvbuttons[i]=buttons[i];
    }
    scrlx=0;
    scrly=0;
}
SDL_Rect tMGetRect(){
    return {x,y,1,1};
}