#include "Game.h"
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <SFML/System.hpp>
#include <SFML/Window.hpp>
#include <SFML/Network.hpp>
#include <iostream>

//Private Functions

void Game::initWindow()
{
	this->window = new sf::RenderWindow(sf::VideoMode(1600, 900), "Memelord Shenanigans", sf::Style::Close | sf::Style::Titlebar);
	this->window->setFramerateLimit(144); //Cap FPS so the game doesn't update too fast or too slow
	this->window->setVerticalSyncEnabled(false); //Disable VSync cuz it sucks
}

void Game::initTextures()
{
	
}

void Game::initSounds() //Load sound effects
{
	//Gunshot//
	if (!gunshotBuffer.loadFromFile("FinalGame-Sound/Sound_Gunfire.wav"))
	{
		std::cout << "ERROR::PLAYER::INITSOUND::Gunshot Sound File not found" << "\n"; //If shit goes wrong, output eror
	}
	gunshot.setBuffer(gunshotBuffer);
	//Gunshot//

	//Bonk//
	if (!bonkBuffer.loadFromFile("FinalGame-Sound/Sound_Bonk.wav"))
	{
		std::cout << "ERROR::PLAYER::INITSOUND::Bonk Sound File not found" << "\n"; //If shit goes wrong, output eror
	}
	bonk.setBuffer(bonkBuffer);
	bonk.setVolume(10.f);
	//Bonk//

	//Heal//
	if (!healBuffer.loadFromFile("FinalGame-Sound/Sound_Heal.wav"))
	{
		std::cout << "ERROR::PLAYER::INITSOUND::Heal Sound File not found" << "\n"; //If shit goes wrong, output eror
	}
	heal.setBuffer(healBuffer);
	heal.setVolume(40.f);
	//Heal//

	//Ambulance Spawn//
	if (!ambuspawnBuffer.loadFromFile("FinalGame-Sound/Sound_Ambuspawn.wav"))
	{
		std::cout << "ERROR::PLAYER::INITSOUND::Ambulance Sound File not found" << "\n"; //If shit goes wrong, output eror
	}
	ambuspawn.setBuffer(ambuspawnBuffer);
	ambuspawn.setVolume(25.f);
	//Ambulance Spawn//

	//Plane Spawn//
	if (!planeBuffer.loadFromFile("FinalGame-Sound/Sound_Plane.wav"))
	{
		std::cout << "ERROR::PLAYER::INITSOUND::Plane Sound File not found" << "\n"; //If shit goes wrong, output eror
	}
	plane.setBuffer(planeBuffer);
	plane.setVolume(50.f);
	//Plane Spawn//

	//Ult//
	if (!ultBuffer.loadFromFile("FinalGame-Sound/Sound_Ult.wav"))
	{
		std::cout << "ERROR::PLAYER::INITSOUND::Ultimate Sound File not found" << "\n"; //If shit goes wrong, output eror
	}
	ult.setBuffer(ultBuffer);
	ult.setVolume(25.f);
	//Ult//

	//BGM//
	if (!bgmBuffer.loadFromFile("FinalGame-Sound/Sound_BGM.mp3"))
	{
		std::cout << "ERROR::PLAYER::INITSOUND::BGM File not found" << "\n"; //If shit goes wrong, output eror
	}
	bgm.setBuffer(bgmBuffer);
	bgm.setVolume(25.f);
	bgm.setLoop(true);
	//BGM//
}

