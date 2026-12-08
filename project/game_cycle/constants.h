#pragma once

namespace Config {
    // Window and time
    constexpr int WINDOW_WIDTH = 800;
    constexpr int WINDOW_HEIGHT = 600;
    constexpr double FPS = 60.0;
    constexpr double TICK_INTERVAL = 1.0 / FPS;

    // Player position
    constexpr int    PLAYER_W      = 50;    // ширина персонажа
    constexpr int    PLAYER_H      = 100;   // высота персонажа
    constexpr int    DUCK_H        = 50;    // высота в приседе
    constexpr int    JUMP_HEIGHT   = 120;   // насколько поднимается при прыжке
    constexpr double JUMP_DURATION = 0.45;  // время прыжка (сек)
    constexpr double DUCK_DURATION = 0.45;  // время приседа (сек)
    constexpr double PLAYER_X      = 450.0; // начальная позиция по X (центр экрана)
    constexpr int LINE_TOP    = 130;
    constexpr int LINE_MIDDLE = 300;
    constexpr int LINE_BOTTOM = 470;

    // Projectile line coordinates
    constexpr int LANE_TOP_Y = 200;     // Sit to dodge
    constexpr int LANE_MID_Y = 300;     // Use costume to dodge
    constexpr int LANE_BOT_Y = 400;     // Jump to dodge

    // Speed (px/sec)
    constexpr double PROJECTILE_SPEED = 250.0;
}
