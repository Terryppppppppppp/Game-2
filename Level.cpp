#include "UI.h"
#include "Level.h"
#include "Utils.h"
#include "monsters/Monster.h"
#include "data/DataCenter.h"
#include <cstdlib>
#include <ctime>

using namespace std;


namespace LevelSetting {
    constexpr int monster_spawn_rate = 180;
    constexpr int MAX_MONSTERS_ON_FIELD = 40; // 無盡模式防爆
}

void Level::init() {
    srand(time(nullptr));

    level = -1;
    grid_w = -1;
    grid_h = -1;

    monster_spawn_counter = LevelSetting::monster_spawn_rate;

    current_wave = 0;
    monsters_left_in_wave = MONSTER_PER_WAVE;
    wave_rest_counter = 0;

    mode = Mode::WAVE;   // 預設仍是原本波次制
}


void Level::load_level(int lvl) {
    level = lvl;

    grid_w = GRID_COLS;
    grid_h = GRID_ROWS;

    on_road.assign(grid_h, vector<bool>(grid_w, false));
    road_path.clear();

    current_wave = 0;
    monsters_left_in_wave = MONSTER_PER_WAVE;
    monster_spawn_counter = LevelSetting::monster_spawn_rate;
    wave_rest_counter = 0;

    debug_log("<Level> Stage %d loaded\n", lvl);
}

void Level::spawn_monster_by_wave() {
    DataCenter *DC = DataCenter::get_instance();

    if (monsters_left_in_wave <= 0)
        return;

    int row = rand() % GRID_ROWS;

    vector<Point> path;
    path.emplace_back(GRID_COLS - 1, row);
    for (int col = GRID_COLS - 2; col >= 0; --col) {
        path.emplace_back(col, row);
    }

    int type_range = 1;
    if (level == 2) type_range = 2;
    else if (level == 3) type_range = 3;
    else if (level >= 4) type_range = 4;

    MonsterType type = static_cast<MonsterType>(rand() % type_range);
    DC->monsters.emplace_back(Monster::create_monster(type, path));

    monsters_left_in_wave--;
}


void Level::spawn_monster_endless() {
    DataCenter *DC = DataCenter::get_instance();

    // 場上最多 40 隻，防止無盡模式失控
    if ((int)DC->monsters.size() >= LevelSetting::MAX_MONSTERS_ON_FIELD)
        return;

    int row = rand() % GRID_ROWS;

    vector<Point> path;
    path.emplace_back(GRID_COLS - 1, row);
    for (int col = GRID_COLS - 2; col >= 0; --col) {
        path.emplace_back(col, row);
    }

    int type_range = static_cast<int>(MonsterType::MONSTERTYPE_MAX);
    MonsterType type = static_cast<MonsterType>(rand() % type_range);

    DC->monsters.emplace_back(
        Monster::create_monster(type, path)
    );
}


void Level::update() {

    // 波次休息時間（只在波次制使用）
    if (wave_rest_counter > 0) {
        wave_rest_counter--;
        return;
    }

    // 生怪冷卻
    if (monster_spawn_counter > 0) {
        monster_spawn_counter--;
        return;
    }

    // 依模式選擇生怪方式
    if (mode == Mode::WAVE) {
        spawn_monster_by_wave();
    } else {
        spawn_monster_endless();
    }

    monster_spawn_counter = LevelSetting::monster_spawn_rate;
}


void Level::draw() {
    if (level == -1) return;
}


Rectangle Level::grid_to_region(const Point &grid) const {
    int cell = GRID_W;
    int x1 = grid.x * cell;
    int y1 = grid.y * cell;
    return Rectangle{x1, y1, x1 + cell, y1 + cell};
}


bool Level::mouse_to_grid(int mx, int my, int &row, int &col) const {
    int cell = GRID_W;
    col = mx / cell;
    row = my / cell;
    if (row < 0 || row >= grid_h) return false;
    if (col < 0 || col >= grid_w) return false;
    return true;
}

bool Level::is_onroad(const Rectangle &region) const {
    int row, col;
    if (!mouse_to_grid(region.center_x(), region.center_y(), row, col))
        return false;
    return on_road[row][col];
}
