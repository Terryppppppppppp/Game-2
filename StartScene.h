#ifndef STARTSCENE_H_INCLUDED
#define STARTSCENE_H_INCLUDED

#include <allegro5/bitmap.h>
#include <vector>
#include <tuple>
#include "./shapes/Point.h"
using namespace std;

class STARTSCENE
{
public:
	enum class STATE {
		HALT, // -> HOVER
		HOVER, // -> HALT, SELECT
		SELECT, // -> HALT, PLACE
	};
	STARTSCENE() {}
	void init();
	void update();
	void draw();
	STATE getState(){return state;};
	void setState(STATE s) {
        state = s;
    }
private:
	STATE state;
	// tower menu bitmap, (top-left x, top-left y), price
	tuple<ALLEGRO_BITMAP*, Point, Point, Point> start_btn[2];
	int on_item;
	char rootPath[100];
};

#endif
