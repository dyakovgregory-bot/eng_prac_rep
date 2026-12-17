#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <cassert>
#include <cmath>
#include "../project/player/player.h"
#include "../project/projectile/projectile.h"
#include "../project/game/game.h"

bool isClose(double a, double b, double eps = 1e-5)
{
    return std::abs(a - b) < eps;
}

int main()
{
    std::ifstream file("tests/test_cases.txt");
    if (!file.is_open())
    {
        std::cerr << "Error: file not found tests/test_cases.txt!\n";
        return 1;
    }

    std::string line;
    int passed = 0;

    while (std::getline(file, line))
    {
        if (line.empty() || line[0] == '#')
        {
            continue;
        }

        std::istringstream iss(line);
        std::string testType;
        iss >> testType;

        if (testType == "TEST_PLAYER")
        {
            std::string action;
            double dt;
            int expectedPosture;
            iss >> action >> dt >> expectedPosture;

            Player p;
            if (action == "jump") p.jump();
            else if (action == "sit") p.sit();

            p.update(dt);

            assert(static_cast<int>(p.posture()) == expectedPosture);
            passed++;
        }
        else if (testType == "TEST_PROJ")
        {
            int dir;
            double speed, dt, expectedDeltaX;
            iss >> dir >> speed >> dt >> expectedDeltaX;

            Projectile proj(1, 0.0, speed, dir, ProjColor::Red);
            double startX = proj.posX();
            proj.update(dt);

            assert(isClose(proj.posX() - startX, expectedDeltaX));
            passed++;
        }
        else if (testType == "TEST_GAME")
        {
            int expectedState, expectedScore;
            iss >> expectedState >> expectedScore;

            Game g;
            g.start();
            assert(static_cast<int>(g.state()) == expectedState);
            assert(g.score() == expectedScore);
            passed++;
        }
    }

    std::cout << "Tests completed: " << passed << "\n";
    return 0;
}
