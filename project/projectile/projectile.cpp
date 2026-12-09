#include "projectile/projectile.h"
#include "../game_cycle/constants.h"

Projectile::Projectile(int line, double pos_x, double speed, int dirSign)
    : line_(line), pos_x_(pos_x), speed_(speed), dirSign_(dirSign), counted_(false)
{
    width_ = Config::PROJ_WIDTH;
    height_ = Config::PROJ_HEIGHT;

    int base = (line == 0) ? Config::LINE_BOTTOM_Y : (line == 2) ? Config::LINE_TOP_Y : Config::LINE_MIDDLE_Y;
    pos_y_ = base - Config::PROJ_HEIGHT;   // "стоит" на линии
}

void Projectile::update(double dt)
{
    pos_x_ += dirSign_ * speed_ * dt;
}

bool Projectile::offScreen() const
{
    return (dirSign_ > 0 && pos_x_ > Config::WINDOW_WIDTH + 100) || (dirSign_ < 0 && pos_x_ < -100);
}
