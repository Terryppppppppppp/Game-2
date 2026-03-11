#include "DataCenter.h"
#include <cstring>
#include "../Level.h"
#include "../Player.h"
#include "../monsters/Monster.h"
#include "../towers/Tower.h"
#include "../towers/Bullet.h"

namespace DataSetting {
	constexpr double FPS = 60;
	constexpr int window_width = 1280;
	constexpr int window_height = 720;
}

DataCenter::DataCenter() {
	FPS = DataSetting::FPS;
	window_width = DataSetting::window_width;
	window_height = DataSetting::window_height;

	memset(key_state, false, sizeof(key_state));
	memset(prev_key_state, false, sizeof(prev_key_state));

	mouse = Point(0, 0);
	memset(mouse_state, false, sizeof(mouse_state));
	memset(prev_mouse_state, false, sizeof(prev_mouse_state));

	player = new Player();
	level  = new Level();

	countdown_number = -1;
}

Monster* DataCenter::find_monster_by_uid(int uid) const {
	for (Monster* m : monsters) {
		if (m && m->uid == uid)
			return m;
	}
	return nullptr;
}

DataCenter::~DataCenter() {
	delete player;
	delete level;

	for (Monster* m : monsters)
		delete m;

	for (Tower* t : towers)
		delete t;

	for (Bullet* b : towerBullets)
		delete b;
}
