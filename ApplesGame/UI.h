#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include <vector>

namespace ApplesGame
{
    struct UIState
    {
        bool isGameOverTextVisible = false;

        sf::Text scoreText;
        sf::Text bestScoreText;
        sf::Text inputHintText;
        sf::Text gameOverText;
        sf::Text restartHintText;
        sf::Text startHintText;

        std::vector<sf::Text> leaderboardLines;
    };

    void InitUI(UIState& uiState, const sf::Font& font);
    void UpdateUI(UIState& uiState, const struct GameState& gameState,
        const std::vector<std::string>& leaderboardLines, float timeDelta);
    void DrawUI(UIState& uiState, sf::RenderWindow& window);
}
