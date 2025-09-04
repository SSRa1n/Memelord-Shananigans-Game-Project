#include "Ambulance.h"

void Ambulance::initVariables()
{
	this->heal = 25;
}

Ambulance::Ambulance(float pos_x, float pos_y, float dir_x, float dir_y, float movement_speed)
{
	this->initVariables();

	//Load texture from file
	if (!this->ambutex.loadFromFile("FinalGame-Texture/Texture-Heal-Spritesheet.png"))
	{
		std::cout << "ERROR::PLAYER::INITTEXTURE::Healer Texture File not found" << "\n"; //If shit goes wrong, output eror
	}
	this->ambu.setTexture(this->ambutex); //Set bullet textures
	ambusheet = sf::IntRect(0, 0, 16, 12); //Set spritesheet initial animation
	this->ambu.setTextureRect(ambusheet); //Set texture to frame 1
	this->ambu.scale(5.f, 5.f); //Resize the bullet(Size Multiplier x, y)

	this->ambu.setPosition(pos_x, pos_y);
	this->direction.x = dir_x;
	this->direction.y = dir_y;
	this->movementSpeed = movement_speed;
}

Ambulance::Ambulance()
{
}

Ambulance::~Ambulance()
{

}

const sf::FloatRect Ambulance::getBounds() const
{
	return this->ambu.getGlobalBounds();
}

const int& Ambulance::getHeal() const
{
	return this->heal;
}

//Functions
void Ambulance::update()
{
	//Doge Movements
	this->ambu.move(this->movementSpeed * this->direction);

	//Animations
	if (ambuclock.getElapsedTime().asSeconds() >= 0.25f)
	{
		if (ambusheet.left >= 16)
		{
			ambusheet.left = 0;
			this->ambu.setTextureRect(ambusheet); //Back to frame 1
			ambuclock.restart();
		}
		else
		{
			ambusheet.left += 16;
			this->ambu.setTextureRect(ambusheet); //Set texture to frame 2
			ambuclock.restart();
		}
	}
}

void Ambulance::render(sf::RenderTarget* target)
{
	target->draw(this->ambu);
}
