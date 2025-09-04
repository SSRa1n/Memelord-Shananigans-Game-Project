#include "Enemygroove.h"

void Groove::initVariables()
{
	this->hpmax = 6;
	this->hp = this->hpmax;
	this->damage = 3;
	this->points = this->hpmax;
	this->ultregen = this->hpmax * 10;
}

Groove::Groove(float pos_x, float pos_y, float dir_x, float dir_y, float movement_speed)
{
	this->initVariables();

	//Load texture from file
	if (!this->groovetex.loadFromFile("FinalGame-Texture/Texture-Groove-Spritesheet.png"))
	{
		std::cout << "ERROR::PLAYER::INITTEXTURE::Enemy Groove Texture File not found" << "\n"; //If shit goes wrong, output eror
	}
	this->groove.setTexture(this->groovetex); //Set bullet textures
	groovesheet = sf::IntRect(0, 0, 35, 42); //Set spritesheet initial animation
	this->groove.setTextureRect(groovesheet); //Set texture to frame 1
	this->groove.scale(3.f, 3.f); //Resize the bullet(Size Multiplier x, y)

	this->groove.setPosition(pos_x, pos_y);
	this->direction.x = dir_x;
	this->direction.y = dir_y;
	this->movementSpeed = movement_speed;
}

Groove::Groove()
{
}

Groove::~Groove()
{

}

const sf::FloatRect Groove::getBounds() const
{
	return this->groove.getGlobalBounds();
}

const int& Groove::getPoints() const
{
	return this->points;
}

const int& Groove::getDMG() const
{
	return this->damage;
}

const int& Groove::getHp() const
{
	return this->hp;
}

const int& Groove::getregen() const
{
	return this->ultregen;
}

void Groove::loseHP(const int value)
{
	this->hp -= value;
	if (this->hp < 0)
		this->hp = 0;
	groovesheet.left = 70;
	this->groove.setTextureRect(groovesheet);
}

//Functions
void Groove::update()
{
	//Doge Movements
	this->groove.move(this->movementSpeed * this->direction);

	//Animations
	if (grooveclock.getElapsedTime().asSeconds() >= 0.25f)
	{
		if (groovesheet.left >= 35)
		{
			groovesheet.left = 0;
			this->groove.setTextureRect(groovesheet); //Back to frame 1
			grooveclock.restart();
		}
		else
		{
			groovesheet.left += 35;
			this->groove.setTextureRect(groovesheet); //Set texture to frame 2
			grooveclock.restart();
		}
	}
}

void Groove::render(sf::RenderTarget* target)
{
	target->draw(this->groove);
}
