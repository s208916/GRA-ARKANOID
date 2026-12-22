#include "Game.h"
#include <iostream>
#include <optional>
#include <algorithm>

Game::Game()
    : m_window(sf::VideoMode({640u, 480u}), "Arkanoid test"),
      m_paletka(320.f, 440.f, 100.f, 20.f, 8.f),
      m_pilka(320.f, 300.f, 4.f, -3.f, 8.f)
{
    m_window.setFramerateLimit(60);

    // Generowanie siatki bloków 7x6
    const int ILOSC_KOLUMN = 6;
    const int ILOSC_WIERSZY = 7;
    const float ROZMIAR_BLOKU_Y = 25.f;
    const float ROZMIAR_BLOKU_X = (m_width - (ILOSC_KOLUMN - 1) * 2.f) / ILOSC_KOLUMN;

    for (int y = 0; y < ILOSC_WIERSZY; ++y) {
        for (int x = 0; x < ILOSC_KOLUMN; ++x) {
            float posX = x * (ROZMIAR_BLOKU_X + 2.f);
            float posY = y * (ROZMIAR_BLOKU_Y + 2.f) + 50.f;
            int L = (y < 1) ? 3 : (y < 3) ? 2 : 1;

            m_bloki.emplace_back(sf::Vector2f(posX, posY), sf::Vector2f(ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y), L);
        }
    }
}

void Game::run() {
    while (m_window.isOpen()) {
        sf::Time dt = m_deltaClock.restart();
        processEvents();
        update(dt);
        render();
    }
}

void Game::processEvents() {
    while (const std::optional event = m_window.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            m_window.close();
        }
        if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
            if (keyPressed->code == sf::Keyboard::Key::P) {
                m_savedState.capture(m_paletka, m_pilka, m_bloki);
                std::cout << "[SNAPSHOT] Zapisano stan gry! Pozostale bloki: "
                          << m_savedState.getBlocks().size()
                          << " | Pilka: (" << m_savedState.getBallPosition().x
                          << ", " << m_savedState.getBallPosition().y << ")" << std::endl;
            }
        }
    }
}

void Game::update(sf::Time dt) {
    (void)dt;

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) {
        m_paletka.moveLeft();
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) {
        m_paletka.moveRight();
    }
    m_paletka.clampToBounds(m_width);

    m_pilka.move();
    m_pilka.collideWalls(m_width, m_height);

    if (m_pilka.collidePaddle(m_paletka)) {
        std::cout << "HIT PADDLE\n";
    }

    // Kolizje piłki z blokami
    sf::FloatRect pilkaBounds(
        {m_pilka.getX() - m_pilka.getRadius(), m_pilka.getY() - m_pilka.getRadius()},
        {m_pilka.getRadius() * 2.f, m_pilka.getRadius() * 2.f}
    );

    for (auto& blok : m_bloki) {
        if (!blok.isDestroyed() && pilkaBounds.findIntersection(blok.getGlobalBounds()).has_value()) {
            blok.trafienie();
            m_pilka.bounceY();
            break;
        }
    }

    // Usuwanie zniszczonych bloków
    m_bloki.erase(
        std::remove_if(m_bloki.begin(), m_bloki.end(), [](const Stone& s) {
            return s.isDestroyed();
        }),
        m_bloki.end()
    );

    m_frameCounter++;
    if (m_frameCounter % 15 == 0) {
        std::cout << "x=" << m_pilka.getX()
                  << " y=" << m_pilka.getY()
                  << " vx=" << m_pilka.getVx()
                  << " vy=" << m_pilka.getVy() << std::endl;
    }

    if (m_pilka.getY() - m_pilka.getRadius() > m_height) {
        std::cout << "MISS! KONIEC GRY\n";
        m_window.close();
    }
}

void Game::render() {
    m_window.clear(sf::Color(20, 20, 30));

    for (const auto& blok : m_bloki) {
        blok.draw(m_window);
    }

    m_paletka.draw(m_window);
    m_pilka.draw(m_window);
    m_window.display();
}