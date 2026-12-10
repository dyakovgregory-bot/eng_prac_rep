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