void Game::initGUI()
{
	//Load font
	if(!this->font.loadFromFile("FinalGame-Font/MinecraftRegular-Bmg3.otf"));
		std::cout << "bruh font ded" << "\n";

	//Initialize points text
	this->pointText.setFont(this->font);
	this->pointText.setPosition(sf::Vector2f(20.f, 85.f));
	this->pointText.setCharacterSize(40);
	this->pointText.setFillColor(sf::Color::White);
	this->pointText.setOutlineThickness(2);
	this->pointText.setString("Score : ");

	//Initialize gameover screen
	darkenscreen = sf::RectangleShape(sf::Vector2f(1600, 900));
	darkenscreen.setPosition(0, 0);
	darkenscreen.setFillColor(sf::Color(0, 0, 0, 200));

	this->gameOverText.setFont(this->font);
	this->gameOverText.setCharacterSize(100);
	this->gameOverText.setFillColor(sf::Color::Red);
	this->gameOverText.setString("GAME OVER!");
	this->gameOverText.setPosition(
		this->window->getSize().x / 2.f - this->gameOverText.getGlobalBounds().width / 2.f, 
		(this->window->getSize().y / 2.f - this->gameOverText.getGlobalBounds().height / 2.f) - 200);

	this->scoreOverText.setFont(this->font);
	this->scoreOverText.setCharacterSize(72);
	this->scoreOverText.setFillColor(sf::Color::White);

	this->nameText.setFont(this->font);
	this->nameText.setCharacterSize(50);
	this->nameText.setFillColor(sf::Color::White);
	this->nameText.setString("Enter Your Name");
	this->nameText.setPosition(
		this->window->getSize().x / 2.f - this->nameText.getGlobalBounds().width / 2.f,
		(this->window->getSize().y / 2.f - this->nameText.getGlobalBounds().height / 2.f) + 25);

	this->playerText.setFont(this->font);
	this->playerText.setCharacterSize(50);
	this->playerText.setFillColor(sf::Color::White);

	//Initialize HP Bar
	this->playerHpBar.setSize(sf::Vector2f(470.f, 30.f));
	this->playerHpBar.setFillColor(sf::Color::Red);
	this->playerHpBar.setPosition(sf::Vector2f(25.f, 25.f));

	this->playerHpBarBack.setSize(sf::Vector2f(480.f, 40.f));
	this->playerHpBarBack.setFillColor(sf::Color(25, 25, 25, 225));
	this->playerHpBarBack.setPosition(sf::Vector2f(20.f, 20.f));

	//Initialize Ult Bar
	this->playerUltBar.setSize(sf::Vector2f(470.f, 15.f));
	this->playerUltBar.setFillColor(sf::Color::Cyan);
	this->playerUltBar.setPosition(sf::Vector2f(25.f, 60.f));

	this->playerUltBarBack.setSize(sf::Vector2f(480.f, 25.f));
	this->playerUltBarBack.setFillColor(sf::Color(25, 25, 25, 225));
	this->playerUltBarBack.setPosition(sf::Vector2f(20.f, 55.f));
}

void Game::initsky()
{
	if (!this->skyText.loadFromFile("FinalGame-Texture/Texture-Sky-Spritesheet.png"));
	{
		std::cout << "Sky file not found" << "\n";
	}
	this->skyBG.setTexture(this->skyText); //Set sky texture
	skySheet = sf::IntRect(0, 0, 1600, 900); //Set sskysheet initial animation
	this->skyBG.setTextureRect(skySheet); //Set texture to frame 1
}

void Game::initcity()
{
	if (!this->cityText.loadFromFile("FinalGame-Texture/Texture-City-Spritesheet.png"));
	{
		std::cout << "City file not found" << "\n";
	}
	this->cityBG.setTexture(this->cityText); //Set sky texture
	citySheet = sf::IntRect(0, 0, 1600, 900); //Set sskysheet initial animation
	this->cityBG.setTextureRect(citySheet); //Set texture to frame 1
}

void Game::initpath()
{
	if (!this->pathText.loadFromFile("FinalGame-Texture/Texture-Path-Spritesheet.png"));
	{
		std::cout << "Path file not found" << "\n";
	}
	this->pathBG.setTexture(this->pathText); //Set sky texture
	pathSheet = sf::IntRect(0, 0, 1600, 900); //Set sskysheet initial animation
	this->pathBG.setTextureRect(pathSheet); //Set texture to frame 1
}

void Game::initSystems()
{
	this->points = 0;
	this->lastbosspoints = 0;
}

void Game::initPlayer()
{
	this->player = new Player();
	this->player->setPosition(100, 300);
}

void Game::initEnemies()
{
	this->spawnTimerMax = 50.f; //Starts at 50
	this->spawnTimer = this->spawnTimerMax;
	this->ambuCD = 15;
}



//Con/Destructor
Game::Game(sf::RenderWindow& window)
{
	this->window = &window;

	this->initSounds();
	this->initGUI();
	this->initsky();
	this->initcity();
	this->initpath();
	this->initSystems();
	this->initPlayer();
	this->initEnemies();
}

Game::~Game()
{
	//delete this->window;
	
	delete this->player;

	//Delete textures to prevent overloading
	for (auto &i : this->textures)
	{
		delete i.second; //Delete all textures
	}

	for (auto* i : this->bullets)
	{
		delete i; //Delete bullets
	}

	for (auto* i : this->enemies)
	{
		delete i; //Delete doges
	}

	for (auto* i : this->enemycats)
	{
		delete i; //Delete cats
	}

	for (auto* i : this->heals)
	{
		delete i; //Delete ambulance
	}

	for (auto* i : this->ults)
	{
		delete i; //Delete ult
	}

	for (auto* i : this->enemyplanes)
	{
		delete i; //Delete enemy planes
	}

	for (auto* i : this->enemysisys)
	{
		delete i; //Delete enemy sisyphus
	}

	for (auto* i : this->enemygrooves)
	{
		delete i; //Delete enemy groove
	}

	for (auto* i : this->enemysussys)
	{
		delete i; //Delete enemy amogus
	}

	for (auto* i : this->enemyricks)
	{
		delete i; //Delete enemy Rick
	}
}

