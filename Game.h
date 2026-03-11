#ifndef GAME_H_INCLUDED
#define GAME_H_INCLUDED

#include <allegro5/allegro.h>

#include "UI.h"
#include "StartScene.h"
#include "Story.h"
#include "StageSelect.h"   


class Game {
public:
    /**
     * @brief 遊戲主事件迴圈
     */
	void execute();

public:
    /**
     * @brief Game 建構子
     * @param testMode 若為 true，則不建立視窗與圖形資源（用於測試）
     */
	Game(bool testMode = false);

    /**
     * @brief Game 解構子
     */
	~Game();

    /**
     * @brief 初始化遊戲資源與子系統
     */
	void game_init();

    /**
     * @brief 根據目前狀態（STATE）更新遊戲邏輯
     *
     * @return 是否繼續執行遊戲（true = 繼續）
     */
	bool game_update();

    /**
     * @brief 根據目前狀態（STATE）繪製畫面
     */
	void game_draw();

private:
    
	enum class STATE {
		STARTSCENE,    // 開始畫面
		STORY,         // 劇情畫面
		STAGE_SELECT,  // 選關畫面（含無盡模式）
		START,         // 倒數階段（Ready / Countdown）
		LEVEL,         // 正式遊戲中
		PAUSE,         // 暫停
		END            // 關卡結束（回到選關）
	};

	STATE state;   // 目前遊戲狀態

	ALLEGRO_EVENT event;
	ALLEGRO_DISPLAY *display;
	ALLEGRO_TIMER *timer;
	ALLEGRO_EVENT_QUEUE *event_queue;

	ALLEGRO_BITMAP *game_icon;
	ALLEGRO_BITMAP *background;
	ALLEGRO_BITMAP *startscene_img;
	ALLEGRO_BITMAP *story_img;

	UI *ui;
	STARTSCENE *startscene;
	STORY *story;
	StageSelect *stage_select;

	int selected_stage;   
};

#endif
