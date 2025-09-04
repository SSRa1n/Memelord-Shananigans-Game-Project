#include "Enemyplane.h"

void Enemyplane::initVariables()
{
	this->hpmax = 4;
	this->hp = this->hpmax;
	this->damage = 40;
	this->points = this->hpmax;
	this->ultregen = this->hpmax * 10;
}

Enemyplane::Enemyplane(float pos_x, float pos_y, float dir_x, float dir_y, float movement_speed)
{
	this->initVariables();

	//Load texture from file
	if (!this->planetex.loadFromFile("FinalGame-Texture/Texture-Plane.png"))
	{
		std::cout << "ERROR::PLAYER::INITTEXTURE::Enemy Plane Texture File not found" << "\n"; //If shit goes wrong, output eror
	}
	this->plane.setTexture(this->planetex); //Set bullet textures
	this->plane.scale(3.f, 3.f); //Resize the bullet(Size Multiplier x, y)

	this->plane.setPosition(pos_x, pos_y);
	this->direction.x = dir_x;
	this->direction.y = dir_y;
	this->movementSpeed = movement_speed;

	this->planeindicator.setSize(sf::Vector2f(1600.f, 72.f));
	this->planeindicator.setFillColor(sf::Color(0, 255, 0, 75));
	if (pos_y <= 362)
	{
		this->planeindicator.setPosition(sf::Vector2f(0.f, 362));
	}
	else
	{
		this->planeindicator.setPosition(sf::Vector2f(0.f, pos_y));
	}
}

Enemyplane::Enemyplane()
{
}

Enemyplane::~Enemyplane()
{

}

const sf::FloatRect Enemyplane::getBounds() const
{
	return this->plane.getGlobalBounds();
}

const int& Enemyplane::getPoints() const
{
	return this->points;
}

const int& Enemyplane::getDMG() const
{
	return this->damage;
}

const int& Enemyplane::getHp() const
{
	return this->hp;
}

const int& Enemyplane::getregen() const
{
	return this->ultregen;
}

void Enemyplane::loseHP(const int value)
{

}

//Functions
void Enemyplane::update()
{
	if (this->plane.getPosition().x > 1600)
	{
		this->planeindicator.setFillColor(sf::Color(255 - (((this->plane.getPosition().x - 1600) / 8000) * 255), (((this->plane.getPosition().x - 1600) / 8000) * 255), 0, 75));
	}
	if (this->plane.getPosition().x == 1600)
	{
		this->planeindicator.setFillColor(sf::Color::Transparent);
	}
	//Plane Movements
	this->plane.move(this->movementSpeed * this->direction);
}

void Enemyplane::render(sf::RenderTarget* target)
{
	target->draw(this->planeindicator);
	target->draw(this->plane);
}
