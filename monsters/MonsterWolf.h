#ifndef MONSTERWOLF_H_INCLUDED
#define MONSTERWOLF_H_INCLUDED

#include "Monster.h"


class MonsterWolf : public Monster
{
public:
	MonsterWolf(const std::vector<Point> &path)
		: Monster{path, MonsterType::WOLF}
	{
		bitmap_img_ids.emplace_back(std::vector<int>({0, 1, 2, 3}));
		bitmap_img_ids.emplace_back(std::vector<int>({0, 1, 2, 3}));
		bitmap_img_ids.emplace_back(std::vector<int>({0, 1, 2, 3, 4}));
		bitmap_img_ids.emplace_back(std::vector<int>({0, 1, 2, 3, 4}));
		bitmap_switch_freq = 20;
	}
};

#endif
