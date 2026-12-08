#pragma once

namespace Config {
    // Window and time
    constexpr int WINDOW_WIDTH = 800;
    constexpr int WINDOW_HEIGHT = 600;
    constexpr double FPS = 60.0;
    constexpr double TICK_INTERVAL = 1.0 / FPS;

    // Player
    constexpr int PLAYER_WIDTH = 50;
    constexpr int PLAYER_HEIGHT = 100;
    constexpr int SIT_HEIGHT = 50;
    constexpr int JUMP_HEIGHT = 120;
    constexpr double JUMP_DURATION = 0.45; // sec
    constexpr double SIT_DURATION = 0.45; // sec
    constexpr double PLAYER_POS_X = 450.0; // initial position, center of screen

    // Projectile line coordinates
    constexpr int LINE_TOP_Y = 130; // sit to dodge
    constexpr int LINE_MIDDLE_Y = 300; // use costume to dodge
    constexpr int LINE_BOTTOM_Y = 470; // jump to dodge
    constexpr int PROJ_WIDTH = 40;
    constexpr int PROJ_HEIGHT = 40;
    constexpr int PROJ_W = 40;
    constexpr int PROJ_H = 40;
    constexpr double BASE_PROJ_SPEED = 300.0;
    constexpr double MAX_PROJ_SPEED = 900.0;
    constexpr double BASE_SPAWN_INTERVAL = 1.2;
    constexpr double MIN_SPAWN_INTERVAL = 0.35;
    constexpr double DIFFICULTY_TIME = 60.0; // секунд до максимума


    // Speed (px/sec)
    constexpr double PROJECTILE_SPEED = 250.0;
}
