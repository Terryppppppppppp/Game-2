#include "StartScene.h"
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
	static constexpr char start_btn_root_path[] = "./assets/image/start_btn_" ;
	static const Point start_btn_pos[] = {
		Point(640, 648), // really position
		Point(450, 600), // hitbox left-up
		Point(830, 696)  // hitbox right-down
	};
}

void
STARTSCENE::init() {
	ImageCenter *IC = ImageCenter::get_instance();
	for (int i = 0; i < 2; i++){
		sprintf(rootPath, "%s%d.png", Setting::start_btn_root_path, i);
		get<0>(start_btn[i]) = IC->get(rootPath);
		int w = getW(get<0>(start_btn[i]));
		int h = getH(get<0>(start_btn[i]));
		get<1>(start_btn[i]) = Point(Setting::start_btn_pos[0].x-w/2, Setting::start_btn_pos[0].y-h/2);
		get<2>(start_btn[i]) = Setting::start_btn_pos[1];
		get<3>(start_btn[i]) = Setting::start_btn_pos[2];
	}
	debug_log("<StartScene> state: change to HALT\n");
	state = STATE::HALT;
	on_item = 0;
}

void
STARTSCENE::update() {
	DataCenter *DC = DataCenter::get_instance();
	const Point &mouse = DC->mouse;
	
	switch(state) {
		case STATE::HALT: {
			auto [bitmap, p, p1, p2] = start_btn[on_item];
			if(mouse.overlap(rect(p1,p2))) {
				on_item = 1;
				debug_log("<StartScene> state: change to HOVER\n");
				state = STATE::HOVER;
				break;
			}
			break;
		} case STATE::HOVER: {
			auto [bitmap, p, p1, p2] = start_btn[on_item];
			if(!mouse.overlap(rect(p1,p2))) {
				on_item = 0;
				debug_log("<StartScene> state: change to HALT\n");
				state = STATE::HALT;
				break;
			}
			// click mouse left button
			if(DC->mouse_state[1] && !DC->prev_mouse_state[1]) {
				debug_log("<StartScene> state: change to SELECT\n");
				state = STATE::SELECT;
			}
			break;
		}default:{
		}
	}
}

void
STARTSCENE::draw() {
	auto [bitmap, p, p1, p2] = start_btn[on_item];
	al_draw_bitmap(bitmap, p.x, p.y, 0);
}
