#include "Sisyphus.h"

void Sisyphus::initVariables()
{
	this->hpmax = 16;
	this->hp = this->hpmax;
	this->damage = 8;
	this->points = this->hpmax;
	this->ultregen = this->hpmax * 10;
}

Sisyphus::Sisyphus(float pos_x, float pos_y, float dir_x, float dir_y, float movement_speed)
{
	this->initVariables();

	//Load texture from file
	if (!this->sisyphustex.loadFromFile("FinalGame-Texture/Texture-Sisyphus-Spritesheet.png"))
	{
		std::cout << "ERROR::PLAYER::INITTEXTURE::Enemy Sisyphus Texture File not found" << "\n"; //If shit goes wrong, output eror
	}
	this->sisyphus.setTexture(this->sisyphustex); //Set bullet textures
	sisyphussheet = sf::IntRect(0, 0, 59, 35); //Set spritesheet initial animation
	this->sisyphus.setTextureRect(sisyphussheet); //Set texture to frame 1
	this->sisyphus.scale(5.f, 5.f); //Resize the bullet(Size Multiplier x, y)

	this->sisyphus.setPosition(pos_x, pos_y);
	this->direction.x = dir_x;
	this->direction.y = dir_y;
	this->movementSpeed = movement_speed;
}

Sisyphus::Sisyphus()
{
}

Sisyphus::~Sisyphus()
{

}

const sf::FloatRect Sisyphus::getBounds() const
{
	return this->sisyphus.getGlobalBounds();
}

const int& Sisyphus::getPoints() const
{
	return this->points;
}

const int& Sisyphus::getDMG() const
{
	return this->damage;
}

const int& Sisyphus::getHp() const
{
	return this->hp;
}

const int& Sisyphus::getregen() const
{
	return this->ultregen;
}

void Sisyphus::loseHP(const int value)
{
	this->hp -= value;
	if (this->hp < 0)
		this->hp = 0;
	sisyphussheet.left = 118;
	this->sisyphus.setTextureRect(sisyphussheet);
}

//Functions
void Sisyphus::update()
{
	//Doge Movements
	this->sisyphus.move(this->movementSpeed * this->direction);

	//Animations
	if (sisyphusclock.getElapsedTime().asSeconds() >= 0.5f)
	{
		if (sisyphussheet.left >= 59)
		{
			sisyphussheet.left = 0;
			this->sisyphus.setTextureRect(sisyphussheet); //Back to frame 1
			sisyphusclock.restart();
		}
		else
		{
			sisyphussheet.left += 59;
			this->sisyphus.setTextureRect(sisyphussheet); //Set texture to frame 2
			sisyphusclock.restart();
		}
	}
}

void Sisyphus::render(sf::RenderTarget* target)
{
	target->draw(this->sisyphus);
}