void Game::savePlayerData(const std::string& playerName, unsigned playerScore)
{
	// Load existing player data from the file
	std::ifstream inputFile("FinalGame-Score/FinalGame-Score.txt");
	std::vector<PlayerData> playerDataList;
	PlayerData currentPlayerData;

	while (inputFile >> currentPlayerData.name >> currentPlayerData.score) {
		playerDataList.push_back(currentPlayerData);
	}

	inputFile.close();

	// Add the current player's data
	playerDataList.push_back({ playerName, playerScore });

	// Sort the player data by score in descending order
	std::sort(playerDataList.begin(), playerDataList.end(),
		[](const PlayerData& a, const PlayerData& b) {
			return a.score > b.score;
		});

	// Truncate the list to keep only the top 5 players
	if (playerDataList.size() > 5) {
		playerDataList.resize(5);
	}

	// Save the updated player data back to the file
	std::ofstream outputFile("FinalGame-Score/FinalGame-Score.txt");

	for (const auto& data : playerDataList) {
		outputFile << data.name << " " << data.score << "\n";
	}

	outputFile.close();
}

//Functions
void Game::run()
{
	bgm.play();

	//this->player->setHP(5);

	this->points = 0;

	while (this->window->isOpen())
	{
		this->updatePollEvents();

		if (this->player->getHp() > 0)
		{
			this->update(); //update the data
		}

		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Return))
		{
			bgm.stop();
			break;
		}

		this->render(); //render the updated data
	}
}

void Game::reset()
{
	this->points = 0;
	delete this->player;
	this->player = nullptr;
	this->bullets.clear();
	this->ults.clear();
	this->enemies.clear();
	this->enemycats.clear();
	this->heals.clear();
	this->enemyplanes.clear();
	this->enemysisys.clear();
	this->enemygrooves.clear();
	this->enemysussys.clear();
	this->enemyricks.clear();

	//restart
	this->initSystems();
	this->initPlayer();
	this->player->setHP(100);
	this->initEnemies();
}

void Game::updatePollEvents()
{
	sf::Event e;
	while (this->window->pollEvent(e)) //Check actions
	{
		if (e.Event::type == sf::Event::Closed) //Make the window close button actually works
			this->window->close();

		if (e.type == sf::Event::KeyPressed) {
			if (e.key.code == sf::Keyboard::Escape) {
					this->window->close(); // Close the window in the main menu	
			}
		}
		if (this->player->getHp() <= 0)
		{
			if (e.type == sf::Event::TextEntered)
			{
				if (e.text.unicode < 128 && e.text.unicode != 32) {
					if (e.text.unicode == 8 && playerInput.getSize() > 0)
					{
						playerInput.erase(playerInput.getSize() - 1, 1);
						playerText.setString(playerInput);
					}
					else if (e.text.unicode == 13)
					{
						// Check if the player's score is higher than any of the top 5 scores
						unsigned playerScore = this->points;
						savePlayerData(playerInput.toAnsiString(), playerScore);

						// Reset the playerInput and any other necessary variables
						playerInput.clear();
					}
					else
					{
						playerInput += (e.text.unicode);
						playerText.setString(playerInput);
					}
				}
				playerText.setPosition(
					this->window->getSize().x / 2.f - playerText.getGlobalBounds().width / 2.f,
					(this->window->getSize().y / 2.f) + 100);
			}
		}
	}
}

void Game::updateInput()
{
	//Player Movement Inputs
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::W) && player->getPos().y >= 280) //Move up
		this->player->move(0.f, -1.f);
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::A) && player->getPos().x >= 0) //Move left
		this->player->move(-1.f, 0.f);
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::S) && player->getPos().y + 140 <= 900) //Move down
		this->player->move(0.f, 1.f);
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::D) && player->getPos().x + 120 <= 1600) //Move right
		this->player->move(1.f, 0.f);

	//Bullet Inputs
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::K) && this->player->canAttack()) //Fire (Check CD first then Fire)
	{
		this->bullets.push_back(new Bullet(this->player->getPos().x + 125, this->player->getPos().y + 75, 1.f, 0.f, 5.f)); //Summon bullets at player's gun
		gunshot.play();
	}

	//Ultimate
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::P) && this->player->canUlt()) //Ult (Check CD first then Ult)
	{
		this->ults.push_back(new Ultimate(this->player->getPos().x + 50, this->player->getPos().y - 157, 1.f, 0.f, 2.f)); //Summon blade at player's gun
		ult.play();
	}
}

void Game::updateGUI()
{
	std::stringstream ss;

	ss << "Score : " << this->points;

	this->pointText.setString(ss.str());

	//Update player's GUI
	float hpPercent = static_cast<float>(this->player->getHp()) / this->player->getHpMax();
	this->playerHpBar.setSize(sf::Vector2f(470 * hpPercent, this->playerHpBar.getSize().y));

	float ultPercent = static_cast<float>(this->player->getUltCD()) / this->player->getUltCDMax();
	this->playerUltBar.setSize(sf::Vector2f(470 * ultPercent, this->playerUltBar.getSize().y));
}

