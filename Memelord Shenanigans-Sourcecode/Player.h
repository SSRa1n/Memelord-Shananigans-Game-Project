#pragma once

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <SFML/System.hpp>
#include <SFML/Window.hpp>
#include <SFML/Network.hpp>
#include <iostream>


class Player
{
private:
	sf::Sprite sprite;
	sf::Texture texture;
	sf::IntRect spritesheet;

	float movementSpeed; //Player Speed

	float attackCooldown;
	float attackCooldownMax;
	float UltCooldown;
	float UltCooldownMax;

	int dmg;
	int hp;
	int hpMax;

	//Private Functions
	void initVariables();
	void initTexture();
	void initSprite();
	
	sf::Clock playerclock; //for animations

public:
	Player();
	virtual ~Player();

	//Access player position for bullets
	const sf::Vector2f& getPos() const;
	const sf::FloatRect getBounds() const;

	//Accessor
	const int& getDMG() const;
	const int& getHp() const;
	const int& getHpMax() const;
	const int& getUltCD() const;
	const int& getUltCDMax() const;

	//Modifiers
	void setPosition(const float x, const float y);
	void setHP(const int hp);
	void loseHP(const int value);
	void heal(const int value);
	void UltRegen(const int value);

	//Functions
	void move(const float dirX, const float dirY); //Player Movement
	bool canAttack();
	bool canUlt();

	void updateAttack();
	void updateUlt();
	void update();
	void render(sf::RenderTarget& target);
};

