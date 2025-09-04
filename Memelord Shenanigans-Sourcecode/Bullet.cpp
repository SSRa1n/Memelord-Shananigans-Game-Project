#include "Bullet.h"

Bullet::Bullet()
{

}


Bullet::Bullet(float pos_x, float pos_y, float dir_x, float dir_y, float movement_speed)
{
	//Load texture from file
	if (!this->texture.loadFromFile("FinalGame-Texture/Texture-Bullet.png"))
	{
		std::cout << "ERROR::PLAYER::INITTEXTURE::Texture File not found" << "\n"; //If shit goes wrong, output eror
	}
	this->shape.setTexture(this->texture); //Set bullet textures
	this->shape.scale(.6f, .6f); //Resize the bullet(Size Multiplier x, y)

	this->shape.setPosition(pos_x, pos_y);
	this->direction.x = dir_x;
	this->direction.y = dir_y;
	this->movementSpeed = movement_speed;
}

Bullet::~Bullet()
{

}

const sf::FloatRect Bullet::getBounds() const
{
	return this->shape.getGlobalBounds();
}

void Bullet::update()
{
	//Bullet Movements
	this->shape.move(this->movementSpeed * this->direction);
}

void Bullet::render(sf::RenderTarget* target)
{
	target->draw(this->shape);
}