void Game::updateBullets()
{
	unsigned counter = 0;
	for (auto* bullet : this->bullets)
	{
		bullet->update(); //Draw bullets on the window

		//Check out of bounds bullets
		if (bullet->getBounds().getPosition().x >= 1600)
		{
			//Delete out of bound bullets
			delete this->bullets.at(counter);
			this->bullets.erase(this->bullets.begin() + counter);
			--counter;

			std::cout << "Bullet Count : ";
			std::cout << this->bullets.size() << "\n"; //Show how many bullets are rendering
		}

		++counter;
	}
}

void Game::updateUlt()
{
	unsigned ultcounter = 0;
	for (auto* ult : this->ults)
	{
		ult->update(); //Draw bullets on the window

		//Check out of bounds ult
		if (ult->getBounds().getPosition().x >= 1600)
		{
			//Delete out of bound bullets
			delete this->ults.at(ultcounter);
			this->ults.erase(this->ults.begin() + ultcounter);
			--ultcounter;

			std::cout << "Ult Count : ";
			std::cout << this->ults.size() << "\n"; //Show how many bullets are rendering
		}
		++ultcounter;
	}
}

void Game::updateEnemies()
{
	//Spawn enemies
	this->spawnTimer += 0.5f; //Start at 0.5f
	if (this->spawnTimer >= this->spawnTimerMax)
	{
		int enemyrand = rand() % 100 + 1; //Random enemies

		//when Random Y, use this formula : rand() % (([screenheight] - (362 - spriteheight/2)) - [spriteheight]) + (362 - spriteheight/2)

		//Special Spawn//
		if (ambuClock.getElapsedTime().asSeconds() >= ambuCD)
		{
			this->heals.push_back(new Ambulance(1600, rand() % (568 - 60) + 332, -1.f, 0.f, 5.f)); //Spawn Ambulance
			ambuspawn.play();
			ambuClock.restart();
		}

		if (enemyrand % 10 == 0)
		{
			this->enemyplanes.push_back(new Enemyplane(8000, rand() % (574 - 72) + 326, -1.f, 0.f, 20.f)); //Spawn Plane
			plane.play();
		}

		if (this->points - this->lastbosspoints >= 500)
		{
			this->enemyricks.push_back(new Bossrick(1600, 362, -1.f, 0.f, .5f)); //Spawn Rick
			this->lastbosspoints = this->points;
			this->spawnTimerMax -= 3.f;
			if (this->spawnTimerMax <= 20.f)
			{
				this->spawnTimerMax = 20.f;
			}
		}
		//Special Spawn//

		if (enemyrand >= 1 && enemyrand <= 36)
		{
			this->enemies.push_back(new Enemy(1600, rand() % (630 - 94) + 270, -1.f, 0.f, 3.f)); //Spawn Doge
		}

		if (enemyrand >= 37 && enemyrand <= 58)
		{
			this->enemygrooves.push_back(new Groove(1600, rand() % (599 - 126) + 301, -1.f, 0.f, 3.f)); //Spawn Groove
		}

		if (enemyrand >= 59 && enemyrand <= 76)
		{
			this->enemycats.push_back(new Enemycat(1600, rand() % (604 - 132) + 296, -1.f, 0.f, 3.f)); //Spawn Cat
		}

		if (enemyrand >= 77 && enemyrand <= 90)
		{
			this->enemysisys.push_back(new Sisyphus(1600, rand() % (626 - 175) + 274, -1.f, 0.f, 1.f)); //Spawn Sisyphus
		}

		if (enemyrand >= 91 && enemyrand <= 100)
		{
			this->enemysussys.push_back(new Amogus(1600, rand() % (630 - 94) + 270, -1.f, 0.f, 4.f)); //Spawn Amogus
		}

		this->spawnTimer = 0.f;
	}
}

