#pragma once
#include <SFML/Graphics.hpp>

class Food {
public:
	Food(int gridWidth, int gridHeight);

	void spawn();
	void draw(sf::RenderWindow& window, int cellSize) const;


	sf::Vector2i getPosition();
	
private:
	sf::Vector2i Position;
	int GridWidth = 20;
	int GridHeight = 20;

};