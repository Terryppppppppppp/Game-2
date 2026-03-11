#ifndef STAGESELECT_H_INCLUDED
#define STAGESELECT_H_INCLUDED

#include <allegro5/allegro.h>

class StageSelect {
public:
    StageSelect() {}

    void init();
    void update();
    void draw();

    // 原本功能
    bool is_selected() const { return selected; }
    int  get_selected_stage() const { return selected_stage; }
    bool is_back() const { return back; }

    //  新增：無盡模式
    bool is_endless_selected() const { return endless; }

private:
    bool selected = false;
    bool back = false;
    bool endless = false;     // 無盡

    int selected_stage = -1;

    ALLEGRO_BITMAP* bg_img = nullptr;
};

#endif
