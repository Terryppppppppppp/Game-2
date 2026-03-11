#ifndef MENU_H_INCLUDED
#define MENU_H_INCLUDED

#include <allegro5/bitmap.h>
#include <vector>
#include <tuple>
#include "./shapes/Point.h"
using namespace std;

class MENU
{
public:
	enum class STATE {
		HALT, // -> HOVER
		HOVER, // -> HALT, SELECT
		SELECT, // -> HALT, PLACE
	};
	MENU() {}
	void init();
	void update();
	void draw();
	STATE getState(){return state;};
	int &getNextStage(){return nextStage;};
	int &getSoundState(){return SoundOff;};
	void setPass(int stage){ pass[stage] = 1; }
	int getExit(){return Exit;}
	int Info = 0;
private:
	STATE state;
	// tower menu bitmap, (top-left x, top-left y), price
	tuple<ALLEGRO_BITMAP*, Point, Point, Point> stage_btn[4];
	tuple<ALLEGRO_BITMAP*, Point, Point, Point> stage_btn_on[4];
	tuple<ALLEGRO_BITMAP*, Point, Point, Point> sound_btn[2];
	tuple<ALLEGRO_BITMAP*, Point, Point, Point> exit_btn[2];
	tuple<ALLEGRO_BITMAP*, Point, Point, Point> info_btn[2];
	ALLEGRO_BITMAP* pass_btn[2];
	int on_item;
	int pass[4] = {0};
	int nextStage;
	int SoundOff;
	int OnSound;
	int OnExit;
	int OnInfo;
	int Exit = 0;
	char rootPath[100];
};

#endif
