#ifndef ENEMY_C
#define ENEMY_C

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <SFML/System.hpp>
#include <SFML/Window.hpp>
#include <SFML/Network.hpp>
#include <iostream>

class Enemycat
{
private:
	sf::Sprite cat;
	sf::Texture cattex;
	sf::IntRect catsheet;

	int hp;
	int hpmax;
	int damage;
	int points;
	int ultregen;

	sf::Vector2f direction;
	float movementSpeed; //Cat speed

	void initVariables();

	sf::Clock catclock;

public:
	Enemycat();
	Enemycat(float pos_x, float pos_y, float dir_x, float dir_y, float movement_speed);
	virtual ~Enemycat();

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

#endif //!ENEMY_C