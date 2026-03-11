#ifndef OPERATIONCENTER_H_INCLUDED
#define OPERATIONCENTER_H_INCLUDED

class OperationCenter
{
public:
	static OperationCenter *get_instance() {
		static OperationCenter OC;
		return &OC;
	}

	void update();
	void draw();

private:
	OperationCenter() {}

	void _update_monster();
	void _update_tower();
	void _update_towerBullet();
	void _update_monster_towerBullet();
	void _update_monster_player();
	void _update_monster_tower();
	void _update_remove_tower();

	void _draw_monster();
	void _draw_tower();
	void _draw_towerBullet();
};

#endif
