#include "Amogus.h"

void Amogus::initVariables()
{
	this->hpmax = 10;
	this->hp = this->hpmax;
	this->damage = 5; //Default 2
	this->points = this->hpmax;
	this->ultregen = this->hpmax * 10;
}

Amogus::Amogus(float pos_x, float pos_y, float dir_x, float dir_y, float movement_speed)
{
	this->initVariables();

	//Load texture from file
	if (!this->amogustex.loadFromFile("FinalGame-Texture/Texture-Amogus-Spritesheet.png"))
	{
		std::cout << "ERROR::PLAYER::INITTEXTURE::Enemy Amogus Texture File not found" << "\n"; //If shit goes wrong, output eror
	}
	this->amogus.setTexture(this->amogustex); //Set bullet textures
	amogussheet = sf::IntRect(0, 0, 64, 54); //Set spritesheet initial animation
	this->amogus.setTextureRect(amogussheet); //Set texture to frame 1
	this->amogus.scale(2.f, 2.f); //Resize the bullet(Size Multiplier x, y)

	this->amogus.setPosition(pos_x, pos_y);
	this->direction.x = dir_x;
	this->direction.y = dir_y;
	this->movementSpeed = movement_speed;
}

Amogus::Amogus()
{
}

Amogus::~Amogus()
{

}

const sf::FloatRect Amogus::getBounds() const
{
	return this->amogus.getGlobalBounds();
}

const int& Amogus::getPoints() const
{
	return this->points;
}

const int& Amogus::getDMG() const
{
	return this->damage;
}

const int& Amogus::getHp() const
{
	return this->hp;
}

const int& Amogus::getregen() const
{
	return this->ultregen;
}

void Amogus::loseHP(const int value)
{
	this->hp -= value;
	if (this->hp < 0)
		this->hp = 0;
	amogussheet.left = 384;
	this->amogus.setTextureRect(amogussheet);
}

//Functions
void Amogus::update()
{
	//Doge Movements
	this->amogus.move(this->movementSpeed * this->direction);

	//Animations
	if (amogusclock.getElapsedTime().asSeconds() >= 0.15f)
	{
		if (amogussheet.left >= 320)
		{
			amogussheet.left = 0;
			this->amogus.setTextureRect(amogussheet); //Back to frame 1
			amogusclock.restart();
		}
		else
		{
			amogussheet.left += 64;
			this->amogus.setTextureRect(amogussheet); //Set texture to frame 2
			amogusclock.restart();
		}
	}
}

void Amogus::render(sf::RenderTarget* target)
{
	target->draw(this->amogus);
}
