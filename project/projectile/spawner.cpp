#include "projectile/spawner.h"
#include "game_cycle/constants.h"
#include <algorithm>
#include <cstdlib>

Spawner::Spawner() { reset(); }

void Spawner::reset()
{
    projectiles_.clear();
    timer_ = -0.5;       // полсекунды до первого спавна
    lastLine_ = -1;
}

void Spawner::spawn(int playerDirection, double speed)
{
    // выбираем линию, желательно не ту же, что в прошлый раз
    int line = std::rand() % 3;
    if (line == lastLine_)
    {
        line = (line + 1 + std::rand() % 2) % 3;
    }
    lastLine_ = line;

    // Случайная сторона: +1 (летит слева направо) или -1 (летит справа налево)
    int projectileDirection = (std::rand() % 2 == 0) ? +1 : -1;
    double x = (projectileDirection > 0) ? -Config::PROJ_WIDTH - 20.0
                             : Config::WINDOW_WIDTH + 20.0;

    // Случайный цвет снаряда
    ProjColor color = static_cast<ProjColor>(std::rand() % 3);

    projectiles_.emplace_back(line, x, speed, projectileDirection, color);
}

void Spawner::update(double dt, int playerDirection, double elapsed)
{
    // рост сложности
    double t = std::min(1.0, elapsed / Config::DIFFICULTY_TIME);
    double speed = Config::BASE_PROJ_SPEED + (Config::MAX_PROJ_SPEED - Config::BASE_PROJ_SPEED) * t;
    double interval = Config::BASE_SPAWN_INTERVAL + (Config::MIN_SPAWN_INTERVAL - Config::BASE_SPAWN_INTERVAL) * t;

    timer_ += dt;
    while (timer_ >= interval)
    {
        timer_ -= interval;
        spawn(playerDirection, speed);
    }

    for (auto& p : projectiles_)
    {
        p.update(dt);
    }

    projectiles_.erase(
        std::remove_if(projectiles_.begin(), projectiles_.end(), [](const Projectile& p){ return p.offScreen(); }),
        projectiles_.end()
    );
}
