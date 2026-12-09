#include "game.h"
#include "./game_cycle/constants.h"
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
    player_.returnToStand(dt);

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

        // проверяем пересечение по X
        double pL = player_.pos_x();
        double pR = player_.pos_x() + player_.width();
        double oL = o.pos_x();
        double oR = o.pos_x() + o.width();
        if (oR < pL || oL > pR) continue;

        // X пересеклись
        if (o.line() != player_.line()) {
            // на другой линии — пролетает мимо
            o.markCounted();
            continue;
        }

        // та же линия — проверяем стойку
        bool dodged = false;
        if (o.line() == 0) dodged = player_.isJumping(); // низ → прыжок
        else if (o.line() == 1) dodged = player_.stance() == Posture::Stand; // середина → Stand
        else dodged = player_.isSitting(); // верх → присед

        o.markCounted();
        if (dodged) {
            score_++;
            std::printf("dodged! score=%d\n", score_);
        } else {
            lives_--;
            std::printf("hit! lives=%d\n", lives_);
        }
    }
}