#ifndef LEVEL_H_INCLUDED
#define LEVEL_H_INCLUDED

#include <vector>
#include "./shapes/Rectangle.h"
#include "./shapes/Point.h"


constexpr int MAX_WAVE = 2;
constexpr int MONSTER_PER_WAVE = 15;
constexpr int WAVE_REST_TIME = 300;


class Level
{
public:
    Level() {}


    enum class Mode {
        WAVE,       // 原本波次制
        ENDLESS     // 新增無盡模式
    };

    void set_mode(Mode m) { mode = m; }
    Mode get_mode() const { return mode; }


    void init();
    void load_level(int lvl);
    void update();
    void draw();


    Rectangle grid_to_region(const Point &grid) const;
    bool mouse_to_grid(int mx, int my, int &row, int &col) const;
    bool is_onroad(const Rectangle &region) const;

    int get_grid_w() const { return grid_w; }
    int get_grid_h() const { return grid_h; }

    // 取得道路路徑（供怪物使用）
    const std::vector<Point> &get_road_path() const {
        return road_path;
    }


    int remain_monsters() const {
        if (mode == Mode::ENDLESS)
            return -1;
        return monsters_left_in_wave;
    }

public:

    int wave_rest_counter = 0;

private:

    void spawn_monster_by_wave();
    void spawn_monster_endless();

private:

    Mode mode = Mode::WAVE;   // 預設波次制

    std::vector<std::vector<bool>> on_road;  // 地圖道路判定
    std::vector<Point> road_path;            // 怪物行走路徑

    int level = -1;
    int grid_w = 0;
    int grid_h = 0;


    int monster_spawn_counter = 0;


    int current_wave = 0;
    int monsters_left_in_wave = 0;
};

#endif // LEVEL_H_INCLUDED
