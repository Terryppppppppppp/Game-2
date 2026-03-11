#include "Hero.h"
#include <cstdio>
#include "data/DataCenter.h"
#include "data/GIFCenter.h"
#include "shapes/Rectangle.h"

namespace HeroSetting {
	static constexpr char monster_imgs_root_path[40] = "./assets/gif/Hero";
	static constexpr char gif_prefix[][10] = {
		"right", "left", "front", "back"
	};
}


void Hero::init(){
    for(size_t i = 0;i<static_cast<size_t>(HeroState::HeroState_MAX);i++){
        char buffer[50];
        sprintf(
            buffer, "%s/dragonite_%s.gif",
            HeroSetting::monster_imgs_root_path,
            HeroSetting::gif_prefix[i]
        );
        gifPath[static_cast<HeroState>(i)] = string (buffer);
    }
    DataCenter *DC = DataCenter::get_instance();
    GIFCenter *GIFC = GIFCenter::get_instance();
    ALGIF_ANIMATION *gif = GIFC->get(gifPath[HeroState::FRONT]);
    shape.reset(new Rectangle{
        DC->window_width/2,
        DC->window_height/2,
        DC->window_width/2 + gif->width,
        DC->window_height/2 + gif->height,
    });

}
void Hero::update(){
    DataCenter *DC = DataCenter::get_instance();

    if(DC->key_state[ALLEGRO_KEY_UP]){
        shape->update_center_y(shape->center_y() - speed);
        state = HeroState::BACK;
    }
    else if(DC->key_state[ALLEGRO_KEY_DOWN]){
        shape->update_center_y(shape->center_y() + speed);
        state = HeroState::FRONT;
    }
    else if(DC->key_state[ALLEGRO_KEY_RIGHT]){
        shape->update_center_x(shape->center_x() + speed);
        state = HeroState::RIGHT;
    }
    else if(DC->key_state[ALLEGRO_KEY_LEFT]){
        shape->update_center_x(shape->center_x() - speed);
        state = HeroState::LEFT;
    }
}
void Hero::draw(){
    GIFCenter *GIFC = GIFCenter::get_instance();
	
	ALGIF_ANIMATION *gif = GIFC->get(gifPath[state]);
	algif_draw_gif(
		gif,
		shape->center_x() - gif->width / 2,
		shape->center_y() - gif->height / 2, 0);
}