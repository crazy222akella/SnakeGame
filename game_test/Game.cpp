#include "Game.h"
#include <optional>
#include "Food.h"

Game::Game()
	: window(sf::VideoMode({ 1600, 800 }), "Snake"),
	food(gridSize, gridSize),
	font("assets/fonts/arial.ttf"),
	GameOverText(
		font,
		sf::String("GAME OVER\nPress ENTER to restart"),
		60
	){
	window.setFramerateLimit(60);

	cellSize = std::min(
		window.getSize().x / gridSize,
		window.getSize().y / gridSize
	);

	GameOverText.setFillColor(sf::Color::Red);
	centerText(GameOverText);
	
	//if (!texture.loadFromFile("image.png", false, sf::IntRect({ 0, 0 }, { 1600, 800 })))
	//{
	//	printf("%s", "error load texture");
	//}
}

void Game::run() {
	while (window.isOpen()){
		processEvents();
		update();
		render();
	}
}

void Game::update() {
	if (state != GameState::Playing) {
		return;
	}
	// логика змейки
	if (moveClock.getElapsedTime() >= moveDelay) {
		snake.move();
		// Проверка на еду
		if (snake.getHeadPosition() == food.getPosition()) {
			snake.grow();
			food.spawn();
		}
		if (snake.Bite_yourself() || snake.hitWall(cellSize)) {
			state = GameState::GameOver;
		}
		moveClock.restart();
	}
}
void Game::render() {
	window.clear(sf::Color::Black);
	sf::Sprite sprite(texture);
	window.draw(sprite);
	snake.draw(window, cellSize);
	
	if (state == GameState::GameOver) {
		window.draw(GameOverText);
	}

	food.draw(window, cellSize);
	
	
	window.display();
}
void Game::processEvents() {
	while (const std::optional event = window.pollEvent()) {
		if (event->is<sf::Event::Closed>()) {
			window.close();
		}
		if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {	
			if (state == GameState::GameOver && key->code == sf::Keyboard::Key::Enter) {
				restart();
				return;
			}
			if (state != GameState::Playing) {
				return;
			}
			switch (key->code) {
			case sf::Keyboard::Key::Up:
				snake.setDirection(Direction::Up);
				break;
			case sf::Keyboard::Key::Left:
				snake.setDirection(Direction::Left);
				break;
			case sf::Keyboard::Key::Down:
				snake.setDirection(Direction::Down);
				break;
			case sf::Keyboard::Key::Right:
				snake.setDirection(Direction::Right);
				break;
			default:
				break;
			}
			
		}
	}
}

void Game::centerText(sf::Text& text) {
	auto bounds = text.getLocalBounds();
	text.setOrigin({
		bounds.size.x / 2.f,
		bounds.size.y / 2.f
	});
	text.setPosition(
		{ window.getSize().x / 2.f,
		window.getSize().y / 2.f }
	);
}

void Game::restart() {
	snake.reset();
	food.spawn();
	state = GameState::Playing;
	moveClock.restart();
}