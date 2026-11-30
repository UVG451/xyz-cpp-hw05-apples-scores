#include "UI.h"
#include "Game.h"
#include "Math.h"

namespace ApplesGame
{
    void InitUI(UIState& uiState, const sf::Font& font)
    {
        uiState.scoreText.setFont(font);
        uiState.scoreText.setCharacterSize(24);
        uiState.scoreText.setFillColor(sf::Color::Yellow);

        uiState.bestScoreText.setFont(font);
        uiState.bestScoreText.setCharacterSize(24);
        uiState.bestScoreText.setFillColor(sf::Color::Cyan);

        uiState.inputHintText.setFont(font);
        uiState.inputHintText.setCharacterSize(18);
        uiState.inputHintText.setFillColor(sf::Color::White);
        uiState.inputHintText.setString("Arrow keys / WASD to move | Apple +1");
        uiState.inputHintText.setOrigin(GetTextOrigin(uiState.inputHintText, { 1.f, 0.f }));

        uiState.isGameOverTextVisible = false;
        uiState.gameOverText.setFont(font);
        uiState.gameOverText.setCharacterSize(48);
        uiState.gameOverText.setStyle(sf::Text::Bold);
        uiState.gameOverText.setFillColor(sf::Color::Red);
        uiState.gameOverText.setString("GAME OVER");
        uiState.gameOverText.setOrigin(GetTextOrigin(uiState.gameOverText, { 0.5f, 0.5f }));

        uiState.restartHintText.setFont(font);
        uiState.restartHintText.setCharacterSize(20);
        uiState.restartHintText.setFillColor(sf::Color::Green);
        uiState.restartHintText.setString("Press SPACE to restart");
        uiState.restartHintText.setOrigin(GetTextOrigin(uiState.restartHintText, { 0.5f, 0.f }));

        uiState.startHintText.setFont(font);
        uiState.startHintText.setCharacterSize(24);
        uiState.startHintText.setFillColor(sf::Color::White);
        uiState.startHintText.setString("Press 1-5 to choose mode");
        uiState.startHintText.setOrigin(GetTextOrigin(uiState.startHintText, { 0.5f, 0.5f }));

        uiState.leaderboardLines.clear();
    }

    void UpdateUI(UIState& uiState, const GameState& gameState,
        const std::vector<std::string>& leaderboardLines, float timeDelta)
    {
        (void)timeDelta;
        uiState.scoreText.setString("Score: " + std::to_string(gameState.numEatenApples));
        uiState.bestScoreText.setString("Best: " + std::to_string(gameState.bestScore));
        uiState.isGameOverTextVisible = gameState.isGameOver;

        if (gameState.isGameOver)
        {
            uiState.restartHintText.setString(gameState.restartAfterWall
                ? "Restarting soon | SPACE to skip" : "Press SPACE to restart");
            uiState.restartHintText.setOrigin(GetTextOrigin(uiState.restartHintText, { 0.5f, 0.f }));
            uiState.leaderboardLines.resize(leaderboardLines.size());
            for (std::size_t i = 0; i < leaderboardLines.size(); ++i)
            {
                uiState.leaderboardLines[i].setFont(gameState.font);
                uiState.leaderboardLines[i].setCharacterSize(20);
                uiState.leaderboardLines[i].setFillColor(sf::Color::White);
                uiState.leaderboardLines[i].setString(leaderboardLines[i]);
            }
        }
    }

    void DrawUI(UIState& uiState, sf::RenderWindow& window)
    {
        uiState.scoreText.setPosition(10.f, 10.f);
        window.draw(uiState.scoreText);
        uiState.bestScoreText.setPosition(10.f, 40.f);
        window.draw(uiState.bestScoreText);
        uiState.inputHintText.setPosition(window.getSize().x - 10.f, 10.f);
        window.draw(uiState.inputHintText);

        if (uiState.isGameOverTextVisible)
        {
            uiState.gameOverText.setPosition(
                window.getSize().x / 2.f, window.getSize().y / 2.f - 50.f);
            window.draw(uiState.gameOverText);
            uiState.restartHintText.setPosition(
                window.getSize().x / 2.f, window.getSize().y / 2.f + 50.f);
            window.draw(uiState.restartHintText);

            const float startY = window.getSize().y / 2.f + 100.f;
            for (std::size_t i = 0; i < uiState.leaderboardLines.size(); ++i)
            {
                uiState.leaderboardLines[i].setPosition(
                    window.getSize().x / 2.f - 200.f,
                    startY + static_cast<float>(i) * 24.f);
                window.draw(uiState.leaderboardLines[i]);
            }
        }
    }
}
