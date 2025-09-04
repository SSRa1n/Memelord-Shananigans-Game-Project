#ifndef ULTIMATE_H
#define ULTIMATE_H

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <SFML/System.hpp>
#include <SFML/Window.hpp>
#include <SFML/Network.hpp>
#include <iostream>

class Ultimate
{
private:
	sf::Sprite shape;
	sf::Texture texture;

	sf::Vector2f direction;
	float movementSpeed; //Bullet speed

public:
	Ultimate();
	Ultimate(float pos_x, float pos_y, float dir_x, float dir_y, float movement_speed);
	virtual ~Ultimate();

	//Access player's position to put match the bullet's position with the player's position
	const sf::FloatRect getBounds() const;

	void update();
	void render(sf::RenderTarget* target);
};

#endif // !ULTIMATE_H