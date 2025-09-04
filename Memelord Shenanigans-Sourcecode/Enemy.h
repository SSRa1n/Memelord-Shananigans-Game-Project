#ifndef ENEMY_H
#define ENEMY_H

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <SFML/System.hpp>
#include <SFML/Window.hpp>
#include <SFML/Network.hpp>
#include <iostream>

class Enemy
{
private:
	sf::Sprite doge;
	sf::Texture dogetex;
	sf::IntRect dogesheet;

	int hp;
	int hpmax;
	int damage;
	int points;
	int ultregen;

	sf::Vector2f direction;
	float movementSpeed; //Doge speed

	void initVariables();

	sf::Clock dogeclock;

public:
	Enemy();
	Enemy(float pos_x, float pos_y, float dir_x, float dir_y, float movement_speed);
	virtual ~Enemy();

	//Accessor
	const sf::FloatRect getBounds() const;
	const int& getPoints() const;
	const int& getDMG() const;
	const int& getHp() const;
	const int& getregen() const;

	//Modifiers
	void loseHP(const int value);

	//Functions
	void update();
	void render(sf::RenderTarget* target);
};

#endif //!ENEMY_H