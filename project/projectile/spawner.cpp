#include "projectile/spawner.h"
#include "game_cycle/constants.h"
#include <algorithm>
#include <random>

Spawner::Spawner()
{
    reset();
}

void Spawner::reset()
{
    projectiles_.clear();
    timer_ = -0.5;
    lastLine_ = -1;
}

void Spawner::spawn(int playerDirection, double speed)
{
    static std::mt19937 gen(std::random_device{}());
    std::uniform_int_distribution<int> lineDist(0, 2);
    std::uniform_int_distribution<int> offsetDist(1, 2);
    std::uniform_int_distribution<int> dirDist(0, 1);
    std::uniform_int_distribution<int> colorDist(0, 2);
    std::uniform_int_distribution<int> skinDist(0, 2); // <-- Случайный скин (0, 1 или 2)

    int line = lineDist(gen);
    if (line == lastLine_)
    {
        line = (line + offsetDist(gen)) % 3;
    }
    lastLine_ = line;

    int projectileDirection = (dirDist(gen) == 0) ? +1 : -1;
    double x = (projectileDirection > 0) ? -Config::PROJ_WIDTH - 20.0
        : Config::WINDOW_WIDTH + 20.0;

    ProjColor color = static_cast<ProjColor>(colorDist(gen));
    int skinIndex = skinDist(gen); // <-- Выбираем номер скина

    projectiles_.emplace_back(line, x, speed, projectileDirection, color, skinIndex);
}

void Spawner::update(double dt, int playerDirection, double elapsed)
{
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
        std::remove_if(projectiles_.begin(), projectiles_.end(), [](const Projectile& p) { return p.offScreen() || p.blocked(); }),
        projectiles_.end()
    );
}
