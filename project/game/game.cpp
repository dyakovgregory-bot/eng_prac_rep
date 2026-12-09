#include "game/game.h"
#include "game_cycle/constants.h"
#include <iostream>
#include <string>

Game::Game()
{
    best_ = 0;
    reset();
}

void Game::reset()
{
    player_.reset();
    spawner_.reset();
    score_ = 0;
    lives_ = Config::START_LIVES;
    elapsed_ = 0.0;
    state_ = GameState::Menu;
}

void Game::start()
{
    player_.reset();
    spawner_.reset();
    score_ = 0;
    lives_ = Config::START_LIVES;
    elapsed_ = 0.0;
    state_ = GameState::Playing;
}

void Game::togglePause()
{
    if (state_ == GameState::Playing)
    {
        state_ = GameState::Paused;
    }
    else if (state_ == GameState::Paused)
    {
        state_ = GameState::Playing;
    }
}

void Game::update(double dt)
{
    if (state_ != GameState::Playing) return;

    elapsed_ += dt;
    player_.update(dt);

    int dir = (player_.direction() == Direction::Right) ? +1 : -1;
    spawner_.update(dt, dir, elapsed_);

    checkCollisions();

    if (lives_ <= 0)
    {
        state_ = GameState::GameOver;
        if (score_ > best_)
        {
            best_ = score_;
        }
    }
}

void Game::checkCollisions()
{
    double playerLeftX = player_.posX();
    double playerRightX = player_.posX() + player_.width();
    double playerCenter = player_.posX() + player_.width() * 0.5;

    for (Projectile& projectile : spawner_.projectiles())
    {
        if (projectile.counted() || projectile.blocked()) continue;

        double projectileLeftX = projectile.posX();
        double projectileRightX = projectile.posX() + projectile.width();
        double projectileCenter = projectile.posX() + projectile.width() * 0.5;

        // 1. Ждём, пока снаряд хотя бы коснётся хитбокса игрока
        if (projectileRightX < playerLeftX || projectileLeftX > playerRightX) continue;

        // 2. Проверяем правильное направление взгляда (навстречу движению снаряда)
        bool facingObject = (projectile.dirSign() > 0 && player_.direction() == Direction::Left) ||
                            (projectile.dirSign() < 0 && player_.direction() == Direction::Right);

        // 3. Проверяем совпадение цвета костюма
        bool matchingForm =
            (projectile.color() == ProjColor::Red   && player_.form() == FormColor::Red) ||
            (projectile.color() == ProjColor::Green && player_.form() == FormColor::Green) ||
            (projectile.color() == ProjColor::Blue  && player_.form() == FormColor::Blue);

        // Блок костюмом срабатывает мгновенно при касании края игрока
        if (facingObject && matchingForm) {
            projectile.markBlocked();
            score_++;
            std::printf("blocked! score=%d\n", score_);
            continue;
        }

        // 4. Уворот по высоте или получение урона проверяем строго в момент прохождения центра
        bool passedCenter = (projectile.dirSign() > 0 && projectileCenter >= playerCenter) ||
                            (projectile.dirSign() < 0 && projectileCenter <= playerCenter);

        if (passedCenter) {
            bool dodgedByHeight = false;
            if (projectile.line() == 0) dodgedByHeight = player_.isJumping();      // нижняя линия -> прыжок
            else if (projectile.line() == 2) dodgedByHeight = player_.isSitting(); // верхняя линия -> присед

            if (dodgedByHeight) {
                projectile.markCounted();
                score_++;
                std::cout << "dodged! score= " << score_ << "\n";
            } else {
                projectile.markBlocked(); // убираем снаряд, чтобы не снял 2 жизни
                lives_--;
                std::cout << "hit! lives= " << lives_ << "\n";
            }
        }
    }
}


// void Game::checkCollisions()
// {
//     for (Projectile& projectile : spawner_.projectiles())
//     {
//         if (projectile.counted()) continue;

//         // проверяем пересечение по X
//         double playerLeftX = player_.posX();
//         double playerRightX = player_.posX() + player_.width();
//         double playerCenter = player_.posX() + player_.width() * 0.5;

//         double projectileLeftX = projectile.posX();
//         double projectileRightX = projectile.posX() + projectile.width();
//         double projectileCenter = projectile.posX() + projectile.width() * 0.5;

//         if (projectileRightX < playerLeftX || projectileLeftX > playerRightX) continue;

//         // 1. Проверяем направление взгляда по реальной позиции снаряда:
//         // Если снаряд левее центра игрока — смотрим влево (Left)
//         // Если снаряд правее центра игрока — смотрим вправо (Right)
//         bool facingObject = (projectileCenter <= playerCenter && player_.direction() == Direction::Left) ||
//                             (projectileCenter >= playerCenter && player_.direction() == Direction::Right);

//         // 2. Проверяем совпадение цвета окантовки с цветом объекта
//         bool matchingForm =
//             (projectile.color() == ProjColor::Red   && player_.form() == FormColor::Red) ||
//             (projectile.color() == ProjColor::Green && player_.form() == FormColor::Green) ||
//             (projectile.color() == ProjColor::Blue  && player_.form() == FormColor::Blue);

//         bool dodgedByForm = facingObject && matchingForm;

//         // 3. Проверяем прыжок / присед
//         bool dodgedByHeight = false;
//         if (projectile.line() == 0) dodgedByHeight = player_.isJumping();
//         else if (projectile.line() == 2) dodgedByHeight = player_.isSitting();

//         // Если отбили формой — объект сразу исчезает (markBlocked)
//         if (dodgedByForm) {
//             projectile.markBlocked();
//             score_++;
//             std::printf("blocked! score=%d\n", score_);
//             continue;
//         }

//         if (dodgedByHeight) {
//             projectile.markCounted();
//             score_++;
//             std::cout << "dodged! score= " << std::to_string(score_) << "\n";
//             continue;
//         }

//         // Если уворот не выполнен и снаряд дошел до центра игрока — засчитываем урон и убираем объект
//         bool passedCenter = (projectile.dirSign() > 0 && projectileCenter >= playerCenter) ||
//                             (projectile.dirSign() < 0 && projectileCenter <= playerCenter);

//         if (passedCenter) {
//             projectile.markBlocked();
//             lives_--;
//             std::cout << "hit! lives= " << std::to_string(lives_) << "\n";
//         }
//     }
// }