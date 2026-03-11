#ifndef DATACENTER_H_INCLUDED
#define DATACENTER_H_INCLUDED

#include <vector>
#include <allegro5/keycodes.h>
#include <allegro5/mouse.h>
#include "../shapes/Point.h"

class Player;
class Level;
class Monster;
class Tower;
class Bullet;

/**
 * @brief Stores generic global data and relatively small data structures.
 * @details Stores FPS, window size, input states, and core game objects.
 */
class DataCenter
{
public:
	static DataCenter *get_instance() {
		static DataCenter DC;
		return &DC;
	}
	~DataCenter();

	int next_monster_uid = 1;
	Monster* find_monster_by_uid(int uid) const;

public:
	double FPS;
	int window_width, window_height;

	bool key_state[ALLEGRO_KEY_MAX];
	bool prev_key_state[ALLEGRO_KEY_MAX];

	Point mouse;
	bool mouse_state[ALLEGRO_MOUSE_MAX_EXTRA_AXES];
	bool prev_mouse_state[ALLEGRO_MOUSE_MAX_EXTRA_AXES];

	int countdown_number;   // START 倒數用（3 / 2 / 1，-1 表示不顯示）

public:
	Player *player;
	Level  *level;

	std::vector<Monster*> monsters;
	std::vector<Tower*>   towers;
	std::vector<Bullet*>  towerBullets;

private:
	DataCenter();
};

#endif
