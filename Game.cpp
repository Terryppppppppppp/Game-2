#include "UI.h"
#include "Game.h"
#include "Utils.h"
#include "data/DataCenter.h"
#include "data/OperationCenter.h"
#include "data/SoundCenter.h"
#include "data/ImageCenter.h"
#include "data/FontCenter.h"
#include "Player.h"
#include "Level.h"
#include "Hero.h"
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_ttf.h>
#include <allegro5/allegro_image.h>
#include <allegro5/allegro_acodec.h>
#include <vector>
#include <cstring>




// fixed settings
constexpr char game_icon_img_path[]      = "./assets/image/game_icon.jpg";
constexpr char game_start_sound_path[]   = "./assets/sound/growl.wav";
constexpr char background_img_path[]     = "./assets/image/StartBackground.png";
constexpr char background_sound_path[]   = "./assets/sound/BackgroundMusic.ogg";
// startscene
constexpr char startscene_img_path[]     = "./assets/image/StartScene.png";
constexpr char startscene_sound_path[]   = "./assets/sound/StartSceneMusic.ogg";
// story
constexpr char story_img_path[]          = "./assets/image/Story.png";


 //* @brief Game entry.
 //* @details The function processes all allegro events and update the event state to a generic data storage (i.e. DataCenter).
 //* For timer event, the game_update and game_draw function will be called if and only if the current is timer.
 
void Game::execute() {
    DataCenter *DC = DataCenter::get_instance();
    // main game loop
    bool run = true;
    while(run) {
        // process all events here
        al_wait_for_event(event_queue, &event);
        switch(event.type) {
            case ALLEGRO_EVENT_TIMER: {
                run &= game_update();
                game_draw();
                break;
            }
            case ALLEGRO_EVENT_DISPLAY_CLOSE: { // stop game
                run = false;
                break;
            }
            case ALLEGRO_EVENT_KEY_DOWN: {
                DC->key_state[event.keyboard.keycode] = true;
                break;
            }
            case ALLEGRO_EVENT_KEY_UP: {
                DC->key_state[event.keyboard.keycode] = false;
                break;
            }
            case ALLEGRO_EVENT_MOUSE_AXES: {
                DC->mouse.x = event.mouse.x;
                DC->mouse.y = event.mouse.y;
                break;
            }
            case ALLEGRO_EVENT_MOUSE_BUTTON_DOWN: {
                DC->mouse_state[event.mouse.button] = true;
                break;
            }
            case ALLEGRO_EVENT_MOUSE_BUTTON_UP: {
                DC->mouse_state[event.mouse.button] = false;
                break;
            }
            default: break;
        }
    }
}

/**
 * @brief Initialize all allegro addons and the game body.
 * @details Only one timer is created since a game and all its data should be processed synchronously.
 */
Game::Game(bool testMode) {
    DataCenter *DC = DataCenter::get_instance();
    GAME_ASSERT(al_init(), "failed to initialize allegro.");

    // initialize allegro addons
    bool addon_init = true;
    addon_init &= al_init_primitives_addon();
    addon_init &= al_init_font_addon();
    addon_init &= al_init_ttf_addon();
    addon_init &= al_init_image_addon();
    addon_init &= al_init_acodec_addon();
    GAME_ASSERT(addon_init, "failed to initialize allegro addons.");

    if(testMode) {
        timer = nullptr;
        event_queue = nullptr;
        display = nullptr;
        debug_log("Game initialized in test mode.\n");
        return;
    }

    // initialize events
    bool event_init = true;
    event_init &= al_install_keyboard();
    event_init &= al_install_mouse();
    event_init &= al_install_audio();
    GAME_ASSERT(event_init, "failed to initialize allegro events.");

    // initialize game body
    GAME_ASSERT(
        timer = al_create_timer(1.0 / DC->FPS),
        "failed to create timer.");
    GAME_ASSERT(
        event_queue = al_create_event_queue(),
        "failed to create event queue.");
    GAME_ASSERT(
        display = al_create_display(DC->window_width, DC->window_height),
        "failed to create display.");

    debug_log("Game initialized.\n");
    game_init();
}

/*
 * @brief Initialize all auxiliary resources.
 */
void Game::game_init() {
    DataCenter   *DC = DataCenter::get_instance();
    SoundCenter  *SC = SoundCenter::get_instance();
    ImageCenter  *IC = ImageCenter::get_instance();
    FontCenter   *FC = FontCenter::get_instance();

    // set window icon
    game_icon = IC->get(game_icon_img_path);
    al_set_display_icon(display, game_icon);

    // register events to event_queue
    al_register_event_source(event_queue, al_get_display_event_source(display));
    al_register_event_source(event_queue, al_get_keyboard_event_source());
    al_register_event_source(event_queue, al_get_mouse_event_source());
    al_register_event_source(event_queue, al_get_timer_event_source(timer));

    // init sound setting
    SC->init();

    // init font setting
    FC->init();

    // startscene
    startscene = new STARTSCENE();
    startscene->init();

    // story
    story = new STORY();
    story->init();

    // stage select
    stage_select = new StageSelect();
    stage_select->init();
    selected_stage = 1;

    ui = new UI();
    ui->init();

    DC->level->init();
    // DC->hero->init();

    // game start
    ImageCenter *IC2 = ImageCenter::get_instance();
    startscene_img = IC2->get(startscene_img_path);
    story_img      = IC2->get(story_img_path);
    background     = IC2->get(background_img_path);

    debug_log("Game state: change to STARTSCENE\n");
    state = STATE::STARTSCENE;
    al_start_timer(timer);
}