void Game::updateCombatdoge()
{
	//Remove doge//
	unsigned dogecounter = 0;

	for (auto* enemydoge : this->enemies)
	{
		bool doge_removed = false;
		enemydoge->update();

		for (size_t j = 0; j < this->enemies.size() && !doge_removed; j++)
		{
			for (size_t k = 0; k < this->bullets.size() && !doge_removed; k++)
			{
				if (this->bullets[k]->getBounds().intersects(this->enemies[j]->getBounds()))
				{
					delete this->bullets.at(k);
					this->bullets.erase(this->bullets.begin() + k);
					this->enemies.at(j)->loseHP(this->player->getDMG());

					if (this->enemies.at(j)->getHp() <= 0)
					{
						this->player->UltRegen(this->enemies.at(j)->getregen());
						this->points += this->enemies[j]->getPoints();
						delete this->enemies.at(j);
						this->enemies.erase(this->enemies.begin() + j);
						doge_removed = true;
					}
				}
			}
			for (size_t k = 0; k < this->ults.size() && !doge_removed; k++)
			{
				if (this->ults[k]->getBounds().intersects(this->enemies[j]->getBounds()))
				{
					this->points += this->enemies[j]->getPoints();
					delete this->enemies.at(j);
					this->enemies.erase(this->enemies.begin() + j);
					doge_removed = true;
				}
			}
		}

		//Enemy player collision
		if (enemydoge->getBounds().intersects(this->player->getBounds()))
		{
			this->player->loseHP(this->enemies.at(dogecounter)->getDMG());
			delete this->enemies.at(dogecounter);
			this->enemies.erase(this->enemies.begin() + dogecounter);
			bonk.play();

			doge_removed = true;
		}

		if (!doge_removed)
		{
			if (enemydoge->getBounds().getPosition().x + enemydoge->getBounds().width < 0)
			{
				//Delete out of bound doge
				delete this->enemies.at(dogecounter);
				this->enemies.erase(this->enemies.begin() + dogecounter);
				--dogecounter;

				std::cout << "Doge Count : ";
				std::cout << this->enemies.size() << "\n"; //Show how many doges are rendering
				doge_removed = true;
			}
		}
		++dogecounter;
	}
	//Remove doge//
}

void Game::updateCombatcat()
{
	//Remove cat//
	unsigned catcounter = 0;

	for (auto* enemycat : this->enemycats)
	{
		bool cat_removed = false;
		enemycat->update();

		for (size_t j = 0; j < this->enemycats.size() && !cat_removed; j++)
		{
			for (size_t k = 0; k < this->bullets.size() && !cat_removed; k++)
			{
				if (this->bullets[k]->getBounds().intersects(this->enemycats[j]->getBounds()))
				{
					delete this->bullets.at(k);
					this->bullets.erase(this->bullets.begin() + k);

					this->enemycats.at(j)->loseHP(this->player->getDMG());
					if (this->enemycats.at(j)->getHp() <= 0)
					{
						this->player->UltRegen(this->enemycats.at(j)->getregen());
						this->points += this->enemycats[j]->getPoints();
						delete this->enemycats.at(j);
						this->enemycats.erase(this->enemycats.begin() + j);
						cat_removed = true;
					}
				}
			}
			for (size_t k = 0; k < this->ults.size() && !cat_removed; k++)
			{
				if (this->ults[k]->getBounds().intersects(this->enemycats[j]->getBounds()))
				{
					this->points += this->enemycats[j]->getPoints();
					delete this->enemycats.at(j);
					this->enemycats.erase(this->enemycats.begin() + j);
					cat_removed = true;
				}
			}
		}

		//Enemy player collision
		if (enemycat->getBounds().intersects(this->player->getBounds()))
		{
			this->player->loseHP(this->enemycats.at(catcounter)->getDMG());
			delete this->enemycats.at(catcounter);
			this->enemycats.erase(this->enemycats.begin() + catcounter);
			bonk.play();

			cat_removed = true;
		}

		if (!cat_removed)
		{
			if (enemycat->getBounds().getPosition().x + enemycat->getBounds().width < 0)
			{
				//Delete out of bound doge
				delete this->enemycats.at(catcounter);
				this->enemycats.erase(this->enemycats.begin() + catcounter);
				--catcounter;

				std::cout << "Cat Count : ";
				std::cout << this->enemycats.size() << "\n"; //Show how many doges are rendering
				cat_removed = true;
			}
		}
		++catcounter;
	}
	//Remove cat//
}

void Game::updateCombatplane()
{
	//Remove plane//
	unsigned planecounter = 0;

	for (auto* enemyplane : this->enemyplanes)
	{
		bool plane_removed = false;
		enemyplane->update();

		//Enemy player collision
		if (enemyplane->getBounds().intersects(this->player->getBounds()))
		{
			this->player->loseHP(this->enemyplanes.at(planecounter)->getDMG());
			delete this->enemyplanes.at(planecounter);
			this->enemyplanes.erase(this->enemyplanes.begin() + planecounter);
			bonk.play();
		}

		if (!plane_removed)
		{
			if (enemyplane->getBounds().getPosition().x + enemyplane->getBounds().width < 0)
			{
				//Delete out of bound plane
				delete this->enemyplanes.at(planecounter);
				this->enemyplanes.erase(this->enemyplanes.begin() + planecounter);
				--planecounter;

				std::cout << "Plane Count : ";
				std::cout << this->enemyplanes.size() << "\n"; //Show how many doges are rendering
				plane_removed = true;
			}
		}
		++planecounter;
	}
	//Remove plane//
}

