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
    player_.returnToStand(dt);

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
        if (projectile.counted()) continue;

        // проверяем пересечение по X
        double playerLeftX = player_.posX();
        double playerRightX = player_.posX() + player_.width();
        double projectileLeftX = projectile.posX();
        double projectileRightX = projectile.posX() + projectile.width();
        if (projectileRightX < playerLeftX || projectileLeftX > projectileRightX) continue;

        // X пересеклись
        if (projectile.line() != player_.line())
        {
            // на другой линии — пролетает мимо
            projectile.markCounted();
            continue;
        }

        // та же линия — проверяем стойку
        bool dodged = false;
        if (projectile.line() == 0)
        {
            dodged = player_.isJumping(); // низ → прыжок
        }
        else if (projectile.line() == 1)
        {
            dodged = player_.stance() == Posture::Stand; // середина → Stand
        }
        else
        {
            dodged = player_.isSitting(); // верх → присед
        }

        projectile.markCounted();
        if (dodged)
        {
            score_++;
            std::cout << "dodged! score= " << std::to_string(score_) << "\n";
        }
        else
        {
            lives_--;
            std::cout << "hit! lives= " << std::to_string(lives_) << "\n";
        }
    }
}