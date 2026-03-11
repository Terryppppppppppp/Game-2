#include "StageSelect.h"
#include "data/DataCenter.h"
#include "data/ImageCenter.h"
#include "data/FontCenter.h"
#include "Utils.h"
#include <allegro5/allegro_primitives.h>

/// ================= 按鈕設定 =================

// STAGE 1~4
static const int BTN_X   = 540;
static const int BTN_Y   = 220;
static const int BTN_W   = 200;
static const int BTN_H   = 70;
static const int BTN_GAP = 90;

// BACK
static const int BACK_X = 40;
static const int BACK_Y = 40;
static const int BACK_W = 120;
static const int BACK_H = 50;

// ✅ ENDLESS（新）
static const int ENDLESS_X = 540;
static const int ENDLESS_Y = 220 + 4 * BTN_GAP;
static const int ENDLESS_W = 200;
static const int ENDLESS_H = 70;

void StageSelect::init() {
    selected_stage = -1;
    selected = false;
    back = false;
    endless = false;

    ImageCenter* IC = ImageCenter::get_instance();

    bg_img = IC->get("./assets/image/Menu.png");
    GAME_ASSERT(bg_img != nullptr, "StageSelect BG load failed");
}

void StageSelect::update() {
    DataCenter *DC = DataCenter::get_instance();

    if (DC->mouse_state[1] && !DC->prev_mouse_state[1]) {
        int x = DC->mouse.x;
        int y = DC->mouse.y;

        // ===== STAGE 1~4 =====
        for (int i = 0; i < 4; i++) {
            int bx = BTN_X;
            int by = BTN_Y + i * BTN_GAP;

            if (x >= bx && x <= bx + BTN_W &&
                y >= by && y <= by + BTN_H) {

                selected_stage = i + 1;
                selected = true;
                return;
            }
        }

        // ===== ENDLESS =====
        if (x >= ENDLESS_X && x <= ENDLESS_X + ENDLESS_W &&
            y >= ENDLESS_Y && y <= ENDLESS_Y + ENDLESS_H) {

            endless = true;
            selected_stage = -1;   // 用 -1 代表無盡
            selected = true;
            return;
        }

        // ===== BACK =====
        if (x >= BACK_X && x <= BACK_X + BACK_W &&
            y >= BACK_Y && y <= BACK_Y + BACK_H) {

            back = true;
        }
    }
}

void StageSelect::draw() {
    DataCenter *DC = DataCenter::get_instance();
    FontCenter *FC = FontCenter::get_instance();

    // 背景
    al_draw_scaled_bitmap(
        bg_img,
        0, 0,
        al_get_bitmap_width(bg_img),
        al_get_bitmap_height(bg_img),
        0, 0,
        DC->window_width,
        DC->window_height,
        0
    );

    // ===== STAGE 1~4 =====
    for (int i = 0; i < 4; i++) {
        int bx = BTN_X;
        int by = BTN_Y + i * BTN_GAP;

        al_draw_filled_rectangle(
            bx, by, bx + BTN_W, by + BTN_H,
            al_map_rgba(0, 0, 0, 160)
        );

        al_draw_rectangle(
            bx, by, bx + BTN_W, by + BTN_H,
            al_map_rgb(255, 255, 255), 2
        );

        char text[20];
        sprintf(text, "STAGE %d", i + 1);

        al_draw_text(
            FC->caviar_dreams[FontSize::MEDIUM],
            al_map_rgb(255, 255, 255),
            bx + BTN_W / 2,
            by + BTN_H / 2 - 10,
            ALLEGRO_ALIGN_CENTER,
            text
        );
    }

    // ===== ENDLESS =====
    al_draw_filled_rectangle(
        ENDLESS_X, ENDLESS_Y,
        ENDLESS_X + ENDLESS_W, ENDLESS_Y + ENDLESS_H,
        al_map_rgba(120, 0, 0, 180)
    );

    al_draw_rectangle(
        ENDLESS_X, ENDLESS_Y,
        ENDLESS_X + ENDLESS_W, ENDLESS_Y + ENDLESS_H,
        al_map_rgb(255, 255, 255), 2
    );

    al_draw_text(
        FC->caviar_dreams[FontSize::MEDIUM],
        al_map_rgb(255, 220, 220),
        ENDLESS_X + ENDLESS_W / 2,
        ENDLESS_Y + ENDLESS_H / 2 - 10,
        ALLEGRO_ALIGN_CENTER,
        "ENDLESS"
    );

    // ===== BACK =====
    al_draw_filled_rectangle(
        BACK_X, BACK_Y,
        BACK_X + BACK_W, BACK_Y + BACK_H,
        al_map_rgba(0, 0, 0, 160)
    );

    al_draw_rectangle(
        BACK_X, BACK_Y,
        BACK_X + BACK_W, BACK_Y + BACK_H,
        al_map_rgb(255, 255, 255), 2
    );

    al_draw_text(
        FC->caviar_dreams[FontSize::MEDIUM],
        al_map_rgb(255, 255, 255),
        BACK_X + BACK_W / 2,
        BACK_Y + BACK_H / 2 - 10,
        ALLEGRO_ALIGN_CENTER,
        "BACK"
    );
}
