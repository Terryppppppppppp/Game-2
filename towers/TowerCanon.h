#ifndef TOWERCANON_H_INCLUDED
#define TOWERCANON_H_INCLUDED

#include "Tower.h"
#include "Bullet.h"
#include "../shapes/Point.h"
#include "../monsters/Monster.h"


class TowerCanon : public Tower
{
public:

	TowerCanon(const Point &p)
		: Tower(p, attack_range(), TowerType::CANON)
	{}


	Bullet *create_bullet(Object *target) override {
		Monster* m = static_cast<Monster*>(target);
		if(!m) return nullptr;

		const Point &p = Point(shape->center_x(), shape->center_y());

		return new Bullet(
			p,
			m->uid,
			TowerSetting::tower_bullet_img_path[static_cast<int>(type)],
			480,
			TowerSetting::tower_bullet_dmg[static_cast<int>(type)],
			99999,
			true
		);
	}


	const double attack_range() const override { return 200; }
};

#endif
