#ifndef STORY_H_INCLUDED
#define STORY_H_INCLUDED

#include <allegro5/bitmap.h>
#include <vector>
#include <tuple>
#include "./shapes/Point.h"
using namespace std;

class STORY
{
public:
	enum class STATE {
		HALT, // -> HOVER
		HOVER, // -> HALT, SELECT
		SELECT_NEXT, // -> HALT, PLACE
        SELECT_BACK
	};
	STORY() {}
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
	tuple<ALLEGRO_BITMAP*, Point, Point, Point> next_btn[2];
    tuple<ALLEGRO_BITMAP*, Point, Point, Point> back_btn[2];
	int on_next;
    int on_back;
	char rootPath[100];
};

#endif
