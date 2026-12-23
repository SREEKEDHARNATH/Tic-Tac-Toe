#include "game.h"
#include "SDL_timer.h"
#include "app.h"
#include "listeners.h"
#include <format>

game::game(tFont& f){
    reset(f);
    if (sound){
        win.set("assets/win.mp3");
        tie.set("assets/tie.mp3");
        click.set("assets/click.mp3");
        reload.set("assets/reload.mp3");
        bg.set("assets/bg.mp3");
        bg.setVol(50);
        bg.play();
    }
}

void game::update(tFont& f){
    if (pl1score == scoreneeded){
        status.set(f,"X Won bye",{255,0,0,255});
        static Uint64 start=SDL_GetTicks64();
        if ((SDL_GetTicks64()-start) > 3000){
            tClose();
        }
    }
    else if (pl2score == scoreneeded){
        status.set(f,"O Won bye",{0,0,255,255});
        static Uint64 start=SDL_GetTicks64();
        if ((SDL_GetTicks64()-start) > 3000){
            tClose();
        }
    }
    else {
        auto mouse=tMGetRect();
    
        bool somewon=false;
        for (int i=0;i<8;i++){
            if (counter[i] == 3 || counter[i] == -3){
                somewon=true;
                break;
            }
        }
        if (!somewon && firsttime){
            if (p2remsec < 1){
                status.set(f,"X Won on time",{255,0,0,255});
                pl1score++;
                win.play();
                status.r.x=3*(w+gap)+20;
                firsttime=false;
            }
            else if (p1remsec < 1){
                status.set(f,"O Won on time",{0,0,255,255});
                pl2score++;
                win.play();
                status.r.x=3*(w+gap)+20;
                firsttime=false;
            }
        }
        if (mouse.x < 3*(w+gap) && mouse.y < 3*(w+gap) && firsttime){
            if (tMIsPr(1) && !somewon){
                if (modex && xi < 5){
                    if (!grid[(mouse.x/(w+gap))][(mouse.y/(w+gap))]){
                        click.play();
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
                        click.play();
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
    
        if (firsttime){
            bool won=false;
            for (int i=0;i<8;i++){
                if (counter[i] == 3){
                    status.set(f,"X Won",{255,0,0,255});
                    pl1score++;
                    win.play();
                    won=true;
                }
                if (counter[i] == -3){
                    pl2score++;
                    status.set(f,"O Won",{0,0,255,255});
                    win.play();
                    won=true;
                }
            }
            if ((status.get().empty() || status.get() == " ") && !won){
                if (xi == 5 && oi == 4){
                    status.set(f,"Tie");
                    firsttime=false;
                    tie.play();
                }
            }
        }
    
        static Uint64 p1start=SDL_GetTicks64();
        static Uint64 p2start=SDL_GetTicks64();
        if (firsttime){
            if (modex){
                p2start=SDL_GetTicks64();
                if ((SDL_GetTicks64()-p1start) > 1000){
                    p1start=SDL_GetTicks64();
                    p1remsec--;
                    p1rem.set(f,std::format("{}s",p1remsec).c_str(),{255,0,0,255});
                }
            }
            else {
                p1start=SDL_GetTicks64();
                if ((SDL_GetTicks64()-p2start) > 1000){
                    p2start=SDL_GetTicks64();
                    p2remsec--;
                    p2rem.set(f,std::format("{}s",p2remsec).c_str(),{0,0,255,255});
                }
            }
        }
        else {
            p1start=SDL_GetTicks64();
            p2start=SDL_GetTicks64();
        }
    }
}

void game::draw(){
    if (firsttime){
        for (int i=0;i<8;i++){
            if (counter[i] == 3){
                firsttime=false;
                if (i == 0){
                    for (auto& image : x){
                        if (((image.r.x/(w+gap))+(image.r.y/(w+gap)))==2){
                            auto r = image.r;
                            image.set("assets/red-x-diag2.png");
                            image.r=r;
                        }
                    }
                }
                if (i == 1){
                    for (auto& image : x){
                        if ((image.r.y/(w+gap))==2){
                            auto r = image.r;
                            image.set("assets/red-x-mid.png");
                            image.r=r;
                        }
                    }
                }
                if (i == 2){
                    for (auto& image : x){
                        if ((image.r.y/(w+gap))==1){
                            auto r = image.r;
                            image.set("assets/red-x-mid.png");
                            image.r=r;
                        }
                    }
                }
                if (i == 3){
                    for (auto& image : x){
                        if ((image.r.y/(w+gap))==0){
                            auto r = image.r;
                            image.set("assets/red-x-mid.png");
                            image.r=r;
                        }
                    }
                }
                if (i == 4){
                    for (auto& image : x){
                        if (((image.r.x/(w+gap))==(image.r.y/(w+gap)))){
                            auto r = image.r;
                            image.set("assets/red-x-diag1.png");
                            image.r=r;
                        }
                    }
                }
                if (i == 5){
                    for (auto& image : x){
                        if ((image.r.x/(w+gap))==0){
                            auto r = image.r;
                            image.set("assets/red-x-straight.png");
                            image.r=r;
                        }
                    }
                }
                if (i == 6){
                    for (auto& image : x){
                        if ((image.r.x/(w+gap))==1){
                            auto r = image.r;
                            image.set("assets/red-x-straight.png");
                            image.r=r;
                        }
                    }
                }
                if (i == 7){
                    for (auto& image : x){
                        if ((image.r.x/(w+gap))==2){
                            auto r = image.r;
                            image.set("assets/red-x-straight.png");
                            image.r=r;
                        }
                    }
                }
                break;
            }
            else if (counter[i] == -3){
                firsttime=false;
                if (i == 0){
                    for (auto& image : o){
                        if (((image.r.x/(w+gap))+(image.r.y/(w+gap)))==2){
                            auto r = image.r;
                            image.set("assets/blue-circle-diag2.png");
                            image.r=r;
                        }
                    }
                }
                if (i == 1){
                    for (auto& image : o){
                        if ((image.r.y/(w+gap))==2){
                            auto r = image.r;
                            image.set("assets/blue-circle-mid.png");
                            image.r=r;
                        }
                    }
                }
                if (i == 2){
                    for (auto& image : o){
                        if ((image.r.y/(w+gap))==1){
                            auto r = image.r;
                            image.set("assets/blue-circle-mid.png");
                            image.r=r;
                        }
                    }
                }
                if (i == 3){
                    for (auto& image : o){
                        if ((image.r.y/(w+gap))==0){
                            auto r = image.r;
                            image.set("assets/blue-circle-mid.png");
                            image.r=r;
                        }
                    }
                }
                if (i == 4){
                    for (auto& image : o){
                        if (((image.r.x/(w+gap))==(image.r.y/(w+gap)))){
                            auto r = image.r;
                            image.set("assets/blue-circle-diag1.png");
                            image.r=r;
                        }
                    }
                }
                if (i == 5){
                    for (auto& image : o){
                        if ((image.r.x/(w+gap))==0){
                            auto r = image.r;
                            image.set("assets/blue-circle-straight.png");
                            image.r=r;
                        }
                    }
                }
                if (i == 6){
                    for (auto& image : o){
                        if ((image.r.x/(w+gap))==1){
                            auto r = image.r;
                            image.set("assets/blue-circle-straight.png");
                            image.r=r;
                        }
                    }
                }
                if (i == 7){
                    for (auto& image : o){
                        if ((image.r.x/(w+gap))==2){
                            auto r = image.r;
                            image.set("assets/blue-circle-straight.png");
                            image.r=r;
                        }
                    }
                }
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
    
    p1rem.draw();
    p2rem.draw();
    vs.draw();
    scores[0].draw();
    scores[1].draw();
    pl1.draw();
    pl2.draw();
    turn.draw();
    status.draw();
}

bool game::hasfinished(){
    return !firsttime;
}
void game::reset(tFont& f){
    img.set(74, 7, 66);
    for (int i=0;i<5;i++){
        x[i].r={0,0,0,0};
        x[i].set("assets/red-x.png",false);
    }
            
    for (int i=0;i<4;i++){
        o[i].r={0,0,0,0};
        o[i].set("assets/blue-circle.png",false);
    }
            
    for (auto& g : grid){
        for (auto& gg : g){
            gg=val;
        }
    }
    p1rem.set(f,std::format("{}s",maxtime).c_str(),{255,0,0,255});
    p2rem.set(f,std::format("{}s",maxtime).c_str(),{0,0,255,255});

    scores[0].set(f,std::format("P1: {}",pl1score).c_str(),{255,0,0,255});
    scores[1].set(f,std::format("P2: {}",pl2score).c_str(),{0,0,255,255});
    
    vs.set(f,"vs");
    pl1.set(f,"Player1 = X",{255,0,0,255});
    pl2.set(f,"Player2 = O",{0,0,255,255});
    turn.set(f,"Turn:- X",{255,0,0,255});
    status.set(f, "Play");    

    scores[0].r.x=3*(w+gap)+50;
    vs.r.x=scores[0].r.x+scores[0].r.w+10;
    scores[1].r.x=vs.r.x+vs.r.w+10;
    
    p1rem.r.x=50;
    p2rem.r.x=3*(w+gap)+50;

    pl1.r.x=3*(w+gap)+50;
    pl2.r.x=3*(w+gap)+50;
    turn.r.x=3*(w+gap)+50;
    status.r.x=3*(w+gap)+50;
    
    p1rem.r.y=325;
    p2rem.r.y=325;
    
    pl1.r.y=50;
    pl2.r.y=100;
    turn.r.y=150;
    status.r.y=200;

    for (auto& c : counter){
        c = 0;
    }
    firsttime=true;
    xi=0;
    oi=0;
    modex=true;

    p1remsec=maxtime;
    p2remsec=maxtime;
    
    reload.play();
}