#ifndef BULLET_H_INCLUDED
#define BULLET_H_INCLUDED

#include "../Object.h"
#include <allegro5/bitmap.h>
#include <string>

class Monster;


class Bullet : public Object
{
public:

    Bullet(
        const Point &p,
        int target_uid,
        const std::string &path,
        double v,
        int dmg,
        double fly_dist,
        bool is_slow_bullet
    );

    void update();
    void draw();
    const int &get_dmg() const { return dmg; }

    const double &get_fly_dist() const { return fly_dist; }

private:
    
    double vx, vy;


    double fly_dist;

    int dmg;

    bool is_slow_bullet;

    int target_uid;

    ALLEGRO_BITMAP *bitmap;
};

#endif
