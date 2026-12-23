#include "app.h"
#include "game.h"
#include <exception>
#include <string>

int main(int argc,char** argv){
    for (int i=1;i<argc;i++){
        auto arg = std::string(argv[i]);
        if (arg == "-score="){
            if (i+1 < argc){
                try {
                    int score = std::stoi(std::string(argv[i+1]));
                    if (score > 0 && score < 100){
                        scoreneeded=score;
                    }
                }
                catch(std::exception& e){

                }
            }
        }
        else if (arg == "-quick"){
            timeneeded=0;
        }
        else if (arg == "-time="){
            if (i+1 < argc){
                try {
                    int time = std::stoi(std::string(argv[i+1]));
                    if (time >= 10 && time < 100){
                        maxtime=time;
                    }
                }
                catch(std::exception& e){

                }
            }
        }
        else if (arg == "-sound="){
            if (i+1 < argc){
                if (std::string(argv[i+1]) == "on"){\
                    sound=true;
                }
                else if (std::string(argv[i+1]) == "off"){
                    sound=false;
                }
            }
        }
    }
    tRun();
    tQuit();
}