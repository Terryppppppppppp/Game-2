#ifndef TOWERPOISON_H_INCLUDED
#define TOWERPOISON_H_INCLUDED

#include "Tower.h"
#include "../shapes/Point.h"


class TowerPoison : public Tower
{
public:

    TowerPoison(const Point &p)
		: Tower(p, attack_range(), TowerType::POISON)
	{}

    Bullet *create_bullet(Object *target) override {
        return nullptr;
    }

    const double attack_range() const override { return 0; }
};

#endif
