#pragma once
#include <FL/Fl.H>
#include <FL/Fl_Double_Window.H>

// Заглушка класса игры, чтобы окно уже сейчас могло вызывать game.update()
struct Game
{
    void update(double dt)
    {
        // Сюда позже добавится логика движения снарядов и проверки столкновений
    }
};

class GameWindow : public Fl_Double_Window
{
private:
    Game game;
    static void timerCallback(void* userdata); // Коллбэк для Fl::add_timeout

public:
    GameWindow(int w, int h, const char* title);
    void draw() override;       // Отрисовка кадра
    int handle(int event) override; // Задел на будущее для клавиатуры
};
