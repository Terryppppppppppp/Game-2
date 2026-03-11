#include "Bullet.h"
#include "../data/DataCenter.h"
#include "../data/ImageCenter.h"
#include "../shapes/Circle.h"
#include "../shapes/Point.h"
#include "../monsters/Monster.h"
#include <algorithm>
#include <allegro5/bitmap_draw.h>
#include <allegro5/allegro_primitives.h>


Bullet::Bullet(
    const Point &p,
    int target_uid,
    const std::string &path,
    double v,
    int dmg,
    double fly_dist,
    bool is_slow_bullet
) {
    ImageCenter *IC = ImageCenter::get_instance();
    DataCenter *DC = DataCenter::get_instance();

    this->target_uid = target_uid;
    this->fly_dist = fly_dist;
    this->dmg = dmg;
    this->is_slow_bullet = is_slow_bullet;

    if (path.empty()) {
        bitmap = nullptr;
    } else {
        bitmap = IC->get(path);
    }

    double r = 10;
    if (bitmap) {
        r = std::min(
            al_get_bitmap_width(bitmap),
            al_get_bitmap_height(bitmap)
        ) * 0.4;
    }

    shape.reset(new Circle{p.x, p.y, r});

    Monster* target = DC->find_monster_by_uid(target_uid);

    if (!target) {
        vx = vy = 0;
        return;
    }

    double d = Point::dist(
        p,
        Point{
            target->shape->center_x(),
            target->shape->center_y()
        }
    );

    if (d == 0) {
        vx = vy = 0;
    } else {
        vx = (target->shape->center_x() - p.x) * v / d;
        vy = (target->shape->center_y() - p.y) * v / d;
    }
}


void Bullet::update() {
    DataCenter *DC = DataCenter::get_instance();
    Monster* target = DC->find_monster_by_uid(target_uid);

    if (fly_dist <= 0 || target == nullptr || target->HP <= 0) {
        fly_dist = 0;
        return;
    }

    double dx = vx / DC->FPS;
    double dy = vy / DC->FPS;

    double movement = Point::dist(Point{dx, dy}, Point{0, 0});

    shape->update_center_x(shape->center_x() + dx);
    shape->update_center_y(shape->center_y() + dy);
    fly_dist -= movement;

    double dist = Point::dist(
        Point{shape->center_x(), shape->center_y()},
        Point{
            target->shape->center_x(),
            target->shape->center_y()
        }
    );

    if (dist < 20) {
        target->HP -= dmg;
        if (target->HP < 0)
            target->HP = 0;

        if (is_slow_bullet) {
            target->slow_timer = 60;
            target->slow_ratio = 0.3;
        }

        fly_dist = 0;
    }
}


void Bullet::draw() {
    if (!bitmap) return;

    al_draw_bitmap(
        bitmap,
        shape->center_x() - al_get_bitmap_width(bitmap) / 2,
        shape->center_y() - al_get_bitmap_height(bitmap) / 2,
        0
    );
}
