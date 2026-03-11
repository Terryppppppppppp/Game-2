#include "../UI.h"
#include "Monster.h"
#include "MonsterWolf.h"
#include "MonsterCaveMan.h"
#include "MonsterWolfKnight.h"
#include "MonsterDemonNinja.h"
#include "../data/DataCenter.h"
#include "../data/ImageCenter.h"
#include "../Level.h"
#include "../shapes/Point.h"
#include "../shapes/Rectangle.h"
#include "../Utils.h"
#include <allegro5/allegro_primitives.h>

using namespace std;

enum class Dir {
	UP, DOWN, LEFT, RIGHT
};

namespace MonsterSetting {
	static constexpr char monster_imgs_root_path[static_cast<int>(MonsterType::MONSTERTYPE_MAX)][40] = {
		"./assets/image/monster/monster_0",
		"./assets/image/monster/monster_1",
		"./assets/image/monster/monster_2",
		"./assets/image/monster/monster_3"
	};

	static constexpr char dir_path_prefix[][10] = {
		"UP", "DOWN", "LEFT", "RIGHT"
	};

	const std::array<int, static_cast<int>(MonsterType::MONSTERTYPE_MAX)> monster_HP = {
		80, 200, 150, 120
	};

	const std::array<int, static_cast<int>(MonsterType::MONSTERTYPE_MAX)> monster_speed = {
		90, 40, 70, 110
	};

	const std::array<int, static_cast<int>(MonsterType::MONSTERTYPE_MAX)> monster_money = {
		10, 25, 20, 30
	};

	const std::array<int, static_cast<int>(MonsterType::MONSTERTYPE_MAX)> monster_ATK = {
		6, 12, 18, 25
	};

	const std::array<int, static_cast<int>(MonsterType::MONSTERTYPE_MAX)> monster_ATK_CD = {
		45, 70, 60, 40
	};

	// ✅ 無盡模式分數（新增）
	const std::array<int, static_cast<int>(MonsterType::MONSTERTYPE_MAX)> monster_score = {
		100,   // WOLF
		200,   // CAVEMAN
		300,   // WOLFKNIGHT
		500    // DEMONNIJIA
	};
}

/**
 * 怪物工廠函式。
 */
Monster *Monster::create_monster(MonsterType type, const vector<Point> &path) {
	switch(type) {
		case MonsterType::WOLF:
			return new MonsterWolf{path};
		case MonsterType::CAVEMAN:
			return new MonsterCaveMan{path};
		case MonsterType::WOLFKNIGHT:
			return new MonsterWolfKnight{path};
		case MonsterType::DEMONNIJIA:
			return new MonsterDemonNinja{path};
		case MonsterType::MONSTERTYPE_MAX:
			break;
	}
	GAME_ASSERT(false, "monster type error.");
}

/**
 * 根據移動向量決定怪物面向方向。
 */
Dir convert_dir(const Point &v) {
	if(v.y < 0 && abs(v.y) >= abs(v.x)) return Dir::UP;
	if(v.y > 0 && abs(v.y) >= abs(v.x)) return Dir::DOWN;
	if(v.x < 0 && abs(v.x) >= abs(v.y)) return Dir::LEFT;
	if(v.x > 0 && abs(v.x) >= abs(v.y)) return Dir::RIGHT;
	return Dir::RIGHT;
}

/**
 * 怪物建構子。
 */
Monster::Monster(const vector<Point> &path, MonsterType type) {
	DataCenter *DC = DataCenter::get_instance();
	uid = DC->next_monster_uid++;

	shape.reset(new Rectangle{0, 0, 0, 0});
	this->type = type;
	dir = Dir::RIGHT;
	bitmap_img_id = 0;
	bitmap_switch_counter = 0;

	for(const Point &p : path)
		this->path.push(p);

	if(!path.empty()) {
		Point first_grid = path.front();
		int spawn_row = first_grid.y;

		if(!this->path.empty() && this->path.front().x >= GRID_COLS) {
			this->path.pop();
		}

		float x = GRID_START_X + (GRID_COLS - 1) * GRID_W + GRID_W / 2.0f;
		float y = GRID_START_Y + spawn_row * GRID_H + GRID_H / 2.0f;

		shape.reset(new Rectangle{x, y, x, y});
		dir = Dir::LEFT;
	}

	HP = MonsterSetting::monster_HP[static_cast<int>(type)];
	max_HP = HP;
	v = MonsterSetting::monster_speed[static_cast<int>(type)];
	money = MonsterSetting::monster_money[static_cast<int>(type)];
	score = MonsterSetting::monster_score[static_cast<int>(type)]; // ✅ 新增
	ATK = MonsterSetting::monster_ATK[static_cast<int>(type)];
	attack_cd = MonsterSetting::monster_ATK_CD[static_cast<int>(type)];
	attack_counter = 0;
	is_attacking = false;
}

/**
 * 每一幀更新怪物行為。
 */
void Monster::update() {
	DataCenter *DC = DataCenter::get_instance();
	ImageCenter *IC = ImageCenter::get_instance();

	if(is_attacking) {
		if(attack_counter > 0)
			attack_counter--;
		return;
	}

	double speed_mul = 1.0;
	if (slow_timer > 0) {
		slow_timer--;
		speed_mul = slow_ratio;
	}

	double movement = (v * speed_mul) / DC->FPS;

	while(!path.empty() && movement > 0) {
		const Point &grid = path.front();
		float x = GRID_START_X + grid.x * GRID_W + GRID_W / 2;
		float y = GRID_START_Y + grid.y * GRID_H + GRID_H / 2;
		Point next_goal{x, y};

		double d = Point::dist(Point{shape->center_x(), shape->center_y()}, next_goal);
		if(d == 0) {
			path.pop();
			continue;
		}

		if(d < movement) {
			shape->update_center_x(next_goal.x);
			shape->update_center_y(next_goal.y);
			path.pop();
			movement -= d;
		} else {
			double dx = (next_goal.x - shape->center_x()) / d * movement;
			double dy = (next_goal.y - shape->center_y()) / d * movement;
			shape->update_center_x(shape->center_x() + dx);
			shape->update_center_y(shape->center_y() + dy);
			movement = 0;
		}
	}
}

/**
 * 繪製怪物本體與血條。
 */
void Monster::draw() {
	ImageCenter *IC = ImageCenter::get_instance();

	char buffer[50];
	sprintf(buffer, "%s/monster_%d.png",
		MonsterSetting::monster_imgs_root_path[static_cast<int>(type)],
		static_cast<int>(type)
	);

	ALLEGRO_BITMAP *bitmap = IC->get(buffer);

	double cx = shape->center_x();
	double cy = shape->center_y();

	int imgW = al_get_bitmap_width(bitmap);
	int imgH = al_get_bitmap_height(bitmap);

	al_draw_bitmap(bitmap, cx - imgW / 2, cy - imgH / 2, 0);

	float ratio = (max_HP > 0) ? (float)HP / (float)max_HP : 1.0f;
	if (ratio < 0) ratio = 0;
	if (ratio > 1) ratio = 1;

	float bar_w = imgW * 0.8f;
	float bar_h = 8;
	float bar_x = cx - bar_w / 2;
	float bar_y = cy - imgH / 2 - 12;

	al_draw_filled_rectangle(bar_x, bar_y, bar_x + bar_w, bar_y + bar_h, al_map_rgb(0, 0, 0));
	al_draw_filled_rectangle(bar_x, bar_y, bar_x + bar_w * ratio, bar_y + bar_h, al_map_rgb(255, 0, 0));
}
