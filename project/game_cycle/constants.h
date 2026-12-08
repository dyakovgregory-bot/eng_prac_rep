#pragma once

namespace Config {
    // Window and time
    constexpr int WINDOW_WIDTH = 800;
    constexpr int WINDOW_HEIGHT = 600;
    constexpr double FPS = 60.0;
    constexpr double TICK_INTERVAL = 1.0 / FPS;

    // Player position
    constexpr int PLAYER_X = WINDOW_WIDTH / 2;

    // Projectile line coordinates
    constexpr int LANE_TOP_Y = 200;     // Sit to dodge
    constexpr int LANE_MID_Y = 300;     // Use costume to dodge
    constexpr int LANE_BOT_Y = 400;     // Jump to dodge

    // Speed (px/sec)
    constexpr double PROJECTILE_SPEED = 250.0;
}
