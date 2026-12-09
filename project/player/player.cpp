#include "player/player.h"
#include "game_cycle/constants.h"

static int lineY(int line)
{
    switch (line)
    {
        case 0: return Config::LINE_BOTTOM_Y;
        case 2: return Config::LINE_TOP_Y;
        default: return Config::LINE_MIDDLE_Y;
    }
}

Player::Player() { reset(); }

void Player::reset()
{
    width_ = Config::PLAYER_WIDTH;
    height_ = Config::PLAYER_HEIGHT;
    posX_ = Config::PLAYER_POS_X;
    line_ = 1;
    posture_ = Posture::Stand;
    direction_ = Direction::Right;
    postureTimer_ = 0.0;
    recomputeY();
}

void Player::recomputeY()
{
    double base = lineY(line_);
    double height = (posture_ == Posture::Sit) ? Config::SIT_HEIGHT : Config::PLAYER_HEIGHT;
    height_ = height;
    posY_ = base - height;
    if (posture_ == Posture::Jump)
    {
        posY_ -= Config::JUMP_HEIGHT;
    }
}

void Player::turnLeft()
{
    direction_ = Direction::Left;
}

void Player::turnRight()
{
    direction_ = Direction::Right;
}

void Player::moveUp()
{
    if (posture_ != Posture::Stand) return;
    if (line_ < 2)
    {
        line_++;
        recomputeY();
    }
}

void Player::moveDown()
{
    if (posture_ != Posture::Stand) return;
    if (line_ > 0)
    {
        line_--;
        recomputeY();
    }
}

void Player::jump()
{
    if (line_ != 0 || posture_ == Posture::Jump) return;
    posture_ = Posture::Jump;
    postureTimer_ = Config::JUMP_DURATION;
    recomputeY();
}

void Player::sit()
{
    if (line_ != 2 || posture_ == Posture::Sit) return;
    posture_ = Posture::Sit;
    postureTimer_ = Config::SIT_DURATION;
    recomputeY();
}

void Player::returnToStand(double dt)
{
    if (posture_ == Posture::Stand) return;
    postureTimer_ -= dt;
    if (postureTimer_ <= 0)
    {
        posture_ = Posture::Stand;
        postureTimer_ = 0.0;
        recomputeY();
    }
}