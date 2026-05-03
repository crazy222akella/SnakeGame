#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
enum class Direction
{
    Up,
    Down,
    Left,
    Right
};

class Snake {
public:    
    Snake();
    void move();
    void setDirection(Direction newdirection);
    void draw(sf::RenderWindow& window, int size_cell);
    void grow();
    sf::Vector2i getHeadPosition() const;
    sf::Vector2i getBackPosition() const;
    bool Bite_yourself();
    bool hitWall(int gridSize) const;
    void reset();

private:
    std::vector<sf::Vector2i> body;
    Direction direction;
};