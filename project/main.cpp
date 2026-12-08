#include "game_cycle/window.h"
#include "game_cycle/constants.h"

int main() {
    GameWindow window(Config::WINDOW_WIDTH, Config::WINDOW_HEIGHT, "Инженерный практикум: 2D Игра");
    window.show();
    return Fl::run();
}
