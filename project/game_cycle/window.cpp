#include "game_cycle/constants.h"
#include "game_cycle/window.h"
#include "renderer/renderer.h"
#include "user_interface/game_state.h"
#include <FL/Fl.H>
#include <FL/fl_draw.H>

GameWindow::GameWindow(int w, int h, const char* title) : Fl_Double_Window(w, h, title)
{
    Fl::add_timeout(Config::TICK_INTERVAL, timerCallback, this);
}

void GameWindow::timerCallback(void* userdata)
{
    auto* window = static_cast<GameWindow*>(userdata);

    // Класс Game внутри себя сам проверяет, что state_ == GameState::Playing
    window->game.update(Config::TICK_INTERVAL);

    window->redraw();
    Fl::repeat_timeout(Config::TICK_INTERVAL, timerCallback, userdata);
}

void GameWindow::draw()
{
    Fl_Double_Window::draw();
    Renderer::drawWorld(game);

    // Собираем актуальные цифры из игры для HUD
    GameStats currentStats;
    currentStats.score = game.score();
    currentStats.lives = game.lives();
    currentStats.best  = game.best();

    // Отрисовка интерфейса по состоянию из game.state()
    switch (game.state())
    {
        case GameState::Menu:
        {
            menu.drawStartMenu(w(), h());
            break;
        }
        case GameState::Playing:
        {
            hud.draw(currentStats, w());
            break;
        }
        case GameState::Paused:
        {
            hud.draw(currentStats, w());
            menu.drawPauseMenu(w(), h());
            break;
        }
        case GameState::GameOver:
        {
            menu.drawGameOver(w(), h(), game.score());
            break;
        }
    }
}

int GameWindow::handle(int event)
{
    if (event == FL_KEYDOWN)
    {
        int key = Fl::event_key();

        // Старт или рестарт по Enter
        if (key == FL_Enter || key == FL_KP_Enter)
        {
            if (game.state() == GameState::Menu || game.state() == GameState::GameOver)
            {
                game.start();
                return 1;
            }
        }

        // Пауза по Esc
        if (key == FL_Escape)
        {
            if (game.state() == GameState::Playing || game.state() == GameState::Paused)
            {
                game.togglePause();
            }
            return 1; // Перехватываем Esc, чтобы FLTK не закрыл окно
        }

        // Управление персонажем во время игры (подключаем методы тиммейта)
        if (game.state() == GameState::Playing)
        {
            if (key == FL_Left || key == 'a')
            {
                game.onLeft();
                return 1;
            }
            if (key == FL_Right || key == 'd')
            {
                game.onRight();
                return 1;
            }
            if (key == ' ' || key == FL_Up || key == 'w') { game.onJump(); return 1; }
            if (key == FL_Control_L || key == FL_Down || key == 's') { game.onSit(); return 1; }
            
            // Переключение постоянной формы (цвета)
            if (key == '1' || key == 'j') { game.onForm(FormColor::Red);   return 1; }
            if (key == '2' || key == 'k') { game.onForm(FormColor::Green); return 1; }
            if (key == '3' || key == 'l') { game.onForm(FormColor::Blue);  return 1; }
        }
    }

    // Клик мышкой по кнопкам меню
    if (event == FL_PUSH && Fl::event_button() == FL_LEFT_MOUSE)
    {
        int mx = Fl::event_x();
        int my = Fl::event_y();

        if (menu.isButtonClicked(mx, my))
        {
            if (game.state() == GameState::Menu || game.state() == GameState::GameOver)
            {
                game.start();
                return 1;
            }
            else if (game.state() == GameState::Paused)
            {
                game.togglePause();
                return 1;
            }
        }
    }

    return Fl_Double_Window::handle(event);
}
