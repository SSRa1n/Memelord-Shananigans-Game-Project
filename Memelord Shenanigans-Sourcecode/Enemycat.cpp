#include "Enemycat.h"

void Enemycat::initVariables()
{
	this->hpmax = 8;
	this->hp = this->hpmax;
	this->damage = 4; //Default 4
	this->points = this->hpmax;
	this->ultregen = this->hpmax * 10;
}

Enemycat::Enemycat(float pos_x, float pos_y, float dir_x, float dir_y, float movement_speed)
{
	this->initVariables();

	//Load texture from file
	if (!this->cattex.loadFromFile("FinalGame-Texture/Texture-Cat-Spritesheet.png"))
	{
		std::cout << "ERROR::PLAYER::INITTEXTURE::Enemy Cat Texture File not found" << "\n"; //If shit goes wrong, output eror
	}
	this->cat.setTexture(this->cattex); //Set bullet textures
	catsheet = sf::IntRect(0, 0, 142, 211); //Set spritesheet initial animation
	this->cat.setTextureRect(catsheet); //Set texture to frame 1
	this->cat.scale(.625f, .625f); //Resize the bullet(Size Multiplier x, y)

	this->cat.setPosition(pos_x, pos_y);
	this->direction.x = dir_x;
	this->direction.y = dir_y;
	this->movementSpeed = movement_speed;
}

Enemycat::Enemycat()
{
}

Enemycat::~Enemycat()
{

}

const sf::FloatRect Enemycat::getBounds() const
{
	return this->cat.getGlobalBounds();
}

const int& Enemycat::getPoints() const
{
	return this->points;
}

const int& Enemycat::getDMG() const
{
	return this->damage;
}

const int& Enemycat::getHp() const
{
	return this->hp;
}

const int& Enemycat::getregen() const
{
	return this->ultregen;
}

void Enemycat::loseHP(const int value)
{
	this->hp -= value;
	if (this->hp < 0)
		this->hp = 0;
	catsheet.left = 288;
	this->cat.setTextureRect(catsheet);
}

//Functions
void Enemycat::update()
{
	//Doge Movements
	this->cat.move(this->movementSpeed * this->direction);

	//Animations
	if (catclock.getElapsedTime().asSeconds() >= 0.25f)
	{
		if (catsheet.left >= 142)
		{
			catsheet.left = 0;
			this->cat.setTextureRect(catsheet); //Back to frame 1
			catclock.restart();
		}
		else
		{
			catsheet.left += 142;
			this->cat.setTextureRect(catsheet); //Set texture to frame 2
			catclock.restart();
		}
	}
}

void Enemycat::render(sf::RenderTarget* target)
{
	target->draw(this->cat);
}
