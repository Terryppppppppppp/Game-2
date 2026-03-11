#include "Story.h"
#include "Utils.h"
#include "data/DataCenter.h"
#include "data/ImageCenter.h"
#include "data/FontCenter.h"
#include <algorithm>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_ttf.h>
#include <string.h>
#include "shapes/Point.h"
#include "shapes/Rectangle.h"
#define getW(x) al_get_bitmap_width(x)
#define getH(x) al_get_bitmap_height(x)
#define rect(p1, p2) Rectangle(p1.x, p1.y, p2.x, p2.y)
namespace Setting {
	static constexpr char next_btn_root_path[] = "./assets/image/next_btn_" ;
    static constexpr char back_btn_root_path[] = "./assets/image/back_btn_" ;
	static const Point next_btn_pos[] = {
		Point(1100, 646), // really position
		Point(905, 600), // hitbox left-up
		Point(1095, 692)  // hitbox right-down
	};
    static const Point back_btn_pos[] = {
		Point(125, 646), // really position
		Point(450, 600), // hitbox left-up
		Point(830, 696)  // hitbox right-down
	};
}

void
STORY::init() {
	ImageCenter *IC = ImageCenter::get_instance();
	for (int i = 0; i < 2; i++){
		sprintf(rootPath, "%s%d.png", Setting::next_btn_root_path, i);
		get<0>(next_btn[i]) = IC->get(rootPath);
		int w = getW(get<0>(next_btn[i]));
		int h = getH(get<0>(next_btn[i]));
		get<1>(next_btn[i]) = Point(Setting::next_btn_pos[0].x-w/2, Setting::next_btn_pos[0].y-h/2);
		get<2>(next_btn[i]) = Point(Setting::next_btn_pos[0].x-w/2, Setting::next_btn_pos[0].y-h/2);
		get<3>(next_btn[i]) = Point(Setting::next_btn_pos[0].x+w/2, Setting::next_btn_pos[0].y+h/2);

        sprintf(rootPath, "%s%d.png", Setting::back_btn_root_path, i);
		get<0>(back_btn[i]) = IC->get(rootPath);
		w = getW(get<0>(back_btn[i]));
		h = getH(get<0>(back_btn[i]));
		get<1>(back_btn[i]) = Point(Setting::back_btn_pos[0].x-w/2, Setting::back_btn_pos[0].y-h/2);
		get<2>(back_btn[i]) = Point(Setting::back_btn_pos[0].x-w/2, Setting::back_btn_pos[0].y-h/2);
		get<3>(back_btn[i]) = Point(Setting::back_btn_pos[0].x+w/2, Setting::back_btn_pos[0].y+h/2);
	}
	debug_log("<Story> state: change to HALT\n");
	state = STATE::HALT;
	on_next = 0;
    on_back = 0;
}

void
STORY::update() {
	DataCenter *DC = DataCenter::get_instance();
	const Point &mouse = DC->mouse;
	
	switch(state) {
		case STATE::HALT: {
			auto [bitmap, p, p1, p2] = next_btn[on_next];
			if(mouse.overlap(rect(p1,p2))) {
				on_next = 1;
				debug_log("<Story> state: change to HOVER\n");
				state = STATE::HOVER;
				break;
			}
			

            auto [b, ba, ba1, ba2] = back_btn[on_back];
			if(mouse.overlap(rect(ba1,ba2))) {
				on_back = 1;
				debug_log("<Story> state: change to HOVER\n");
				state = STATE::HOVER;
				break;
			}
			break;
		} case STATE::HOVER: {
			auto [bitmap, p, p1, p2] = next_btn[on_next];
			if(on_next != 0 &&!mouse.overlap(rect(p1,p2))) {
				on_next = 0;
				debug_log("<Story> state: change to HALT\n");
				state = STATE::HALT;
				break;
			}

            auto [b, ba, ba1, ba2] = back_btn[on_back];
			if(on_back != 0 && !mouse.overlap(rect(ba1,ba2))) {
				on_back = 0;
				debug_log("<Story> state: change to HALT\n");
				state = STATE::HALT;
				break;
			}
			// click mouse left button
			if(DC->mouse_state[1] && !DC->prev_mouse_state[1]) {
				debug_log("<Story> state: change to SELECT\n");
                if(on_next == 1){
                    state = STATE::SELECT_NEXT;
                }else if(on_back == 1){
                    state = STATE::SELECT_BACK;
                }
				
			}
			break;
		}default:{
		}
	}
}

void
STORY::draw() {
	auto [bitmap, p, p1, p2] = next_btn[on_next];
	al_draw_bitmap(bitmap, p.x, p.y, 0);
    auto [b, ba, ba1, ba2] = back_btn[on_back];
	al_draw_bitmap(b, ba.x, ba.y, 0);
}
