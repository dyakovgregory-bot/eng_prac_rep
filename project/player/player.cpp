#include "player.h"
#include "../game_cycle/constants.h"

Player::Player() { reset(); }

void Player::reset()
{
    width_ = Config::PLAYER_WIDTH;
    height_ = Config::PLAYER_HEIGHT;
    pos_x_ = Config::PLAYER_POS_X;
    posture_ = Posture::Stand;
    form_ = FormColor::Red; // изначально в красной форме
    direction_ = Direction::Right;
    postureTimer_ = 0.0;
    recomputeY();
}

void Player::recomputeY()
{
    double base = Config::LINE_BOTTOM_Y;
    double height = (posture_ == Posture::Sit) ? Config::SIT_HEIGHT : Config::PLAYER_HEIGHT;
    height_ = height;
    pos_y_ = base - height;

    if (posture_ == Posture::Jump)
    {
        pos_y_ -= Config::JUMP_HEIGHT;
    }
}

void Player::turnLeft()  { direction_ = Direction::Left; }
void Player::turnRight() { direction_ = Direction::Right; }

void Player::jump()
{
    if (posture_ != Posture::Stand) return;
    posture_ = Posture::Jump;
    postureTimer_ = Config::JUMP_DURATION;
    recomputeY();
}

void Player::sit()
{
    if (posture_ != Posture::Stand) return;
    posture_ = Posture::Sit;
    postureTimer_ = Config::SIT_DURATION;
    recomputeY();
}

void Player::setForm(FormColor form)
{
    form_ = form; // переключаем цвет в любой момент без таймера
}

void Player::update(double dt)
{
    if (posture_ == Posture::Stand) return;
    postureTimer_ -= dt;
    if (postureTimer_ <= 0.0)
    {
        posture_ = Posture::Stand;
        postureTimer_ = 0.0;
        recomputeY();
    }
}
