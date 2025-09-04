#include "Bossrick.h"

void Bossrick::initVariables()
{
	this->hpmax = 80;
	this->hp = this->hpmax;
	this->damage = 80; //Default 2
	this->points = this->hpmax;
	this->ultregen = this->hpmax * 10;
}

Bossrick::Bossrick(float pos_x, float pos_y, float dir_x, float dir_y, float movement_speed)
{
	this->initVariables();

	if (!this->bossindicatortex.loadFromFile("FinalGame-Texture/Texture-Rick-Indicator.png"))
	{
		std::cout << "ERROR::PLAYER::INITTEXTURE::Enemy Rick Indicator Texture File not found" << "\n"; //If shit goes wrong, output eror
	}
	this->bossindicator.setTexture(this->bossindicatortex);
	this->bossindicator.setPosition(1600, 150);
	this->bossindicator.scale(3.f, 3.f);

	//Load texture from file
	if (!this->ricktex.loadFromFile("FinalGame-Texture/Texture-Rick-Spritesheet.png"))
	{
		std::cout << "ERROR::PLAYER::INITTEXTURE::Enemy Rick Texture File not found" << "\n"; //If shit goes wrong, output eror
	}
	this->rick.setTexture(this->ricktex); //Set bullet textures
	ricksheet = sf::IntRect(0, 0, 24, 52); //Set spritesheet initial animation
	this->rick.setTextureRect(ricksheet); //Set texture to frame 1
	this->rick.scale(10.f, 10.f); //Resize the bullet(Size Multiplier x, y)

	this->rick.setPosition(pos_x, pos_y);
	this->direction.x = dir_x;
	this->direction.y = dir_y;
	this->movementSpeed = movement_speed;
}

Bossrick::Bossrick()
{
}

Bossrick::~Bossrick()
{
}

const sf::FloatRect Bossrick::getBounds() const
{
	return this->rick.getGlobalBounds();
}

const int& Bossrick::getPoints() const
{
	return this->points;
}

const int& Bossrick::getDMG() const
{
	return this->damage;
}

const int& Bossrick::getHp() const
{
	return this->hp;
}

const int& Bossrick::getregen() const
{
	return this->ultregen;
}

void Bossrick::loseHP(const int value)
{
	this->hp -= value;
	if (this->hp < 0)
		this->hp = 0;
	ricksheet.left = 96;
	this->rick.setTextureRect(ricksheet);
}

//Functions
void Bossrick::update()
{
	//Rick Movements
	this->rick.move(this->movementSpeed * this->direction);

	this->bossindicator.move(5.f * this->direction);

	//Animations
	if (rickclock.getElapsedTime().asSeconds() >= 0.15f)
	{
		if (ricksheet.left >= 72)
		{
			ricksheet.left = 0;
			this->rick.setTextureRect(ricksheet); //Back to frame 1
			rickclock.restart();
		}
		else
		{
			ricksheet.left += 24;
			this->rick.setTextureRect(ricksheet); //Set texture to frame 2
			rickclock.restart();
		}
	}
}

void Bossrick::render(sf::RenderTarget* target)
{
	target->draw(this->rick);
	target->draw(this->bossindicator);
}
