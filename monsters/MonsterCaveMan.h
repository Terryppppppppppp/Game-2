#ifndef MONSTERCAVEMAN_H_INCLUDED
#define MONSTERCAVEMAN_H_INCLUDED

#include "Monster.h"


class MonsterCaveMan : public Monster
{
public:
	MonsterCaveMan(const std::vector<Point> &path)
		: Monster{path, MonsterType::CAVEMAN}
	{
		bitmap_img_ids.emplace_back(std::vector<int>({0, 1, 2, 3}));
		bitmap_img_ids.emplace_back(std::vector<int>({0, 1, 2, 3}));
		bitmap_img_ids.emplace_back(std::vector<int>({0, 1, 2, 3}));
		bitmap_img_ids.emplace_back(std::vector<int>({0, 1, 2, 3}));
		bitmap_switch_freq = 20;
	}
};

#endif
