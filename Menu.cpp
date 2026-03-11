#include "Menu.h"
#include "Utils.h"
#include "data/DataCenter.h"
#include "data/ImageCenter.h"
#include "data/FontCenter.h"
#include "shapes/Point.h"
#include "shapes/Rectangle.h"
#include <string.h>
#define getW(x) al_get_bitmap_width(x)
#define getH(x) al_get_bitmap_height(x)
#define rect(p1, p2) Rectangle(p1.x, p1.y, p2.x, p2.y)

namespace Setting {
	static constexpr char stage_root_path[] = "./assets/image/stage/stage_btn_" ;
	static constexpr char pass_root_path[] = "./assets/image/pass_" ;
	static constexpr char stage_on_root_path[] = "./assets/image/stage/stage_btn_on_" ;
	static constexpr char exit_root_path[] = "./assets/image/exit_" ;
	static constexpr char info_root_path[] = "./assets/image/info_" ;
	static constexpr char sound_root_path[] = "./assets/image/sound_btn_" ;
	static const Point sound_pos(1140, 575);
	static const Point info_pos(1140, 500);
	static const Point exit_pos(72, 582);
	static const Point pass_pos[4] = {
		Point(768, 249), Point(768, 352), Point(768, 455), Point(768, 558)
	};
	static const Point btn[][3] = {
		{Point(573,277), Point(400,240), Point(746,318)},  // stage 1
		{Point(573,383), Point(400,344), Point(746,422)},  // stage 2
		{Point(573,487), Point(400,448), Point(746,526)},  // stage 3
		{Point(573,591), Point(400,552), Point(746,630)},  // stage 4
	};
}
enum { REAL, LEFT_UP, RIGHT_DOWN };

void
MENU::init() {
	ImageCenter *IC = ImageCenter::get_instance();
	for (int i = 0; i < 4; i++){
		sprintf(rootPath, "%s%d.png", Setting::stage_root_path, i);
		get<0>(stage_btn[i]) = IC->get(rootPath);
		int w = getW(get<0>(stage_btn[i]));
		int h = getH(get<0>(stage_btn[i]));
		get<1>(stage_btn[i]) = Point(Setting::btn[i][REAL].x-w/2, Setting::btn[i][REAL].y-h/2);
		get<2>(stage_btn[i]) = Setting::btn[i][LEFT_UP];
		get<3>(stage_btn[i]) = Setting::btn[i][RIGHT_DOWN];
		
		sprintf(rootPath, "%s%d.png", Setting::stage_on_root_path, i);
		get<0>(stage_btn_on[i]) = IC->get(rootPath);
		w = getW(get<0>(stage_btn_on[i]));
		h = getH(get<0>(stage_btn_on[i]));
		get<1>(stage_btn_on[i]) = Point(Setting::btn[i][REAL].x-w/2, Setting::btn[i][REAL].y-h/2);
		get<2>(stage_btn_on[i]) = Setting::btn[i][LEFT_UP];
		get<3>(stage_btn_on[i]) = Setting::btn[i][RIGHT_DOWN];

	}for (int i = 0; i < 2; i++){
		sprintf(rootPath, "%s%d.png", Setting::pass_root_path, i);
		pass_btn[i] = IC->get(rootPath);
		sprintf(rootPath, "%s%d.png", Setting::sound_root_path, i);
		get<0>(sound_btn[i]) = IC->get(rootPath);		
		get<1>(sound_btn[i]) = Setting::sound_pos;
		int w = getW(get<0>(sound_btn[i]));
		int h = getH(get<0>(sound_btn[i])); 
		get<2>(sound_btn[i]) = Setting::sound_pos;
		get<3>(sound_btn[i]) = Point(Setting::sound_pos.x+w, Setting::sound_pos.y+h);
		sprintf(rootPath, "%s%d.png", Setting::exit_root_path, i);
		get<0>(exit_btn[i]) = IC->get(rootPath);		
		get<1>(exit_btn[i]) = Setting::exit_pos;
		w = getW(get<0>(exit_btn[i]));
		h = getH(get<0>(exit_btn[i])); 
		get<2>(exit_btn[i]) = Setting::exit_pos;
		get<3>(exit_btn[i]) = Point(Setting::exit_pos.x+w, Setting::exit_pos.y+h);
		sprintf(rootPath, "%s%d.png", Setting::info_root_path, i);
		get<0>(info_btn[i]) = IC->get(rootPath);		
		get<1>(info_btn[i]) = Setting::info_pos;
		w = getW(get<0>(info_btn[i]));
		h = getH(get<0>(info_btn[i])); 
		get<2>(info_btn[i]) = Setting::info_pos;
		get<3>(info_btn[i]) = Point(Setting::info_pos.x+w, Setting::info_pos.y+h);
	}
	debug_log("<Menu> state: change to HALT\n");
	state = STATE::HALT;
	nextStage = SoundOff = OnSound = OnExit = OnInfo = Info = 0;
	on_item = -1;
}