void Game::updateCombatsisyphus()
{
	//Remove sisyphus//
	unsigned sisycounter = 0;

	for (auto* enemysisy : this->enemysisys)
	{
		bool sisy_removed = false;
		enemysisy->update();

		for (size_t j = 0; j < this->enemysisys.size() && !sisy_removed; j++)
		{
			for (size_t k = 0; k < this->bullets.size() && !sisy_removed; k++)
			{
				if (this->bullets[k]->getBounds().intersects(this->enemysisys[j]->getBounds()))
				{
					delete this->bullets.at(k);
					this->bullets.erase(this->bullets.begin() + k);

					this->enemysisys.at(j)->loseHP(this->player->getDMG());
					if (this->enemysisys.at(j)->getHp() <= 0)
					{
						this->player->UltRegen(this->enemysisys.at(j)->getregen());
						this->points += this->enemysisys[j]->getPoints();
						delete this->enemysisys.at(j);
						this->enemysisys.erase(this->enemysisys.begin() + j);
						sisy_removed = true;
					}
				}
			}
			for (size_t k = 0; k < this->ults.size() && !sisy_removed; k++)
			{
				if (this->ults[k]->getBounds().intersects(this->enemysisys[j]->getBounds()))
				{
					this->points += this->enemysisys[j]->getPoints();
					delete this->enemysisys.at(j);
					this->enemysisys.erase(this->enemysisys.begin() + j);
					sisy_removed = true;
				}
			}
		}

		//Enemy player collision
		if (enemysisy->getBounds().intersects(this->player->getBounds()))
		{
			this->player->loseHP(this->enemysisys.at(sisycounter)->getDMG());
			delete this->enemysisys.at(sisycounter);
			this->enemysisys.erase(this->enemysisys.begin() + sisycounter);
			bonk.play();

			sisy_removed = true;
		}

		if (!sisy_removed)
		{
			if (enemysisy->getBounds().getPosition().x + enemysisy->getBounds().width < 0)
			{
				//Delete out of bound doge
				delete this->enemysisys.at(sisycounter);
				this->enemysisys.erase(this->enemysisys.begin() + sisycounter);
				--sisycounter;

				std::cout << "Sisyphus Count : ";
				std::cout << this->enemysisys.size() << "\n"; //Show how many doges are rendering
				sisy_removed = true;
			}
		}
		++sisycounter;
	}
	//Remove sisyphus//
}

void Game::updateCombatgroove()
{
	//Remove groove//
	unsigned groovecounter = 0;

	for (auto* enemygroove : this->enemygrooves)
	{
		bool groove_removed = false;
		enemygroove->update();

		for (size_t j = 0; j < this->enemygrooves.size() && !groove_removed; j++)
		{
			for (size_t k = 0; k < this->bullets.size() && !groove_removed; k++)
			{
				if (this->bullets[k]->getBounds().intersects(this->enemygrooves[j]->getBounds()))
				{
					delete this->bullets.at(k);
					this->bullets.erase(this->bullets.begin() + k);

					this->enemygrooves.at(j)->loseHP(this->player->getDMG());
					if (this->enemygrooves.at(j)->getHp() <= 0)
					{
						this->player->UltRegen(this->enemygrooves.at(j)->getregen());
						this->points += this->enemygrooves[j]->getPoints();
						delete this->enemygrooves.at(j);
						this->enemygrooves.erase(this->enemygrooves.begin() + j);
						groove_removed = true;
					}
				}
			}
			for (size_t k = 0; k < this->ults.size() && !groove_removed; k++)
			{
				if (this->ults[k]->getBounds().intersects(this->enemygrooves[j]->getBounds()))
				{
					this->points += this->enemygrooves[j]->getPoints();
					delete this->enemygrooves.at(j);
					this->enemygrooves.erase(this->enemygrooves.begin() + j);
					groove_removed = true;
				}
			}
		}

		//Enemy player collision
		if (enemygroove->getBounds().intersects(this->player->getBounds()))
		{
			this->player->loseHP(this->enemygrooves.at(groovecounter)->getDMG());
			delete this->enemygrooves.at(groovecounter);
			this->enemygrooves.erase(this->enemygrooves.begin() + groovecounter);
			bonk.play();

			groove_removed = true;
		}

		if (!groove_removed)
		{
			if (enemygroove->getBounds().getPosition().x + enemygroove->getBounds().width < 0)
			{
				//Delete out of bound doge
				delete this->enemygrooves.at(groovecounter);
				this->enemygrooves.erase(this->enemygrooves.begin() + groovecounter);
				--groovecounter;

				std::cout << "Groove Count : ";
				std::cout << this->enemygrooves.size() << "\n"; //Show how many doges are rendering
				groove_removed = true;
			}
		}
		++groovecounter;
	}
	//Remove groove//
}

