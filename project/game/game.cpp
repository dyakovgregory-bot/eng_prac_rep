#include "game.h"
#include "../game_cycle/constants.h"
#include <cstdio>

Game::Game() {
    best_ = 0;
    reset();
}

void Game::reset() {
    player_.reset();
    spawner_.reset();
    score_ = 0;
    lives_ = Config::START_LIVES;
    elapsed_ = 0.0;
    state_ = GameState::Menu;
}

void Game::start() {
    player_.reset();
    spawner_.reset();
    score_ = 0;
    lives_ = Config::START_LIVES;
    elapsed_ = 0.0;
    state_ = GameState::Playing;
}

void Game::togglePause() {
    if (state_ == GameState::Playing) state_ = GameState::Paused;
    else if (state_ == GameState::Paused) state_ = GameState::Playing;
}

void Game::update(double dt) {
    if (state_ != GameState::Playing) return;

    elapsed_ += dt;
    player_.update(dt);

    int dir = (player_.direction() == Direction::Right) ? +1 : -1;
    spawner_.update(dt, dir, elapsed_);

    checkCollisions();

    if (lives_ <= 0) {
        state_ = GameState::GameOver;
        if (score_ > best_) best_ = score_;
    }
}

void Game::checkCollisions() {
    for (auto& o : spawner_.projectiles()) {
        if (o.counted()) continue;

        double pL = player_.pos_x();
        double pR = player_.pos_x() + player_.width();
        double pCenter = player_.pos_x() + player_.width() * 0.5;

        double oL = o.pos_x();
        double oR = o.pos_x() + o.width();
        double oCenter = o.pos_x() + o.width() * 0.5;

        // Если снаряд еще не долетел до игрока — пропускаем
        if (oR < pL || oL > pR) continue;

        // 1. Проверяем направление взгляда по реальной позиции снаряда:
        // Если снаряд левее центра игрока — смотрим влево (Left)
        // Если снаряд правее центра игрока — смотрим вправо (Right)
        bool facingObject = (oCenter <= pCenter && player_.direction() == Direction::Left) ||
                            (oCenter >= pCenter && player_.direction() == Direction::Right);

        // 2. Проверяем совпадение цвета окантовки с цветом объекта
        bool matchingForm =
            (o.color() == ProjColor::Red   && player_.form() == FormColor::Red) ||
            (o.color() == ProjColor::Green && player_.form() == FormColor::Green) ||
            (o.color() == ProjColor::Blue  && player_.form() == FormColor::Blue);

        bool dodgedByForm = facingObject && matchingForm;

        // 3. Проверяем прыжок / присед
        bool dodgedByHeight = false;
        if (o.line() == 0) dodgedByHeight = player_.isJumping();
        else if (o.line() == 2) dodgedByHeight = player_.isSitting();

        // Если отбили формой — объект сразу исчезает (markBlocked)
        if (dodgedByForm) {
            o.markBlocked();
            score_++;
            std::printf("blocked! score=%d\n", score_);
            continue;
        }

        // Если увернулись прыжком или приседом — очко засчитано, объект летит дальше
        if (dodgedByHeight) {
            o.markCounted();
            score_++;
            std::printf("dodged! score=%d\n", score_);
            continue;
        }

        // Если уворот не выполнен и снаряд дошел до центра игрока — засчитываем урон и убираем объект
        bool passedCenter = (o.dirSign() > 0 && oCenter >= pCenter) ||
                            (o.dirSign() < 0 && oCenter <= pCenter);

        if (passedCenter) {
            o.markBlocked();
            lives_--;
            std::printf("hit! lives=%d\n", lives_);
        }
    }
}
