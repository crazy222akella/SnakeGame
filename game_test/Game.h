#pragma once
#include <SFML/Graphics.hpp>
#include "Snake.h"
#include "Food.h"
enum class GameState {
	Playing,
	GameOver
};
class Game {
public:
	Game();
	void run();
	static constexpr int gridSize = 20;
	

private:
	GameState state = GameState::Playing;
	void update();
	void render();
	void processEvents();
	void centerText(sf::Text& Text);
	void restart();

private:
	sf::Font font;
	sf::Text GameOverText;
	int cellSize;
	sf::RenderWindow window;
	Snake snake;
	Food food;
	sf::Texture texture;

	sf::Clock moveClock;
	sf::Time moveDelay = sf::microseconds(90000);
};