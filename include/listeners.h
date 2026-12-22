#pragma once
#include "SDL_events.h"
#include "SDL_keycode.h"

void tKReg(SDL_KeyboardEvent k);
bool tKIsPr(SDL_KeyCode k);
bool tKIsPr(SDL_Scancode sc);
bool tKIsDo(SDL_KeyCode k);
bool tKIsDo(SDL_Scancode sc);
void tKU();

void tMReg(SDL_MouseMotionEvent m);
void tMReg(SDL_MouseWheelEvent w);
void tMReg(SDL_MouseButtonEvent b);
bool tMIsPr(int b);
bool tMIsDo(int b);
int tMGetX();
int tMGetY();
float tMGetScrlx();
float tMGetScrly();
void tMU();
SDL_Rect tMGetRect();