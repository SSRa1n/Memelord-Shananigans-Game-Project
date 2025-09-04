#include "Mainmenu.h"

Mainmenu::Mainmenu(sf::RenderWindow& window) : window(window)
{
	this->init();
}

Mainmenu::~Mainmenu()
{

}

void Mainmenu::init()
{
	if (!this->menutex.loadFromFile("FinalGame-Texture/Main menu/Mainmenu-spritesheet.png"))
	{
		std::cout << "Menu File not found" << "\n";
	}

	this->menu.setTexture(this->menutex); //Set texture to sprite

	menusheet = sf::IntRect(0, 0, 1600, 900); //Set spritesheet initial animation

	this->menu.setTextureRect(menusheet); //Set texture to frame 1

	this->menu.setPosition(0, 0);
}

void Mainmenu::update()
{
	if (menuclock.getElapsedTime().asSeconds() >= 0.5f)
	{
		if (menusheet.left >= 1600)
		{
			menusheet.left = 0;
			this->menu.setTextureRect(menusheet); //Back to frame 1
			menuclock.restart();
		}
		else
		{
			menusheet.left += 1600;
			this->menu.setTextureRect(menusheet); //Set texture to frame 2
			menuclock.restart();
		}
	}
}

void Mainmenu::render()
{
	window.clear();
	this->window.draw(this->menu);
	this->window.display();
}

int Mainmenu::checkButtonPressed(sf::Event& event)
{
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num1))
		return 1;
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num2))
		return 2;
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num3))
		return 3;
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num4))
		return 4;
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Escape))
		return 5;
}



void Mainmenu::startGame()
{

}

void Mainmenu::showTutorial()
{
}

void Mainmenu::showScoreboard()
{
}

void Mainmenu::showCredits()
{
}