void Game::updateCombatsussy()
{
	//Remove amogus//
	unsigned sussycounter = 0;

	for (auto* enemysussy : this->enemysussys)
	{
		bool sussy_removed = false;
		enemysussy->update();

		for (size_t j = 0; j < this->enemysussys.size() && !sussy_removed; j++)
		{
			for (size_t k = 0; k < this->bullets.size() && !sussy_removed; k++)
			{
				if (this->bullets[k]->getBounds().intersects(this->enemysussys[j]->getBounds()))
				{
					delete this->bullets.at(k);
					this->bullets.erase(this->bullets.begin() + k);

					this->enemysussys.at(j)->loseHP(this->player->getDMG());
					if (this->enemysussys.at(j)->getHp() <= 0)
					{
						this->player->UltRegen(this->enemysussys.at(j)->getregen());
						this->points += this->enemysussys[j]->getPoints();
						delete this->enemysussys.at(j);
						this->enemysussys.erase(this->enemysussys.begin() + j);
						sussy_removed = true;
					}
				}
			}
			for (size_t k = 0; k < this->ults.size() && !sussy_removed; k++)
			{
				if (this->ults[k]->getBounds().intersects(this->enemysussys[j]->getBounds()))
				{
					this->points += this->enemysussys[j]->getPoints();
					delete this->enemysussys.at(j);
					this->enemysussys.erase(this->enemysussys.begin() + j);
					sussy_removed = true;
				}
			}
		}

		//Enemy player collision
		if (enemysussy->getBounds().intersects(this->player->getBounds()))
		{
			this->player->loseHP(this->enemysussys.at(sussycounter)->getDMG());
			delete this->enemysussys.at(sussycounter);
			this->enemysussys.erase(this->enemysussys.begin() + sussycounter);
			bonk.play();

			sussy_removed = true;
		}

		if (!sussy_removed)
		{
			if (enemysussy->getBounds().getPosition().x + enemysussy->getBounds().width < 0)
			{
				//Delete out of bound doge
				delete this->enemysussys.at(sussycounter);
				this->enemysussys.erase(this->enemysussys.begin() + sussycounter);
				--sussycounter;

				std::cout << "Sussy Count : ";
				std::cout << this->enemysussys.size() << "\n"; //Show how many doges are rendering
				sussy_removed = true;
			}
		}
		++sussycounter;
	}
	//Remove amogus//
}

void Game::updateCombatrick()
{
	//Remove rick//
	unsigned rickcounter = 0;

	for (auto* enemyrick : this->enemyricks)
	{
		bool rick_removed = false;
		enemyrick->update();

		for (size_t j = 0; j < this->enemyricks.size() && !rick_removed; j++)
		{
			for (size_t k = 0; k < this->bullets.size() && !rick_removed; k++)
			{
				if (this->bullets[k]->getBounds().intersects(this->enemyricks[j]->getBounds()))
				{
					delete this->bullets.at(k);
					this->bullets.erase(this->bullets.begin() + k);
					this->player->UltRegen(10);

					this->enemyricks.at(j)->loseHP(this->player->getDMG());
					if (this->enemyricks.at(j)->getHp() <= 0)
					{
						this->player->UltRegen(this->enemyricks.at(j)->getregen());
						this->points += 50;
						delete this->enemyricks.at(j);
						this->enemyricks.erase(this->enemyricks.begin() + j);
						rick_removed = true;
					}
				}
			}
			for (size_t k = 0; k < this->ults.size() && !rick_removed; k++)
			{
				if (this->ults[k]->getBounds().intersects(this->enemyricks[j]->getBounds()))
				{
					delete this->ults.at(k);
					this->ults.erase(this->ults.begin() + k);
					this->enemyricks.at(j)->loseHP(25);
					if (this->enemyricks.at(j)->getHp() <= 0)
					{
						this->player->UltRegen(this->enemyricks.at(j)->getregen());
						this->points += 50;
						delete this->enemyricks.at(j);
						this->enemyricks.erase(this->enemyricks.begin() + j);
						rick_removed = true;
					}
				}
			}
		}

		//Enemy player collision
		if (enemyrick->getBounds().intersects(this->player->getBounds()))
		{
			this->player->loseHP(this->enemyricks.at(rickcounter)->getDMG());
			delete this->enemyricks.at(rickcounter);
			this->enemyricks.erase(this->enemyricks.begin() + rickcounter);
			bonk.play();

			rick_removed = true;
		}

		if (!rick_removed)
		{
			if (enemyrick->getBounds().getPosition().x + enemyrick->getBounds().width < 0)
			{
				//Delete out of bound doge
				delete this->enemyricks.at(rickcounter);
				this->enemyricks.erase(this->enemyricks.begin() + rickcounter);
				--rickcounter;

				std::cout << "Rick Count : ";
				std::cout << this->enemyricks.size() << "\n"; //Show how many doges are rendering
				rick_removed = true;
			}
		}
		++rickcounter;
	}
	//Remove rick//
}

