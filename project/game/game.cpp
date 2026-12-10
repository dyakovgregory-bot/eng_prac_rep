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
    for (Projectile& projectile : spawner_.projectiles())
    {
        if (projectile.counted())
        {
            continue;
        }

        // Границы игрока по X и Y
        double playerLeft = player_.posX();
        double playerRight = player_.posX() + player_.width();
        double playerTop = player_.posY();
        double playerBottom = player_.posY() + player_.height();

        // Границы снаряда по X и Y
        double projLeft = projectile.posX();
        double projRight = projectile.posX() + projectile.width();
        double projTop = projectile.posY();
        double projBottom = projectile.posY() + projectile.height();

        // 1. Проверяем, проехал ли снаряд полностью мимо игрока (успешный перепрыг/подкат)
        bool passedPlayer = (projectile.dirSign() > 0 && projLeft > playerRight) ||
            (projectile.dirSign() < 0 && projRight < playerLeft);

        if (passedPlayer)
        {
            projectile.markCounted(); // помечаем, чтобы не начислить очко дважды, но НЕ удаляем!
            score_++;
            continue;
        }

        // 2. Проверяем реальное пересечение хитбоксов по X и по Y (AABB)
        bool overlapX = (projRight >= playerLeft) && (projLeft <= playerRight);
        bool overlapY = (projBottom >= playerTop) && (projTop <= playerBottom);

        // Если хитбоксы не пересекаются (игрок в прыжке над блоком или присел под ним) — пропускаем
        if (!overlapX || !overlapY)
        {
            continue;
        }

        // 3. Хитбоксы пересеклись (столкновение или приземление на блок) — проверяем защиту формой
        bool facingObject = (projectile.dirSign() > 0 && player_.direction() == Direction::Left) ||
            (projectile.dirSign() < 0 && player_.direction() == Direction::Right);

        bool matchingForm = (projectile.color() == ProjColor::Red && player_.form() == FormColor::Red) ||
            (projectile.color() == ProjColor::Green && player_.form() == FormColor::Green) ||
            (projectile.color() == ProjColor::Blue && player_.form() == FormColor::Blue);

        if (facingObject && matchingForm)
        {
            projectile.markBlocked(); // отбили формой — исчезает, жизнь цела
            score_++;
        }
        else
        {
            projectile.markBlocked(); // врезались или приземлились без нужной формы — минус жизнь
            lives_--;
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