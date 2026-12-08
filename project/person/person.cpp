#include "person.h"          // файл лежит в той же папке
#include "../game_cycle/constants.h"


static int lineY(int line) {
    switch (line) {
        case 0:  return Config::LINE_BOTTOM;
        case 2:  return Config::LINE_TOP;
        default: return Config::LINE_MIDDLE;
    }
}

Player::Player() { reset(); }

void Player::reset() {
    w_ = Config::PLAYER_W;
    h_ = Config::PLAYER_H;
    x_ = Config::PLAYER_X;
    line_ = 1;                // стартуем на средней линии
    stance_ = Stance::Stand;
    dir_ = Direction::Right;
    stanceTimer_ = 0.0;
    recomputeY();
}

void Player::recomputeY() {
    double base = lineY(line_);
    double height = (stance_ == Stance::Duck) ? Config::DUCK_H : Config::PLAYER_H;
    h_ = height;
    y_ = base - height;
    if (stance_ == Stance::Jump) y_ -= Config::JUMP_HEIGHT;
}

void Player::turnLeft()  { dir_ = Direction::Left; }
void Player::turnRight() { dir_ = Direction::Right; }

void Player::moveUp() {
    if (stance_ != Stance::Stand) return;
    if (line_ < 2) { line_++; recomputeY(); }
}

void Player::moveDown() {
    if (stance_ != Stance::Stand) return;
    if (line_ > 0) { line_--; recomputeY(); }
}

void Player::jump() {
    if (line_ != 0 || stance_ == Stance::Jump) return;
    stance_ = Stance::Jump;
    stanceTimer_ = Config::JUMP_DURATION;
    recomputeY();
}

void Player::duck() {
    if (line_ != 2 || stance_ == Stance::Duck) return;
    stance_ = Stance::Duck;
    stanceTimer_ = Config::DUCK_DURATION;
    recomputeY();
}

void Player::update(double dt) {
    if (stance_ == Stance::Stand) return;
    stanceTimer_ -= dt;
    if (stanceTimer_ <= 0) {
        stance_ = Stance::Stand;
        stanceTimer_ = 0.0;
        recomputeY();
    }
}