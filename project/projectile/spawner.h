#pragma once
#include "projectile/projectile.h"
#include <vector>

class Spawner
{
public:
    Spawner();
    void reset();

    void update(double dt, int playerDir, double elapsed);

    std::vector<Projectile>& projectiles() { return projectiles_; }
    const std::vector<Projectile>& projectiles() const { return projectiles_; }

private:
    std::vector<Projectile> projectiles_;
    double timer_;
    int lastLine_;

    void spawn(int playerDir, double speed);
};
