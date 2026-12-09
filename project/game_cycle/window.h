#pragma once
#include <FL/Fl.H>
#include <FL/Fl_Double_Window.H>
#include "../game/game.h"
#include "../user_interface/game_state.h"
#include "../user_interface/hud.h"
#include "../user_interface/menu.h"

class GameWindow : public Fl_Double_Window {
private:
    Game game;
    HUD hud;
    Menu menu;

    static void timerCallback(void* userdata);

public:
    GameWindow(int w, int h, const char* title);
    void draw() override;
    int handle(int event) override;
};
