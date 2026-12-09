#pragma once

namespace Config {
    // Window and time
    constexpr int WINDOW_WIDTH = 800;
    constexpr int WINDOW_HEIGHT = 600;
    constexpr double FPS = 60.0;
    constexpr double TICK_INTERVAL = 1.0 / FPS;

    // Player (высота перекрывает все 3 линии)
    constexpr int PLAYER_WIDTH = 50;
    constexpr int PLAYER_HEIGHT = 340;      // Y от 100 до 440 (закрывает 160, 300, 440)
    constexpr int SIT_HEIGHT = 240;         // при приседе Y от 200 до 440 (открывает только 160)
    constexpr int JUMP_HEIGHT = 110;        // при прыжке Y от -10 до 330 (открывает только 440)
    constexpr double JUMP_DURATION = 0.45;  // sec
    constexpr double SIT_DURATION = 0.45;   // sec
    constexpr double FORM_DURATION = 0.45;  // длительность удержания формы (цвета)
    constexpr double PLAYER_POS_X = 375.0;  // ровно по центру экрана (800/2 - 50/2)
    constexpr int START_LIVES = 3;

    // Projectile line coordinates
    constexpr int LINE_TOP_Y = 160;         // sit to dodge
    constexpr int LINE_MIDDLE_Y = 300;      // only form + direction to dodge
    constexpr int LINE_BOTTOM_Y = 440;      // jump to dodge

    constexpr int PROJ_WIDTH = 40;
    constexpr int PROJ_HEIGHT = 40;
    constexpr double BASE_PROJ_SPEED = 300.0;
    constexpr double MAX_PROJ_SPEED = 900.0;
    constexpr double BASE_SPAWN_INTERVAL = 1.2;
    constexpr double MIN_SPAWN_INTERVAL = 0.35;
    constexpr double DIFFICULTY_TIME = 60.0;
}
