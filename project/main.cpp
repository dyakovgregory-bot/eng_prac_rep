#include "game_cycle/window.h"
#include "game_cycle/constants.h"
#include <FL/Fl.H>
#include <FL/Fl_Shared_Image.H>

int main()
{
    fl_register_images(); 
    GameWindow window(Config::WINDOW_WIDTH, Config::WINDOW_HEIGHT, "Инженерный практикум: 2D Игра");
    window.show();
    return Fl::run();
}