/**
 * @brief The function processes all data update.
 * @details The behavior of the whole game body is determined by its state.
 * @return Whether the game should keep running (true) or reaches the termination criteria (false).
 * @see Game::STATE
 */
bool Game::game_update() {
    DataCenter      *DC = DataCenter::get_instance();
    OperationCenter *OC = OperationCenter::get_instance();
    SoundCenter     *SC = SoundCenter::get_instance();
    static ALLEGRO_SAMPLE_INSTANCE *bgm_instance = nullptr;

    switch(state) {
        case STATE::STARTSCENE: {
            if(startscene->getState() == STARTSCENE::STATE::SELECT) {
                startscene->setState(STARTSCENE::STATE::HALT);
                state = STATE::STORY;
            }
            break;
        }

        case STATE::STORY: {
            if(story->getState() == STORY::STATE::SELECT_NEXT) {
                story->setState(STORY::STATE::HALT);
                state = STATE::STAGE_SELECT;     // 進入選關畫面
                debug_log("<Game> state: change to STAGE_SELECT\n");
            } else if(story->getState() == STORY::STATE::SELECT_BACK) {
                story->setState(STORY::STATE::HALT);
                state = STATE::STARTSCENE;
                debug_log("<Game> state: back to STARTSCENE\n");
            }
            break;
        }

        case STATE::STAGE_SELECT: {
    stage_select->update();

    // ===== BACK =====
    if(stage_select->is_back()) {
        stage_select->init();
        state = STATE::STORY;
        debug_log("<Game> back to STORY\n");
        break;
    }

    // ===== 模式選擇 =====
    if(stage_select->is_selected()) {

        // 無盡模式
        if(stage_select->is_endless_selected()) {

            debug_log("<Game> ENDLESS MODE selected\n");

            DC->level->set_mode(Level::Mode::ENDLESS);
            DC->level->load_level(1);          // 地圖仍用第 1 關
            ui->set_available_tower_by_level(1);

        }
        // 波次制（STAGE 1~4）
        else {

            selected_stage = stage_select->get_selected_stage();
            debug_log("<Game> stage selected: %d\n", selected_stage);

            DC->level->set_mode(Level::Mode::WAVE);
            DC->level->load_level(selected_stage);
            ui->set_available_tower_by_level(selected_stage);
        }

        stage_select->init();   // 重置選關狀態
        state = STATE::START;
        debug_log("<Game> state: change to START\n");
    }

    break;
}


        case STATE::START: {
			static bool initialized = false;
			static double timer = 0;

			if(!initialized) {
				initialized = true;

				DC->countdown_number = 3;         
				DC->level->wave_rest_counter = DC->FPS * 10;

				ui->reset_start_ui();
				timer = 0;

				debug_log("<Game> START init\n");
			}

			// 邏輯倒數（每秒 -1）
			timer += 1.0 / DC->FPS;

			if(timer >= 1.0) {
				timer = 0;
				DC->countdown_number--;
				debug_log("countdown = %d\n", DC->countdown_number);
			}

			// 到 0 轉 LEVEL（不經過 -1）
			if(DC->countdown_number <= 0) {
				initialized = false;
				state = STATE::LEVEL;
				debug_log("<Game> state: change to LEVEL ✅✅✅\n");
			}

			break;
		}



		case STATE::LEVEL: {

			//  P 鍵：暫停
			if(DC->key_state[ALLEGRO_KEY_P] && !DC->prev_key_state[ALLEGRO_KEY_P]) {
				debug_log("<Game> state: change to PAUSE\n");
				state = STATE::PAUSE;
			}

			//  M 鍵：靜音
			if(DC->key_state[ALLEGRO_KEY_M] && !DC->prev_key_state[ALLEGRO_KEY_M]) {
				SoundCenter::get_instance()->toggle_mute();
			}

			//  B 鍵：遊戲中「直接返回選關」
			if(DC->key_state[ALLEGRO_KEY_B] && !DC->prev_key_state[ALLEGRO_KEY_B]) {

				debug_log("<Game> BACK TO STAGE SELECT\n");

				//  清空怪物
				for(Monster* &m : DC->monsters) delete m;
				DC->monsters.clear();

				//  清空塔
				for(Tower* &t : DC->towers) delete t;
				DC->towers.clear();

				//  清空子彈
				for(Bullet* &b : DC->towerBullets) delete b;
				DC->towerBullets.clear();

				//  重置玩家
				DC->player->reset();

				//  重置關卡
				DC->level->init();

				//  重置選關狀態
				stage_select->init();

				//  回到選關畫面
				state = STATE::STAGE_SELECT;

				break;   //  馬上跳出 LEVEL
			}

			// 所有模式都直接結束
            if(DC->player->HP <= 0) {
                debug_log("<Game> state: change to END (player dead)\n");
                state = STATE::END;
                return true;   
            }

            // 檢查怪物清空
            if(DC->level->get_mode() == Level::Mode::WAVE &&
            DC->level->remain_monsters() == 0 &&
            DC->monsters.empty()) {

                debug_log("<Game> state: change to END (wave finished)\n");
                state = STATE::END;
                return true;   // 同樣立刻停
            }


			break;
		}



        case STATE::PAUSE: {
            if(DC->key_state[ALLEGRO_KEY_P] && !DC->prev_key_state[ALLEGRO_KEY_P]) {
                // SC->toggle_playing(bgm_instance);
                debug_log("<Game> state: change to LEVEL\n");
                state = STATE::LEVEL;
            }
            break;
        }

        case STATE::END: {
             //  清空本關卡的怪物、塔、子彈
    		DataCenter *DC = DataCenter::get_instance();

    		for(Monster* &m : DC->monsters) delete m;
    		DC->monsters.clear();

    		for(Tower* &t : DC->towers) delete t;
    		DC->towers.clear();

    		for(Bullet* &b : DC->towerBullets) delete b;
    		DC->towerBullets.clear();

    		//  重置玩家（手動寫）
			DC->player->reset();

    		//  重置關卡資料
    		DC->level->init();

    		//  重置選關狀態
    		stage_select->init();

    		//  回到選關畫面
    		state = STATE::STAGE_SELECT;

    		break;   //  不再 return false
        }
    }

    // ====== 全域物件更新 ======
    if(state == STATE::STARTSCENE) {
        startscene->update();
    } else if(state == STATE::STORY) {
        story->update();
    } else if(state == STATE::STAGE_SELECT) {
        // 選關畫面目前只處理滑鼠，不需要額外全域更新
    } else if(state != STATE::PAUSE) {
        DC->player->update();
        // DC->hero->update();
        SoundCenter::get_instance()->update();
        ui->update();

        if(state == STATE::LEVEL) {
            DC->level->update();
            OperationCenter::get_instance()->update();
        }
    }

    // game_update is finished. The states of current frame will be previous states of the next frame.
    memcpy(DC->prev_key_state,  DC->key_state,  sizeof(DC->key_state));
    memcpy(DC->prev_mouse_state, DC->mouse_state, sizeof(DC->mouse_state));

    return true;
}

