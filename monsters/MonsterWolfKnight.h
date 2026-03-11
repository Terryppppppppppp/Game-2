#ifndef MONSTERWOLFKNIGHT_H_INCLUDED
#define MONSTERWOLFKNIGHT_H_INCLUDED

#include "Monster.h"


class MonsterWolfKnight : public Monster
{
public:
	MonsterWolfKnight(const std::vector<Point> &path)
		: Monster{path, MonsterType::WOLFKNIGHT}
	{
		bitmap_img_ids.emplace_back(std::vector<int>({0, 1, 2, 3}));
		bitmap_img_ids.emplace_back(std::vector<int>({0, 1, 2, 3}));
		bitmap_img_ids.emplace_back(std::vector<int>({0, 1, 2, 3}));
		bitmap_img_ids.emplace_back(std::vector<int>({0, 1, 2, 3}));
		bitmap_switch_freq = 20;
	}
};

#endif
