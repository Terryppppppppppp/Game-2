#include "Game.h"
#include "UI.h"
#include "Utils.h"
#include "data/DataCenter.h"
#include "data/ImageCenter.h"
#include "data/FontCenter.h"
#include <algorithm>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_ttf.h>
#include "shapes/Point.h"
#include "shapes/Rectangle.h"
#include "Player.h"
#include "towers/Tower.h"
#include "Level.h"

// fixed settings
constexpr char love_img_path[] = "./assets/image/love.png";
constexpr int love_img_padding = 5;
constexpr int tower_img_left_padding = 50;
constexpr int tower_img_top_padding = 30;
constexpr int init_position = 300;

static bool   g_ui_active     = true;
static int    g_phase         = 0;
static float  g_scale         = 10.0f;
static float  g_alpha         = 1.0f;
static double g_phase_timer  = 0.0;
static double g_last_time    = 0.0;

constexpr float SHOP_SCALE = 1.4f;   
constexpr int SHOP_CENTER_Y = 35;    


void
UI::init() {
	DataCenter *DC = DataCenter::get_instance();
	ImageCenter *IC = ImageCenter::get_instance();
	love = IC->get(love_img_path);
	int tl_x = init_position + tower_img_left_padding;
	int tl_y = tower_img_top_padding;
	int max_height = 0;
	max_tower_available = 999;  // 預設全部可用

	// arrange tower shop
	max_tower_available = 999;

    // 商城數量
    int shop_count = (int)TowerType::TOWERTYPE_MAX;

    // 先抓第一個圖片算放大後的寬度
    ALLEGRO_BITMAP *sample = IC->get(TowerSetting::tower_menu_img_path[0]);
    int base_w = al_get_bitmap_width(sample);
    int base_h = al_get_bitmap_height(sample);

    int draw_w = base_w * SHOP_SCALE;
    int draw_h = base_h * SHOP_SCALE;

    // 整排總寬（5 個圖 + 間距）
    int spacing = 50;
    int total_width = shop_count * draw_w + (shop_count - 1) * spacing;

    // 螢幕正中央 X
    int start_x = (DC->window_width - total_width) / 2;

    // 固定在上方某個高度
    int y = SHOP_CENTER_Y;

    for(int i = 0; i < shop_count; ++i) {
        ALLEGRO_BITMAP *bitmap = IC->get(TowerSetting::tower_menu_img_path[i]);

        int x = start_x + i * (draw_w + spacing);

        tower_items.emplace_back(
            bitmap,
            Point{x, y},
            TowerSetting::tower_price[i]
        );
    }

	debug_log("<UI> state: change to HALT\n");
	state = STATE::HALT;
	on_item = -1;
}
void
UI::update() {
    DataCenter *DC = DataCenter::get_instance();
    const Point &mouse = DC->mouse;

    switch(state) {
        case STATE::HALT: {
            for(size_t i = 0; i < tower_items.size(); ++i) {

				//  超出可用數量 → 直接跳過（不能 hover）
        		if(i >= max_tower_available) continue;

                auto &[bitmap, p, price] = tower_items[i];
                int w = al_get_bitmap_width(bitmap);
                int h = al_get_bitmap_height(bitmap);

                if(mouse.overlap(Rectangle{p.x, p.y, p.x + w, p.y + h})) {
                    on_item = i;
                    debug_log("<UI> state: change to HOVER\n");
                    state = STATE::HOVER;
                    break;
                }
            }
            break;
        }

        case STATE::HOVER: {
            auto &[bitmap, p, price] = tower_items[on_item];
            int w = al_get_bitmap_width(bitmap);
            int h = al_get_bitmap_height(bitmap);

            if(!mouse.overlap(Rectangle{p.x, p.y, p.x + w, p.y + h})) {
                on_item = -1;
                debug_log("<UI> state: change to HALT\n");
                state = STATE::HALT;
                break;
            }

            if(DC->mouse_state[1] && !DC->prev_mouse_state[1]) {
                if(price > DC->player->coin) {
                    debug_log("<UI> Not enough money to buy tower %d.\n", on_item);
                    break;
                }
                debug_log("<UI> state: change to SELECT\n");
                state = STATE::SELECT;
            }
            break;
        }

        case STATE::SELECT: {
            if(DC->mouse_state[1] && !DC->prev_mouse_state[1]) {
                debug_log("<UI> state: change to PLACE\n");
                state = STATE::PLACE;
            }

            if(DC->mouse_state[2] && !DC->prev_mouse_state[2]) {
                on_item = -1;
                debug_log("<UI> state: change to HALT\n");
                state = STATE::HALT;
            }
            break;
        }

        case STATE::PLACE: {

            //  滑鼠轉棋盤座標
            int local_x = mouse.x - GRID_START_X;
            int local_y = mouse.y - GRID_START_Y;

            if(local_x < 0 || local_y < 0) {
                state = STATE::HALT;
                break;
            }

            int col = local_x / GRID_W;
            int row = local_y / GRID_H;

            if(col < 0 || col >= GRID_COLS || row < 0 || row >= GRID_ROWS) {
                state = STATE::HALT;
                break;
            }

            //  判斷該格是否已有塔
            bool can_place = true;

            for(Tower *tower : DC->towers) {
                int tower_col = (tower->shape->center_x() - GRID_START_X) / GRID_W;
                int tower_row = (tower->shape->center_y() - GRID_START_Y) / GRID_H;

                if(tower_col == col && tower_row == row) {
                    can_place = false;
                    break;
                }
            }

            if(!can_place) {
                debug_log("<UI> This grid already has a tower.\n");
                state = STATE::HALT;
                break;
            }

            //  格子正中心
            Point center(
                GRID_START_X + col * GRID_W + GRID_W / 2,
                GRID_START_Y + row * GRID_H + GRID_H / 2
            );

            //  建立塔（重點：馬上可攻擊）
            Tower* t = Tower::create_tower(static_cast<TowerType>(on_item), center);
            t->reset_attack_timer();

            DC->towers.emplace_back(t);

            //  扣錢
            DC->player->coin -= std::get<2>(tower_items[on_item]);

            debug_log("<UI> Tower placed at (%d, %d)\n", row, col);

            state = STATE::HALT;
            break;
        }
    }
}



