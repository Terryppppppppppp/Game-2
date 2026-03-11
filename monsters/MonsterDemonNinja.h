#ifndef MONSTERDEMONNINJA_H_INCLUDED
#define MONSTERDEMONNINJA_H_INCLUDED

#include "Monster.h"


class MonsterDemonNinja : public Monster
{
public:
	MonsterDemonNinja(const std::vector<Point> &path)
		: Monster{path, MonsterType::DEMONNIJIA}
	{
		bitmap_img_ids.emplace_back(std::vector<int>({0, 1, 2, 3}));
		bitmap_img_ids.emplace_back(std::vector<int>({0, 1, 2, 3}));
		bitmap_img_ids.emplace_back(std::vector<int>({0, 1, 2, 3}));
		bitmap_img_ids.emplace_back(std::vector<int>({0, 1, 2, 3}));
		bitmap_switch_freq = 20;
	}
};

#endif
