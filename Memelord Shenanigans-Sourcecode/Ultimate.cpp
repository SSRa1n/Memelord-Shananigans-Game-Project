#include "Ultimate.h"

Ultimate::Ultimate()
{

}


Ultimate::Ultimate(float pos_x, float pos_y, float dir_x, float dir_y, float movement_speed)
{
	//Load texture from file
	if (!this->texture.loadFromFile("FinalGame-Texture/Texture-Ult.png"))
	{
		std::cout << "ERROR::PLAYER::INITTEXTURE::Texture File not found" << "\n"; //If shit goes wrong, output eror
	}
	this->shape.setTexture(this->texture); //Set ultimate textures
	this->shape.scale(4.f, 8.f); //Resize the ultimate(Size Multiplier x, y)

	this->shape.setPosition(pos_x, pos_y);
	this->direction.x = dir_x;
	this->direction.y = dir_y;
	this->movementSpeed = movement_speed;
}

Ultimate::~Ultimate()
{

}

const sf::FloatRect Ultimate::getBounds() const
{
	return this->shape.getGlobalBounds();
}

void Ultimate::update()
{
	//Bullet Movements
	this->shape.move(this->movementSpeed * this->direction);
}

void Ultimate::render(sf::RenderTarget* target)
{
	target->draw(this->shape);
}
