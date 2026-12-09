#include "spawner.h"
#include "../game_cycle/constants.h"
#include <algorithm>
#include <cstdlib>

Spawner::Spawner() { reset(); }

void Spawner::reset() {
    projectiles_.clear();
    timer_ = -0.5;
    lastLine_ = -1;
}

void Spawner::spawn(int /*playerDir*/, double speed) {
    int line = std::rand() % 3;
    if (line == lastLine_) line = (line + 1 + std::rand() % 2) % 3;
    lastLine_ = line;

    // Случайная сторона: +1 (летит слева направо) или -1 (летит справа налево)
    int projDir = (std::rand() % 2 == 0) ? +1 : -1;
    double x = (projDir > 0) ? -Config::PROJ_WIDTH - 20.0
                             : Config::WINDOW_WIDTH + 20.0;

    // Случайный цвет снаряда
    ProjColor color = static_cast<ProjColor>(std::rand() % 3);

    projectiles_.emplace_back(line, x, speed, projDir, color);
}

void Spawner::update(double dt, int playerDir, double elapsed) {
    double t = std::min(1.0, elapsed / Config::DIFFICULTY_TIME);
    double speed = Config::BASE_PROJ_SPEED
                 + (Config::MAX_PROJ_SPEED - Config::BASE_PROJ_SPEED) * t;
    double interval = Config::BASE_SPAWN_INTERVAL
                    + (Config::MIN_SPAWN_INTERVAL - Config::BASE_SPAWN_INTERVAL) * t;

    timer_ += dt;
    while (timer_ >= interval) {
        timer_ -= interval;
        spawn(playerDir, speed);
    }

    for (auto& p : projectiles_) p.update(dt);

    // Удаляем снаряды, которые улетели за экран ИЛИ были отбиты/столкнулись
    projectiles_.erase(
        std::remove_if(projectiles_.begin(), projectiles_.end(),
                       [](const Projectile& p) { return p.offScreen() || p.blocked(); }),
        projectiles_.end());
}