/**
 * @brief Draw the whole game and objects.
 */
void Game::game_draw() {
    DataCenter   *DC = DataCenter::get_instance();
    OperationCenter *OC = OperationCenter::get_instance();
    FontCenter   *FC = FontCenter::get_instance();

    // Flush the screen first.
    al_clear_to_color(al_map_rgb(100, 100, 100));

    if(state == STATE::STARTSCENE) {
        al_draw_bitmap(startscene_img, 0, 0, 0);
        startscene->draw();
    }
    else if(state == STATE::STORY) {
        al_draw_bitmap(story_img, 0, 0, 0);
        story->draw();
    }
    else if(state == STATE::STAGE_SELECT) {
        // 選關畫面：單色背景 + StageSelect UI
        al_clear_to_color(al_map_rgb(30, 30, 30));
        stage_select->draw();
    }
    else if(state != STATE::END) {
        // background
        al_draw_bitmap(background, 0, 0, 0);

        if(state == STATE::START) {
            ui->draw_start();
        }

        // user interface
        if(state != STATE::START) {
            DC->level->draw();
            // DC->hero->draw();
            ui->draw();
            OC->draw();
        }
    }

    switch(state) {
        case STATE::START: {
            // 倒數畫面已由 ui->draw_start() 處理
            break;
        }
        case STATE::LEVEL: {
            break;
        }
        case STATE::PAUSE: {
            // game layout cover
            al_draw_filled_rectangle(
                0, 0,
                DC->window_width, DC->window_height,
                al_map_rgba(50, 50, 50, 64)
            );
            al_draw_text(
                FC->caviar_dreams[FontSize::LARGE],
                al_map_rgb(255, 255, 255),
                DC->window_width / 2., DC->window_height / 2.,
                ALLEGRO_ALIGN_CENTRE,
                "GAME PAUSED"
            );
            break;
        }
        case STATE::END: {
            // 目前 END 沒特別畫面（可以之後加結算畫面）
            break;
        }
        case STATE::STARTSCENE:
        case STATE::STORY:
        case STATE::STAGE_SELECT:
            break;
    }

    al_flip_display();
}

Game::~Game() {
    if(display)     al_destroy_display(display);
    if(timer)       al_destroy_timer(timer);
    if(event_queue) al_destroy_event_queue(event_queue);
    // 這裡原本就沒有 delete ui/startscene/story 等，維持你原本架構
}
