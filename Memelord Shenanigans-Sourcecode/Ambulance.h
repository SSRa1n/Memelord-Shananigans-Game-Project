#ifndef HEAL_H
#define HEAL_H

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <SFML/System.hpp>
#include <SFML/Window.hpp>
#include <SFML/Network.hpp>
#include <iostream>

class Ambulance
{
private:
	sf::Sprite ambu;
	sf::Texture ambutex;
	sf::IntRect ambusheet;

	int heal;

	sf::Vector2f direction;
	float movementSpeed; //Cat speed

	void initVariables();

	sf::Clock ambuclock;

public:
	Ambulance();
	Ambulance(float pos_x, float pos_y, float dir_x, float dir_y, float movement_speed);
	virtual ~Ambulance();

	//Accessor
	const sf::FloatRect getBounds() const;
	const int& getHeal() const;

	//Modifiers
	void loseHP(const int value);

	//Functions
	void update();
	void render(sf::RenderTarget* target);
};

#endif //!HEAL_H