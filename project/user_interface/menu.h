#pragma once

class Menu
{
private:
    int btnX = 0;
    int btnY = 0;
    const int btnW = 220;
    const int btnH = 50;

    void drawOverlay(int w, int h) const;
    void drawButton(const char* label, int w, int yPos);

public:
    void drawStartMenu(int w, int h);
    void drawPauseMenu(int w, int h);
    void drawGameOver(int w, int h, int finalScore);

    bool isButtonClicked(int mouseX, int mouseY) const;
};
