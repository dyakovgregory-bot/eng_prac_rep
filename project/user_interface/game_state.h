#pragma once

// Данные, которые HUD считывает из игровой логики
struct GameStats
{
    int score = 0;
    int lives = 3;
    int best = 0; // Добавили лучший счёт из класса тиммейта
};
