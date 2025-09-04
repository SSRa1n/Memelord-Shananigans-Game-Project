#ifndef BOSSRICK_H
#define BOSSRICK_H

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <SFML/System.hpp>
#include <SFML/Window.hpp>
#include <SFML/Network.hpp>
#include <iostream>

class Bossrick
{
private:
	sf::Sprite rick;
	sf::Texture ricktex;
	sf::IntRect ricksheet;

	sf::Sprite bossindicator;
	sf::Texture bossindicatortex;

	int hp;
	int hpmax;
	int damage;
	int points;
	int ultregen;

	sf::Vector2f direction;
	float movementSpeed; //Doge speed

	void initVariables();

	sf::Clock rickclock;

public:
	Bossrick();
	Bossrick(float pos_x, float pos_y, float dir_x, float dir_y, float movement_speed);
	virtual ~Bossrick();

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

#endif //!BOSSRICK_H