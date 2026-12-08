#pragma once
#include <vector>
#include "projectile/projectile.h"

class Spawner {
public:
    Spawner();
    void reset();

    // playerDir: +1 = смотрит вправо, -1 = влево
    void update(double dt, int playerDir, double elapsed);

    std::vector<Projectile>& projectiles() { return projectiles_; }
    const std::vector<Projectile>& projectiles() const { return projectiles_; }

private:
    std::vector<Projectile> projectiles_;
    double timer_;
    int    lastLine_;

    void spawn(int playerDir, double speed);
};
