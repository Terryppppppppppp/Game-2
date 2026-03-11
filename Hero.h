#ifndef HERO_H_INCLUDED
#define HERO_H_INCLUDED
using namespace std;

#include "Object.h"
#include <map>
#include <string>

enum class HeroState {
	RIGHT,
    LEFT,
    FRONT,
    BACK, 
    HeroState_MAX
};

class Hero : public Object{

    public:
        void init();
        void update();
        void draw();
    private:
    HeroState state = HeroState::FRONT;
    double speed = 5;
    map<HeroState ,string> gifPath;
};

#endif