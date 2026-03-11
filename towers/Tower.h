#ifndef TOWER_H_INCLUDED
#define TOWER_H_INCLUDED

#include "../Object.h"
#include "../shapes/Rectangle.h"
#include <allegro5/bitmap.h>
#include <string>
#include <array>
#include "../monsters/Monster.h"

class Bullet;


enum class TowerType {
	ARCANE,   // 穩定遠程輸出
	ARCHER,  // 近距離高速攻擊
	CANON,   // 冰凍控制型遠程
	POISON,  // 地雷型，怪物接觸後爆炸
	STORM,   // 高傷害近戰
	TOWERTYPE_MAX
};


namespace TowerSetting {

    extern const std::array<std::string, static_cast<int>(TowerType::TOWERTYPE_MAX)>
        tower_full_img_path;

    extern const std::array<std::string, static_cast<int>(TowerType::TOWERTYPE_MAX)>
        tower_menu_img_path;

    extern const std::array<std::string, static_cast<int>(TowerType::TOWERTYPE_MAX)>
        tower_bullet_img_path;

    extern const std::array<int, static_cast<int>(TowerType::TOWERTYPE_MAX)>
        tower_price;

    extern const std::array<int, static_cast<int>(TowerType::TOWERTYPE_MAX)>
        tower_HP;

    extern const std::array<int, static_cast<int>(TowerType::TOWERTYPE_MAX)>
        tower_attack_freq;

    extern const std::array<int, static_cast<int>(TowerType::TOWERTYPE_MAX)>
        tower_melee_dmg;

	extern const std::array<int, static_cast<int>(TowerType::TOWERTYPE_MAX)>
    	tower_bullet_dmg;
}


class Tower : public Object
{
public:
	
	static ALLEGRO_BITMAP *get_bitmap(TowerType type);

	
	static Tower *create_tower(TowerType type, const Point &p);

	
	void reset_attack_timer() { counter = 0; }

public:
	
	Tower(const Point &p, double attack_range, TowerType type);

	virtual ~Tower() {}

	
	void update();

	
	virtual bool attack(Object *target);

	
	void draw();

	
	Rectangle get_region() const;

	
	virtual Bullet *create_bullet(Object *target) = 0;

	
	virtual const double attack_range() const = 0;

	
	TowerType type;

public:

	int HP;
    int max_HP;


	bool is_dead() const { return HP <= 0; }

	void take_damage(int dmg);

private:
	
	int attack_freq;
	int counter;

	ALLEGRO_BITMAP *bitmap;
};

#endif
