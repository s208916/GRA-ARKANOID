#include "GameState.h"

void GameState::capture(const Paletka& paddle, const Pilka& ball, const std::vector<Stone>& stones) {
    paddlePosition = {paddle.getX(), paddle.getY()};
    ballPosition = {ball.getX(), ball.getY()};
    ballVelocity = {ball.getVx(), ball.getVy()};

    blocks.clear();
    blocks.reserve(stones.size());

    for (const auto& stone : stones) {
        if (!stone.isDestroyed()) {
            sf::Vector2f pos = stone.getPosition();
            blocks.push_back({pos.x, pos.y, stone.getHP()});
        }
    }
}