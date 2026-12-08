#include "window.h"
#include "constants.h"
#include <FL/fl_draw.H>

GameWindow::GameWindow(int w, int h, const char* title) : Fl_Double_Window(w, h, title)
{
    // Запускаем первый тик таймера
    Fl::add_timeout(Config::TICK_INTERVAL, timerCallback, this);
}

void GameWindow::timerCallback(void* userdata)
{
    // Преобразуем указатель обратно в наше окно
    auto* window = static_cast<GameWindow*>(userdata);

    // 1. Обновляем логику игры
    window->game.update(Config::TICK_INTERVAL);

    // 2. Перерисовываем экран
    window->redraw();

    // 3. Перезапускаем таймер на следующий кадр
    Fl::repeat_timeout(Config::TICK_INTERVAL, timerCallback, userdata);
}

void GameWindow::draw()
{
    // Очистка окна
    Fl_Double_Window::draw();

    // Временная визуализация трёх линий (для проверки координат)
    fl_color(FL_GRAY);
    fl_line(0, Config::LINE_TOP_Y, Config::WINDOW_WIDTH, Config::LINE_TOP_Y);
    fl_line(0, Config::LINE_MIDDLE_Y, Config::WINDOW_WIDTH, Config::LINE_MIDDLE_Y);
    fl_line(0, Config::LINE_BOTTOM_Y, Config::WINDOW_WIDTH, Config::LINE_BOTTOM_Y);

    // Временная визуализация игрока по центру (красный квадрат)
    fl_color(FL_RED);
    fl_rectf(Config::PLAYER_POS_X - 20, Config::LINE_MIDDLE_Y - 40, 40, 80);
}

int GameWindow::handle(int event)
{
    // Заготовка для обработки нажатий клавиш (FL_KEYDOWN)
    return Fl_Double_Window::handle(event);
}