void Game::updateCombatambu()
{
	//Remove Ambulance//
	unsigned ambucounter = 0;

	for (auto* healer : this->heals)
	{
		bool ambu_removed = false;
		healer->update();

		//Player collision
		if (healer->getBounds().intersects(this->player->getBounds()))
		{
			this->player->heal(this->heals.at(ambucounter)->getHeal());
			delete this->heals.at(ambucounter);
			this->heals.erase(this->heals.begin() + ambucounter);
			heal.play();

			ambu_removed = true;
		}

		if (!ambu_removed)
		{
			if (healer->getBounds().getPosition().x + healer->getBounds().width < 0)
			{
				//Delete out of bound Ambulance
				delete this->heals.at(ambucounter);
				this->heals.erase(this->heals.begin() + ambucounter);
				--ambucounter;

				std::cout << "Ambulance Count : ";
				std::cout << this->heals.size() << "\n"; //Show how many ambulances are rendering
				ambu_removed = true;
			}
		}
		++ambucounter;
	}
	//Remove Ambulance//
}

void Game::updateWorld()
{
	//World panorama animation
	if (BGClock.getElapsedTime().asSeconds() >= 0.02f)
	{
		if (skySheet.left >= 4800)
		{
			skySheet.left = 6;
			this->skyBG.setTextureRect(skySheet); //Back to frame 1
		}
		else
		{
			skySheet.left += 6;
			this->skyBG.setTextureRect(skySheet); //Set texture to frame 2
		}
		if (citySheet.left >= 8000)
		{
			citySheet.left = 8;
			this->cityBG.setTextureRect(citySheet); //Back to frame 1
		}
		else
		{
			citySheet.left += 8;
			this->cityBG.setTextureRect(citySheet); //Set texture to frame 2
		}
		if (pathSheet.left >= 3200)
		{
			pathSheet.left = 10;
			this->pathBG.setTextureRect(pathSheet); //Back to frame 1
		}
		else
		{
			pathSheet.left += 10;
			this->pathBG.setTextureRect(pathSheet); //Set texture to frame 2
		}
		BGClock.restart();
	}
}

void Game::update()
{
	this->updateInput();

	this->player->update();

	this->updateBullets();

	this->updateUlt();

	this->updateEnemies();

	this->updateCombatdoge();

	this->updateCombatcat();

	this->updateCombatambu();

	this->updateCombatplane();

	this->updateCombatsisyphus();

	this->updateCombatgroove();

	this->updateCombatsussy();

	this->updateCombatrick();

	this->updateWorld();

	this->updateGUI();
}

void Game::renderGUI()
{
	this->window->draw(this->pointText);
	this->window->draw(this->playerHpBarBack);
	this->window->draw(this->playerHpBar);
	this->window->draw(this->playerUltBarBack);
	this->window->draw(this->playerUltBar);
}

void Game::renderworld()
{
	this->window->draw(this->skyBG);
	this->window->draw(this->cityBG);
	this->window->draw(this->pathBG);
}

void Game::render()
{
	this->window->clear(); //Clear previous frame

	//Draw World BG
	this->renderworld();

	//Draw stuffs here

	for (auto* enemyplane : this->enemyplanes)
	{
		enemyplane->render(this->window); //Draw healer
	}

	for (auto* enemydoge : this->enemies)
	{
		enemydoge->render(this->window); //Draw doge
	}

	for (auto* enemycat : this->enemycats)
	{
		enemycat->render(this->window); //Draw cat
	}

	for (auto* enemygroove : this->enemygrooves)
	{
		enemygroove->render(this->window); //Draw groove
	}

	for (auto* enemysussy : this->enemysussys)
	{
		enemysussy->render(this->window); //Draw groove
	}

	for (auto* healer : this->heals)
	{
		healer->render(this->window); //Draw healer
	}

	for (auto* enemysisy : this->enemysisys)
	{
		enemysisy->render(this->window); //Draw sisyphus
	}

	for (auto* enemyrick : this->enemyricks)
	{
		enemyrick->render(this->window); //Draw sisyphus
	}

	this->player->render(*this->window); //Draw player on the window

	for (auto* bullet : this->bullets)
	{
		bullet->render(this->window); //Draw bullets on the window
	}

	for (auto* ult : this->ults)
	{
		ult->render(this->window); //Draw ult
	}

	this->renderGUI();

	//Render Game over Screen
	if (this->player->getHp() <= 0)
	{
		std::ostringstream ss;
		ss << "- Score : " << points << " -";
		scoreOverText.setString(ss.str());
		this->scoreOverText.setPosition(
			this->window->getSize().x / 2.f - this->scoreOverText.getGlobalBounds().width / 2.f,
			(this->window->getSize().y / 2.f - this->scoreOverText.getGlobalBounds().height / 2.f) - 75);

		this->window->draw(this->darkenscreen);
		this->window->draw(this->gameOverText);
		this->window->draw(this->scoreOverText);
		this->window->draw(this->nameText);
		this->window->draw(this->playerText);
	}

	this->window->display(); //Display drawn frame
}
