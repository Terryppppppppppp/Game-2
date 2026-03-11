#include "../UI.h"
#include "OperationCenter.h"
#include "DataCenter.h"
#include "../Level.h"
#include "../monsters/Monster.h"
#include "../towers/Tower.h"
#include "../towers/Bullet.h"
#include "../Player.h"
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro.h>
#include "SoundCenter.h"

void OperationCenter::update() {
	_update_monster_tower();
	_update_monster();
	_update_tower();
	_update_towerBullet();
	_update_monster_towerBullet();
	_update_monster_player();
	_update_remove_tower();
}

void OperationCenter::_update_monster() {
	auto &monsters = DataCenter::get_instance()->monsters;
	for (Monster *monster : monsters)
		monster->update();
}

void OperationCenter::_update_tower() {
	auto &towers = DataCenter::get_instance()->towers;
	for (Tower *tower : towers)
		tower->update();
}

void OperationCenter::_update_towerBullet() {
	auto &towerBullets = DataCenter::get_instance()->towerBullets;
	for (Bullet *bullet : towerBullets)
		bullet->update();
}

void OperationCenter::_update_monster_towerBullet() {
	auto &towerBullets = DataCenter::get_instance()->towerBullets;

	for (size_t j = 0; j < towerBullets.size(); ++j) {
		if (towerBullets[j]->get_fly_dist() <= 0) {
			delete towerBullets[j];
			towerBullets.erase(towerBullets.begin() + j);
			--j;
		}
	}
}

void OperationCenter::_update_monster_player() {
	DataCenter *DC = DataCenter::get_instance();
	auto &monsters = DC->monsters;
	Player *player = DC->player;

	for (size_t i = 0; i < monsters.size(); ++i) {

		// ===== 怪物被擊殺 =====
		if (monsters[i]->HP <= 0) {

			// 金錢獎勵
			player->coin += monsters[i]->get_money();

			// 無盡模式加分（正確做法）
			if (DC->level->get_mode() == Level::Mode::ENDLESS) {
				player->score += monsters[i]->get_score();
			}

			delete monsters[i];
			monsters.erase(monsters.begin() + i);
			break;
		}

		// ===== 怪物走到終點（扣血）=====
		if (monsters[i]->get_path().empty()) {
			delete monsters[i];
			monsters.erase(monsters.begin() + i);
			player->HP--;
			--i;
		}
	}
}

void OperationCenter::draw() {
	_draw_monster();
	_draw_tower();
	_draw_towerBullet();
}

void OperationCenter::_draw_monster() {
	auto &monsters = DataCenter::get_instance()->monsters;
	for (Monster *monster : monsters)
		monster->draw();
}

void OperationCenter::_draw_tower() {
	auto &towers = DataCenter::get_instance()->towers;
	for (Tower *tower : towers)
		tower->draw();
}

void OperationCenter::_draw_towerBullet() {
	auto &towerBullets = DataCenter::get_instance()->towerBullets;
	for (Bullet *bullet : towerBullets)
		bullet->draw();
}

void OperationCenter::_update_monster_tower() {
	DataCenter *DC = DataCenter::get_instance();
	auto &monsters = DC->monsters;
	auto &towers   = DC->towers;

	for (size_t m = 0; m < monsters.size(); ++m) {

		bool touching_tower = false;

		for (size_t t = 0; t < towers.size(); ++t) {

			if (!monsters[m]->shape->overlap(*(towers[t]->shape)))
				continue;

			touching_tower = true;

			// ===== 地雷塔（POISON）=====
			if (towers[t]->type == TowerType::POISON) {

				double x = towers[t]->shape->center_x();
				double y = towers[t]->shape->center_y();

				SoundCenter::get_instance()->play(
					"./assets/sound/taki_attack.mp3",
					ALLEGRO_PLAYMODE_ONCE
				);

				for (Monster *other : monsters) {
					double dx = abs(other->shape->center_x() - x);
					double dy = abs(other->shape->center_y() - y);

					if (dx <= GRID_W * 1.5 && dy <= GRID_H * 1.5) {
						other->HP -= 30;
						if (other->HP < 0) other->HP = 0;
						other->slow_timer = 60;
						other->slow_ratio = 0.4;
					}
				}

				Tower *mine = towers[t];
				towers.erase(towers.begin() + t);
				delete mine;

				monsters[m]->is_attacking = false;
				monsters[m]->attack_counter = 0;
				break;
			}

			// ===== 一般怪物攻擊塔 =====
			monsters[m]->is_attacking = true;

			if (monsters[m]->attack_counter == 0) {
				towers[t]->HP -= monsters[m]->ATK;
				monsters[m]->attack_counter = monsters[m]->attack_cd;

				if (towers[t]->HP <= 0) {
					delete towers[t];
					towers.erase(towers.begin() + t);
				}
			}
			break;
		}

		if (!touching_tower)
			monsters[m]->is_attacking = false;
	}
}

void OperationCenter::_update_remove_tower() {
	DataCenter *DC = DataCenter::get_instance();

	if (!(DC->mouse_state[2] && !DC->prev_mouse_state[2]))
		return;

	Point mouse_p{ (double)DC->mouse.x, (double)DC->mouse.y };

	for (size_t i = 0; i < DC->towers.size(); ++i) {
		if (!DC->towers[i]->shape->overlap(mouse_p))
			continue;

		DC->player->coin +=
			TowerSetting::tower_price[
				static_cast<int>(DC->towers[i]->type)
			] / 2;

		delete DC->towers[i];
		DC->towers.erase(DC->towers.begin() + i);
		break;
	}
}