void UI::draw() {

    draw_grid(); 
    DataCenter *DC = DataCenter::get_instance();
    FontCenter *FC = FontCenter::get_instance();
    const Point &mouse = DC->mouse;

    const int &player_HP = DC->player->HP;

    int love_w = al_get_bitmap_width(love);
    int love_h = al_get_bitmap_height(love);

    float scale = 1.6f;   //  放大倍率
    int draw_w = love_w * scale;
    int draw_h = love_h * scale;

    for(int i = 0; i < player_HP; ++i) {
        al_draw_scaled_bitmap(
            love,
            0, 0, love_w, love_h,
            20 + i * (draw_w + 12),   //  左上角往右排
            20,                      //  靠上
            draw_w, draw_h,
            0
        );
    }

    const int &player_coin = DC->player->coin;
    al_draw_textf(
        FC->courier_new[FontSize::MEDIUM],
        al_map_rgb(0, 0, 0),
        20,                         //  跟愛心對齊
        20 + draw_h + 10,           //  愛心正下方
        ALLEGRO_ALIGN_LEFT,
        "coin: %5d", player_coin
    );


    if (DC->level->get_mode() == Level::Mode::ENDLESS) {
        al_draw_textf(
            FC->courier_new[FontSize::MEDIUM],
            al_map_rgb(0, 0, 0),
            20,
            20 + draw_h + 40,   // 在 coin 再下面一行
            ALLEGRO_ALIGN_LEFT,
            "score: %6d", DC->player->score
        );
    }


    for(size_t i = 0; i < tower_items.size(); ++i) {
        auto &[bitmap, p, price] = tower_items[i];
        int w = al_get_bitmap_width(bitmap);
        int h = al_get_bitmap_height(bitmap);

        // 超出本關可用數量 → 灰階鎖定
        if(i >= max_tower_available) {
            al_draw_tinted_bitmap(
                bitmap,
                al_map_rgba(120, 120, 120, 255),
                p.x, p.y, 0
            );
        } else {
            al_draw_bitmap(bitmap, p.x, p.y, 0);
        }

        // 外框
        al_draw_rectangle(
            p.x - 1, p.y - 1,
            p.x + w + 1, p.y + h + 1,
            al_map_rgb(0, 0, 0), 1
        );

        // 價格
        al_draw_textf(
            FC->courier_new[FontSize::MEDIUM],
            al_map_rgb(0, 0, 0),
            p.x + w / 2, p.y + h,
            ALLEGRO_ALIGN_CENTRE, "%d", price
        );
    }

    // =========================
    // ✅ 塔選取 / 預覽顯示
    // =========================
    switch(state) {
        static Tower *selected_tower = nullptr;

        case STATE::HALT: {
            if(selected_tower != nullptr) {
                delete selected_tower;
                selected_tower = nullptr;
            }
            break;
        }

        case STATE::HOVER: {
            auto &[bitmap, p, price] = tower_items[on_item];
            int w = al_get_bitmap_width(bitmap);
            int h = al_get_bitmap_height(bitmap);

            al_draw_filled_rectangle(
                p.x, p.y, p.x + w, p.y + h,
                al_map_rgba(50, 50, 50, 64)
            );
            break;
        }

        case STATE::SELECT: {
            if(selected_tower == nullptr) {
                selected_tower = Tower::create_tower(
                    static_cast<TowerType>(on_item), mouse
                );
            } else {
                selected_tower->shape->update_center_x(mouse.x);
                selected_tower->shape->update_center_y(mouse.y);
            }
        }

        case STATE::PLACE: {
            ALLEGRO_BITMAP *bitmap = Tower::get_bitmap(
                static_cast<TowerType>(on_item)
            );
            int w = al_get_bitmap_width(bitmap);
            int h = al_get_bitmap_height(bitmap);

            al_draw_bitmap(
                bitmap,
                mouse.x - w / 2,
                mouse.y - h / 2,
                0
            );
            break;
        }
    }
}