void
MENU::update() {
	DataCenter *DC = DataCenter::get_instance();
	const Point &mouse = DC->mouse;

	switch(state) {
		case STATE::HALT: {
			for(size_t i = 0; i < 4; ++i) {
				auto [bitmap, p, p1, p2] = stage_btn[i];
				if(mouse.overlap(rect(p1,p2))) {
					nextStage = on_item = i;
					debug_log("<Menu> state: change to HOVER\n");
					state = STATE::HOVER;
					break;
				}
			}
			auto [s, sp, sp1, sp2] = sound_btn[SoundOff];
			if(mouse.overlap(rect(sp1,sp2))) {
				OnSound = 1;
				debug_log("<Stage> state: change to HOVER\n");
				state = STATE::HOVER;
				break;
			}
			auto [e, ep, ep1, ep2] = exit_btn[SoundOff];
			if(mouse.overlap(rect(ep1,ep2))) {
				OnExit = 1;
				debug_log("<Stage> state: change to HOVER\n");
				state = STATE::HOVER;
				break;
			}
			auto [i, ip, ip1, ip2] = exit_btn[0];
			if(mouse.overlap(rect(ip1,ip2))) {
				OnInfo = 1;
				debug_log("<Stage> state: change to HOVER\n");
				state = STATE::HOVER;
				break;
			}
			break;
		} case STATE::HOVER: {
			auto [bitmap, p, p1, p2] = stage_btn[on_item];
			if(on_item != -1 && !mouse.overlap(rect(p1,p2))) {
				nextStage = on_item = -1;
				debug_log("<Menu> state: change to HALT\n");
				state = STATE::HALT;
			}
			auto [s, sp, sp1, sp2] = sound_btn[SoundOff];
			if(OnSound != 0 && !mouse.overlap(rect(sp1,sp2))) {
				OnSound = 0;
				debug_log("<Menu> state: change to HALT\n");
				state = STATE::HALT;
			}
			auto [e, ep, ep1, ep2] = exit_btn[SoundOff];
			if(OnExit != 0 && !mouse.overlap(rect(ep1,ep2))) {
				OnExit = 0;
				debug_log("<Menu> state: change to HALT\n");
				state = STATE::HALT;
			}
			auto [i, ip, ip1, ip2] = exit_btn[0];
			if(OnInfo != 0 && !mouse.overlap(rect(ip1,ip2))) {
				OnInfo = 0;
				debug_log("<Menu> state: change to HALT\n");
				state = STATE::HALT;
			}
			// click mouse left button
			if(DC->mouse_state[1] && !DC->prev_mouse_state[1]) {
				debug_log("<Menu> state: change to SELECT\n");
				state = STATE::SELECT;
			}
			break;
		} case STATE::SELECT:{
			state = STATE::HALT;
			SoundOff = SoundOff ^ OnSound;
			on_item = -1;
			if(OnExit) Exit = 1;
			if(OnInfo) Info = 1;
		}
	}
}

void
MENU::draw() {
	for(int i = 0; i < 4; ++i) {
		if(on_item == i){
			auto [bitmap, p, p1, p2] = stage_btn_on[i];
			al_draw_bitmap(bitmap, p.x, p.y, 0);
		}else {
			auto [bitmap, p, p1, p2] = stage_btn[i];
			al_draw_bitmap(bitmap, p.x, p.y, 0);
		}
	}
	auto [h, hp, hp1, hp2] = sound_btn[SoundOff^OnSound];
	al_draw_bitmap(h, hp.x, hp.y, 0);
	auto [e, ep, ep1, ep2] = exit_btn[OnExit];
	al_draw_bitmap(e, ep.x, ep.y, 0);
	for(int i = 0; i < 4; i++)
		al_draw_bitmap(pass_btn[pass[i]], Setting::pass_pos[i].x, Setting::pass_pos[i].y, 0);

}
