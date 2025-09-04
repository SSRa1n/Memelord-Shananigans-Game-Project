#include "Player.h"

void Player::initVariables()
{
	this->movementSpeed = 2.5f; //Player movement speed

	this->attackCooldownMax = 10.f; //Bullet CD
	this->attackCooldown = this->attackCooldownMax;

	this->UltCooldownMax = 2000.f; // Ult CD
	this->UltCooldown = this->UltCooldownMax;

	this->dmg = 1;
	this->hpMax = 100;
	this->hp = this->hpMax;
}

void Player::initTexture()
{
	//Load texture from file
	if (!this->texture.loadFromFile("FinalGame-Texture/Texture-Player-Spritesheet.png"))
	{
		std::cout << "ERROR::PLAYER::INITTEXTURE::Texture File not found" << "\n"; //If shit goes wrong, output eror
	}
}

void Player::initSprite()
{
	this->sprite.setTexture(this->texture); //Set texture to sprite

	spritesheet = sf::IntRect(0, 0, 26, 28); //Set spritesheet initial animation

	this->sprite.setTextureRect(spritesheet); //Set texture to frame 1

	this->sprite.scale(5.f, 5.f); //Resize the sprite(Size Multiplier x, y)
}

Player::Player()
{
	this->initVariables();
	this->initTexture();
	this->initSprite();
}

Player::~Player()
{

}

const sf::Vector2f& Player::getPos() const
{
	return this->sprite.getPosition();
}

const sf::FloatRect Player::getBounds() const
{
	return this->sprite.getGlobalBounds();
}

const int& Player::getDMG() const
{
	return this->dmg;
}

const int& Player::getHp() const
{
	return this->hp;
}

const int& Player::getHpMax() const
{
	return this->hpMax;
}

const int& Player::getUltCD() const
{
	return this->UltCooldown;
}

const int& Player::getUltCDMax() const
{
	return this->UltCooldownMax;
}

void Player::setPosition(const float x, const float y)
{
	this->sprite.setPosition(x, y);
}

void Player::setHP(const int hp)
{
	this->hp = hp;
}

void Player::loseHP(const int value)
{
	this->hp -= value;
	if (this->hp < 0)
		this->hp = 0;
	spritesheet.left = 52;
	this->sprite.setTextureRect(spritesheet);
}

void Player::heal(const int value)
{
	this->hp += value;
	if (this->hp > 100)
		this->hp = 100;
}

void Player::UltRegen(const int value)
{
	this->UltCooldown += value;
	if (this->UltCooldown > this->UltCooldownMax)
		this->UltCooldown = this->UltCooldownMax;
}

void Player::move(const float dirX, const float dirY) //Player Movements
{
	this->sprite.move(this->movementSpeed * dirX, this->movementSpeed * dirY); //Control Directions
}

bool Player::canAttack()
{
	if (this->attackCooldown >= this->attackCooldownMax)
	{
		this->attackCooldown = 0.f;
		return true;
	}

	return false;
}

bool Player::canUlt()
{
	if (this->UltCooldown >= this->UltCooldownMax)
	{
		this->UltCooldown = 0.f;
		return true;
	}

	return false;
}

void Player::updateAttack()
{
	if (this->attackCooldown < this->attackCooldownMax)
		this->attackCooldown += 0.5f; //decrease CD counter
}

void Player::updateUlt()
{
	if (this->UltCooldown < this->UltCooldownMax)
		this->UltCooldown += 0.5f; //decrease ult CD counter
}

//Functions
void Player::update()
{
	this->updateAttack();

	this->updateUlt();
	
	//Animations
	if (playerclock.getElapsedTime().asSeconds() >= 0.25f)
	{
		if (spritesheet.left >= 26)
		{
			spritesheet.left = 0;
			this->sprite.setTextureRect(spritesheet); //Back to frame 1
			playerclock.restart();
		}
		else
		{
			spritesheet.left += 26;
			this->sprite.setTextureRect(spritesheet); //Set texture to frame 2
			playerclock.restart();
		}
	}
	
}

void Player::render(sf::RenderTarget& target)
{
	target.draw(this->sprite);
}
