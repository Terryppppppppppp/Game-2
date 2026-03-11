#ifndef MONSTER_H_INCLUDED
#define MONSTER_H_INCLUDED

#include "../Object.h"
#include "../shapes/Rectangle.h"
#include "../shapes/Point.h"
#include <vector>
#include <queue>
#include <array>

enum class Dir;


enum class MonsterType {
	WOLF,          // 小怪：速度快、血量低
	CAVEMAN,       // 坦型怪：血量高、速度慢
	WOLFKNIGHT,    // 中型怪：整體平均
	DEMONNIJIA,    // 快速怪：速度極快、壓力型
	MONSTERTYPE_MAX
};

namespace MonsterSetting {
    extern const std::array<int, static_cast<int>(MonsterType::MONSTERTYPE_MAX)> monster_HP;
    extern const std::array<int, static_cast<int>(MonsterType::MONSTERTYPE_MAX)> monster_speed;
    extern const std::array<int, static_cast<int>(MonsterType::MONSTERTYPE_MAX)> monster_money;
    extern const std::array<int, static_cast<int>(MonsterType::MONSTERTYPE_MAX)> monster_ATK;
    extern const std::array<int, static_cast<int>(MonsterType::MONSTERTYPE_MAX)> monster_ATK_CD;

    // 無盡模式分數
    extern const std::array<int, static_cast<int>(MonsterType::MONSTERTYPE_MAX)> monster_score;
}


class Monster : public Object
{
public:
	static Monster *create_monster(MonsterType type, const std::vector<Point> &path);

public:
    int uid = -1;

public:
	Monster(const std::vector<Point> &path, MonsterType type);
	void update();
	void draw();

	const int &get_money() const { return money; }
	const int &get_score() const { return score; }   // ✅ 新增

public:
	int HP;
	int max_HP;

	const std::queue<Point> &get_path() const { return path; }

public:
    int slow_timer = 0;
    double slow_ratio = 1;

public:
    int ATK;
    int attack_cd;
    int attack_counter;
    bool is_attacking;

protected:
	int v;
	int money;
	int score;   // 無盡模式分數

	std::vector<std::vector<int>> bitmap_img_ids;
	int bitmap_switch_counter;
	int bitmap_switch_freq;
	int bitmap_img_id;

private:
	MonsterType type;
	Dir dir;
	std::queue<Point> path;
};

#endif