//棋盤方格
void UI::draw_grid() {
    for(int r = 0; r < GRID_ROWS; r++) {
        for(int c = 0; c < GRID_COLS; c++) {

            float x1 = GRID_START_X + c * GRID_W;
            float y1 = GRID_START_Y + r * GRID_H;
            float x2 = x1 + GRID_W;
            float y2 = y1 + GRID_H;

            // 黑白交錯的半透明底色
            ALLEGRO_COLOR color;
            if((r + c) % 2 == 0)
                color = al_map_rgba(0, 0, 0, 150);
            else
                color = al_map_rgba(255, 255, 255, 60);

            al_draw_filled_rectangle(x1, y1, x2, y2, color);

            // 格子外框線
            al_draw_rectangle(
                x1, y1, x2, y2,
                al_map_rgba(200, 200, 200, 120),
                2
            );
        }
    }
}

// ✅ START 狀態顯示倒數 3 / 2 / 1（純文字版）

void UI::draw_start() {
    DataCenter *DC = DataCenter::get_instance();
    FontCenter *FC = FontCenter::get_instance();

    if(!g_ui_active) return;

    double now = al_get_time();
    double dt = now - g_last_time;
    g_last_time = now;
    g_phase_timer += dt;

    double shrink_time = 0.8;
    double hold_time   = 0.4;

    if(g_phase_timer < shrink_time) {
        double t = g_phase_timer / shrink_time;
        g_scale = 10.0f - 9.0f * t;
    } 
    else if(g_phase_timer < shrink_time + hold_time) {
        g_scale = 1.0f;
    } 
    else {
        g_phase_timer = 0;
        g_scale = 10.0f;
        g_alpha = 1.0f;
        g_phase++;
    }

    if(g_phase == 3) {
        g_alpha -= dt * 0.6f;
        if(g_alpha < 0) g_alpha = 0;

        if(g_phase_timer > 3.0) {
            g_ui_active = false;
            return;
        }
    }

    float cx = SCREEN_W / 2;
    float cy = SCREEN_H / 2;

    ALLEGRO_TRANSFORM old_transform;
    al_copy_transform(&old_transform, al_get_current_transform());

    ALLEGRO_TRANSFORM trans;
    al_identity_transform(&trans);
    al_translate_transform(&trans, -cx, -cy);
    al_scale_transform(&trans, g_scale, g_scale);
    al_translate_transform(&trans, cx, cy);
    al_use_transform(&trans);

    if(g_phase < 3) {
        const char* num_text[] = {"3", "2", "1"};
        const char* txt = num_text[g_phase];

        al_draw_text(
            FC->courier_new[FontSize::LARGE],
            al_map_rgba(0, 0, 0, 220),
            cx + 10, cy + 10,
            ALLEGRO_ALIGN_CENTER,
            txt
        );

        al_draw_text(
            FC->courier_new[FontSize::LARGE],
            al_map_rgba(255, 240, 80, 255),
            cx, cy,
            ALLEGRO_ALIGN_CENTER,
            txt
        );
    }
    else {
        const char* txt = "START";

        al_draw_text(
            FC->courier_new[FontSize::LARGE],
            al_map_rgba(0, 0, 0, (int)(g_alpha * 220)),
            cx + 14, cy + 14,
            ALLEGRO_ALIGN_CENTER,
            txt
        );

        al_draw_text(
            FC->courier_new[FontSize::LARGE],
            al_map_rgba(50, 255, 80, (int)(g_alpha * 255)),
            cx, cy,
            ALLEGRO_ALIGN_CENTER,
            txt
        );
    }

    al_use_transform(&old_transform);
}




void UI::reset_start_ui() {
    DataCenter *DC = DataCenter::get_instance();

    g_ui_active    = true;
    g_phase        = 0;
    g_scale        = 10.0f;
    g_alpha        = 1.0f;
    g_phase_timer = 0.0;
    g_last_time   = al_get_time();

    DC->countdown_number = 3;

    debug_log("<UI> reset start UI OK\n");
}


	
void UI::set_available_tower_by_level(int level) {

    DataCenter *DC = DataCenter::get_instance();

    // 無盡模式：全角色解鎖
    if (DC->level->get_mode() == Level::Mode::ENDLESS) {
        max_tower_available = static_cast<int>(TowerType::TOWERTYPE_MAX);
        debug_log("<UI> ENDLESS: all towers unlocked\n");
        return;
    }

    // ===== 原本波次制（完全保留）=====
    if(level == 1) max_tower_available = 2;
    else if(level == 2) max_tower_available = 3;
    else if(level == 3) max_tower_available = 4;
    else max_tower_available = 5;

    debug_log("<UI> Available towers = %d\n", max_tower_available);
}


