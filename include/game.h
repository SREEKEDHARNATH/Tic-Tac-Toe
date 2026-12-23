#pragma once
#include "api.h"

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
    bool firsttime=true;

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