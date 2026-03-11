#include "../UI.h"
#include "Tower.h"
#include "TowerArcane.h"
#include "TowerArcher.h"
#include "TowerCanon.h"
#include "TowerPoison.h"
#include "TowerStorm.h"
#include "../Utils.h"
#include "../shapes/Circle.h"
#include "../monsters/Monster.h"
#include "../shapes/Rectangle.h"
#include "../data/DataCenter.h"
#include "../data/ImageCenter.h"
#include "../data/SoundCenter.h"
#include <allegro5/bitmap_draw.h>
#include <allegro5/bitmap_draw.h>
#include <allegro5/allegro_primitives.h>

namespace TowerSetting {
	const std::array<std::string, static_cast<int>(TowerType::TOWERTYPE_MAX)> tower_full_img_path = {
		"./assets/image/chara/sakiko.png",
		"./assets/image/chara/soyo.png",
		"./assets/image/chara/anon.png",
		"./assets/image/chara/taki.png",
		"./assets/image/chara/tomori.png"
	};

	const std::array<std::string, static_cast<int>(TowerType::TOWERTYPE_MAX)> tower_menu_img_path = {
		"./assets/image/chara/sakiko_Menu.png",
		"./assets/image/chara/soyo_Menu.png",
		"./assets/image/chara/anon_Menu.png",
		"./assets/image/chara/taki_Menu.png",
		"./assets/image/chara/tomori_Menu.png"
	};

	const std::array<std::string, static_cast<int>(TowerType::TOWERTYPE_MAX)> tower_bullet_img_path = {
		"./assets/image/chara/sakiko_Beam.png",
		"",
		"./assets/image/chara/soyo_Beam.png",
		"",
		""
	};

	const std::array<std::string, static_cast<int>(TowerType::TOWERTYPE_MAX)>
	tower_attack_sound = {
		"./assets/sound/tomori_attack.mp3",
		"",
		"./assets/sound/sakiko_attack.mp3",
		"",
		"./assets/sound/anon_attack.mp3"
	};

	const std::array<int, static_cast<int>(TowerType::TOWERTYPE_MAX)> tower_price = {
		50, 100, 150, 200, 250
	};

	const std::array<int, static_cast<int>(TowerType::TOWERTYPE_MAX)> tower_HP = {
		1200, 1400, 2200, 1600, 3000
	};

	const std::array<int, static_cast<int>(TowerType::TOWERTYPE_MAX)> tower_attack_freq = {
		30, 60, 120, 70, 150
	};

	const std::array<int, static_cast<int>(TowerType::TOWERTYPE_MAX)> tower_bullet_dmg = {
		4, 4, 2, 6, 12
	};

	const std::array<int, static_cast<int>(TowerType::TOWERTYPE_MAX)> tower_melee_dmg = {
		0, 0, 0, 18, 45
	};
}

ALLEGRO_BITMAP*
Tower::get_bitmap(TowerType type) {
	ImageCenter *IC = ImageCenter::get_instance();
	return IC->get(TowerSetting::tower_full_img_path[static_cast<int>(type)]);
}

Tower*
Tower::create_tower(TowerType type, const Point &p) {
	switch(type) {
		case TowerType::ARCANE: return new TowerArcane(p);
		case TowerType::ARCHER: return new TowerArcher(p);
		case TowerType::CANON:  return new TowerCanon(p);
		case TowerType::POISON: return new TowerPoison(p);
		case TowerType::STORM:  return new TowerStorm(p);
		case TowerType::TOWERTYPE_MAX: break;
	}
	GAME_ASSERT(false, "tower type error.");
}

void Tower::take_damage(int dmg) {
	HP -= dmg;
	if(HP < 0) HP = 0;
}

Tower::Tower(const Point &p, double attack_range, TowerType type) {
	ImageCenter *IC = ImageCenter::get_instance();

	HP = TowerSetting::tower_HP[static_cast<int>(type)];
	max_HP = HP;

	int col = (p.x - GRID_START_X) / GRID_W;
	int row = (p.y - GRID_START_Y) / GRID_H;

	float x1 = GRID_START_X + col * GRID_W;
	float y1 = GRID_START_Y + row * GRID_H;
	float x2 = x1 + GRID_W;
	float y2 = y1 + GRID_H;

	shape.reset(new Rectangle{x1, y1, x2, y2});

	counter = 0;
	this->attack_freq = TowerSetting::tower_attack_freq[static_cast<int>(type)];
	this->type = type;
	bitmap = IC->get(TowerSetting::tower_full_img_path[static_cast<int>(type)]);
}

