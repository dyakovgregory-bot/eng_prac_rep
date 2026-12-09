#pragma once
#include "./player/player.h"
#include "projectile/spawner.h"

enum class GameState { Menu, Playing, Paused, GameOver };

class Game {
public:
    Game();

    void start();// сброс + Playing
    void reset();// возврат в Menu
    void togglePause();
    void update(double dt);

    GameState state() const { return state_; }
    int score() const { return score_; }
    int best() const { return best_; }
    int lives() const { return lives_; }
    double elapsed() const { return elapsed_; }
    const Player&  player() const { return player_; }
    const Spawner& spawner() const { return spawner_; }

    // Ввод
    void onLeft() { player_.turnLeft(); }
    void onRight() { player_.turnRight(); }
    void onUp() { player_.moveUp(); }
    void onDown() { player_.moveDown(); }
    void onJump() { player_.jump(); }
    void onDuck() { player_.sit(); }

private:
    GameState state_;
    Player player_;
    Spawner spawner_;
    int score_;
    int best_;
    int lives_;
    double elapsed_;

    void checkCollisions();
};