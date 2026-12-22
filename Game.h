#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include "Paletka.h"
#include "Pilka.h"
#include "Stone.h"
#include "GameState.h"

class Game {
private:
    sf::RenderWindow m_window;
    sf::Clock m_deltaClock;
    Paletka m_paletka;
    Pilka m_pilka;
    std::vector<Stone> m_bloki;
    GameState m_savedState;

    const float m_width = 640.f;
    const float m_height = 480.f;
    int m_frameCounter = 0;

    void processEvents();
    void update(sf::Time dt);
    void render();

public:
    Game();
    void run();
};