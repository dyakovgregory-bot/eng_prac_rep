#include "projectile/projectile.h"
#include "game_cycle/constants.h"

Projectile::Projectile(int line, double posX, double speed, int directionSign, ProjColor color, int skinIndex)
    : line_(line), posX_(posX), speed_(speed), directionSign_(directionSign), 
      color_(color), skinIndex_(skinIndex), counted_(false), blocked_(false)
{
    width_ = Config::PROJ_WIDTH;
    height_ = Config::PROJ_HEIGHT;

    int base = (line == 0) ? Config::LINE_BOTTOM_Y
             : (line == 2) ? Config::LINE_TOP_Y
                           : Config::LINE_MIDDLE_Y;
    posY_ = base - Config::PROJ_HEIGHT;
}


void Projectile::update(double dt)
{
    posX_ += directionSign_ * speed_ * dt;
}

bool Projectile::offScreen() const
{
    return (directionSign_ > 0 && posX_ > Config::WINDOW_WIDTH + 100) || (directionSign_ < 0 && posX_ < -100);
}
