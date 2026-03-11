#ifndef UI_H_INCLUDED
#define UI_H_INCLUDED

#include <allegro5/bitmap.h>
#include <vector>
#include <tuple>
#include "./shapes/Point.h"

class UI
{
public:
	UI() {}
	void init();
	void update();
	void draw();
	void draw_grid();
	void draw_start();

	void reset_start_ui();
	void set_available_tower_by_level(int level);

	int max_tower_available;   

private:
	enum class STATE {
		HALT,
		HOVER,
		SELECT,
		PLACE
	};
	STATE state;

	ALLEGRO_BITMAP *love;
	std::vector<std::tuple<ALLEGRO_BITMAP*, Point, int>> tower_items;
	int on_item;

	// 倒數動畫狀態
	bool ui_active;
	int phase;
	float scale;
	float alpha;
	double phase_timer;
	double last_time;
};

// 螢幕尺寸
constexpr int SCREEN_W = 1280;
constexpr int SCREEN_H = 720;

// 棋盤設定
constexpr int GRID_ROWS = 5;
constexpr int GRID_COLS = 9;

constexpr int GRID_W = 100;
constexpr int GRID_H = 100;

constexpr int GRID_START_X = 230;
constexpr int GRID_START_Y = 190;

#endif
