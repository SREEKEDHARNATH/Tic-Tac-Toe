#pragma once
#include "api.h"

inline int scoreneeded=5,maxtime=30;
inline Uint64 timeneeded=5000;
inline bool sound=true;
inline tMusic bg;
inline tSound click;
inline int pl1score=0,pl2score=0;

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
    tText status;
    tText scores[2];
    tText vs;
    bool firsttime=true;
    tSound win,tie,reload;
    int p1remsec,p2remsec;
    tText p1rem,p2rem;

    const int val=0;
    const int vval=1;

    int counter[8];
    
    public:
        game(tFont& f);
        void update(tFont& f);
        void draw();
        bool hasfinished();
        void reset(tFont& f);
};