void Tower::update() {
    if(counter) {
        counter--;
        return;
    }

    DataCenter *DC = DataCenter::get_instance();

    Monster* best = nullptr;
    double best_dx = 1e18;

    int my_row = (shape->center_y() - GRID_START_Y) / GRID_H;

    for(Monster* m : DC->monsters) {
        if(!m || m->HP <= 0) continue;

        int target_row = (m->shape->center_y() - GRID_START_Y) / GRID_H;
        if(target_row != my_row) continue;

        double dx = m->shape->center_x() - shape->center_x();
        if(dx < 0) continue;   // 只挑右邊

        if(dx < best_dx) {
            best_dx = dx;
            best = m;
        }
    }

    if(best) {
        attack(best); 
    }
}


bool Tower::attack(Object *target) {
	if(counter) return false;

	Monster *monster = dynamic_cast<Monster*>(target);
	if(!monster) return false;

	int my_row = (shape->center_y() - GRID_START_Y) / GRID_H;
	int target_row = (monster->shape->center_y() - GRID_START_Y) / GRID_H;
	if(my_row != target_row) return false;

	if(monster->shape->center_x() < shape->center_x()) return false;

	if(type == TowerType::POISON) {
		return false;
	}

	if(type == TowerType::ARCHER || type == TowerType::STORM) {
		double dx = monster->shape->center_x() - shape->center_x();
		if(dx < 0 || dx > attack_range()) return false;

		monster->HP -= TowerSetting::tower_melee_dmg[static_cast<int>(type)];

		const std::string &sound = TowerSetting::tower_attack_sound[static_cast<int>(type)];
		if(!sound.empty())
			SoundCenter::get_instance()->play(sound, ALLEGRO_PLAYMODE_ONCE);

		counter = attack_freq;
		return true;
	}

	if(type == TowerType::CANON) {
		DataCenter *DC = DataCenter::get_instance();
		DC->towerBullets.emplace_back(create_bullet(monster));

		const std::string &sound = TowerSetting::tower_attack_sound[static_cast<int>(type)];
		if(!sound.empty())
			SoundCenter::get_instance()->play(sound, ALLEGRO_PLAYMODE_ONCE);

		counter = attack_freq;
		return true;
	}

	DataCenter *DC = DataCenter::get_instance();
	Bullet* b = create_bullet(monster);
	if(b) DC->towerBullets.emplace_back(b);

	const std::string &sound = TowerSetting::tower_attack_sound[static_cast<int>(type)];
	if(!sound.empty())
		SoundCenter::get_instance()->play(sound, ALLEGRO_PLAYMODE_ONCE);

	counter = attack_freq;
	return true;
}

void Tower::draw() {
	double cx = shape->center_x();
	double cy = shape->center_y();

	int w = al_get_bitmap_width(bitmap);
	int h = al_get_bitmap_height(bitmap);

	al_draw_bitmap(bitmap, cx - w / 2, cy - h / 2, 0);

	double ratio = (double)HP / (double)max_HP;
	if(ratio < 0) ratio = 0;
	if(ratio > 1) ratio = 1;

	float bar_w = w * 0.8f;
	float bar_h = 6;
	float bar_x = cx - bar_w / 2;
	float bar_y = cy - h / 2 - 10;

	al_draw_filled_rectangle(bar_x, bar_y, bar_x + bar_w, bar_y + bar_h, al_map_rgb(0, 0, 0));
	al_draw_filled_rectangle(bar_x, bar_y, bar_x + bar_w * ratio, bar_y + bar_h, al_map_rgb(0, 0, 255));
}

Rectangle Tower::get_region() const {
	int col = (shape->center_x() - GRID_START_X) / GRID_W;
	int row = (shape->center_y() - GRID_START_Y) / GRID_H;

	float x1 = GRID_START_X + col * GRID_W;
	float y1 = GRID_START_Y + row * GRID_H;
	float x2 = x1 + GRID_W;
	float y2 = y1 + GRID_H;

	return Rectangle{x1, y1, x2, y2};
}
