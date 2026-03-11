#ifndef TOWERARCANE_H_INCLUDED
#define TOWERARCANE_H_INCLUDED

#include "Tower.h"
#include "Bullet.h"
#include "../shapes/Point.h"
#include "../monsters/Monster.h"


class TowerArcane : public Tower
{
public:
	
	TowerArcane(const Point &p)
		: Tower(p, attack_range(), TowerType::ARCANE)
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
			false
		);
	}


	const double attack_range() const override { return 160; }
};

#endif
