#include "Food.h"
#include <random>

Food::Food(int gridWidth, int gridHeight) {
	this->GridHeight = gridHeight;
	this->GridWidth = gridWidth;
	spawn();
}

void Food::spawn() {
	static std::random_device rd;
	static std::mt19937 gen(rd());
	
	std::uniform_int_distribution<> distX(0, GridWidth - 1);
	std::uniform_int_distribution<> distY(0, GridHeight - 1);

	Position.x = distX(gen);
	Position.y = distY(gen);
}	

void Food::draw(sf::RenderWindow& window, int cellSize) const {
	sf::RectangleShape rect;
	rect.setFillColor(sf::Color::Red);
	rect.setPosition(sf::Vector2f(Position.x * cellSize, Position.y * cellSize));
	rect.setSize(sf::Vector2f(cellSize, cellSize));
	window.draw(rect);
}

sf::Vector2i Food::getPosition() {
	return Position;
}
