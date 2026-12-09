#include "projectile.h"
#include "../game_cycle/constants.h"

Projectile::Projectile(int line, double x, double speed, int dirSign, ProjColor color)
    : line_(line), x_(x), speed_(speed), dirSign_(dirSign), color_(color), counted_(false), blocked_(false) {
    w_ = Config::PROJ_WIDTH;
    h_ = Config::PROJ_HEIGHT;

    int base = (line == 0) ? Config::LINE_BOTTOM_Y
             : (line == 2) ? Config::LINE_TOP_Y
                           : Config::LINE_MIDDLE_Y;
    y_ = base - Config::PROJ_HEIGHT;
}

void Projectile::update(double dt) {
    x_ += dirSign_ * speed_ * dt;
}

bool Projectile::offScreen() const {
    return (dirSign_ > 0 && x_ > Config::WINDOW_WIDTH + 100) ||
           (dirSign_ < 0 && x_ < -100);
}
