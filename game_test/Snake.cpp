#include "Snake.h"

Snake::Snake() {
	direction = Direction::Right;
	body.push_back({ 10,10 });
	body.push_back({ 9,10 });
	body.push_back({ 8,10 });
}
void Snake::move() {
	sf::Vector2i newHead = body.front();
	switch (direction)
	{
	case Direction::Up:
		newHead.y -= 1;
		break;
	case Direction::Down:
		newHead.y += 1;
		break;
	case Direction::Left:
		newHead.x -= 1;
		break;
	case Direction::Right:
		newHead.x += 1;
		break;
	default:
		break;
	}
	body.insert(body.begin(), newHead);
	body.pop_back();
}
void Snake::setDirection(Direction newdirection) {
	if ((direction == Direction::Left && newdirection == Direction::Right) ||
		(direction == Direction::Right && newdirection == Direction::Left) ||
		(direction == Direction::Up && newdirection == Direction::Down) ||
		(direction == Direction::Down && newdirection == Direction::Up)) {
		return;
	}

	direction = newdirection;
}
void Snake::draw(sf::RenderWindow& window, int size_cell)
{
	sf::RectangleShape rect;
	rect.setSize(sf::Vector2f(size_cell, size_cell));
	rect.setFillColor(sf::Color::Green);

	for (const auto& segment : body)
	{
		rect.setPosition(sf::Vector2f(
			static_cast<float>(segment.x * size_cell),
			static_cast<float>(segment.y * size_cell)
		));

		window.draw(rect);
	}
}

void Snake::grow() {
	body.push_back(body.back());
}

sf::Vector2i Snake::getHeadPosition() const {
	return body.front();
}
sf::Vector2i Snake::getBackPosition() const {
	return body.back();
}
bool Snake::Bite_yourself() {
	for (int i = 1; i < body.size(); i++) {
		if (body.front() == body[i]) {
			return true;
		}
	}
	return false;
}
bool Snake::hitWall(int gridSize) const {
	auto head = body.front();
	//printf("x = %i  y = %i\n",head.x, head.y);
	return head.x < 0 || head.y < 0 ||
		head.x >= gridSize || head.y >= gridSize;
}

void Snake::reset() {
	direction = Direction::Right;
	body.clear();
	body.push_back({ 10,10 });
	body.push_back({ 9,10 });
	body.push_back({ 8,10 });
}