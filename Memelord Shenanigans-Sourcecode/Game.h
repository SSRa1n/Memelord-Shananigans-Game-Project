#pragma once

#include <map>
#include <string>
#include <sstream>
#include <fstream>
#include <vector>
#include <algorithm>

#include "Player.h"

#include "Bullet.h"
#include "Ultimate.h"
#include "Enemy.h"
#include "Enemycat.h"
#include "Ambulance.h"
#include "Enemyplane.h"
#include "Sisyphus.h"
#include "Enemygroove.h"
#include "Amogus.h"
#include "Bossrick.h"

#include "Mainmenu.h"

class Game
{
private:
	//Window
	sf::RenderWindow* window;

	//Resources
	std::map<std::string, sf::Texture*> textures; //Add texture in string for easier access
	std::vector<Bullet*> bullets;
	std::vector<Ultimate*> ults;

	//GUI
	sf::Font font;
	sf::Text pointText;

	//Game over GUI
	sf::Text gameOverText;
	sf::Text scoreOverText;
	sf::Text nameText;
	sf::RectangleShape darkenscreen;

	sf::String playerInput;
	sf::Text playerText;

	//World
	sf::Clock BGClock;
	
	sf::Sprite skyBG;
	sf::Texture skyText;
	sf::IntRect skySheet;

	sf::Sprite cityBG;
	sf::Texture cityText;
	sf::IntRect citySheet;

	sf::Sprite pathBG;
	sf::Texture pathText;
	sf::IntRect pathSheet;

	//Systems
	unsigned points;
	unsigned lastbosspoints;

	//Player
	Player* player;
	sf::Texture playerhurt;

	//Player GUI
	sf::RectangleShape playerHpBar;
	sf::RectangleShape playerHpBarBack;

	sf::RectangleShape playerUltBar;
	sf::RectangleShape playerUltBarBack;

	//Enemies
	float spawnTimer;
	float spawnTimerMax;

	int ambuCD;

	sf::Clock ambuClock;

	std::vector<Enemy*> enemies;
	std::vector<Enemycat*> enemycats;
	std::vector<Enemyplane*> enemyplanes;
	std::vector<Sisyphus*> enemysisys;
	std::vector<Groove*> enemygrooves;
	std::vector<Amogus*> enemysussys;

	//Boss
	std::vector<Bossrick*> enemyricks;

	//Healer
	std::vector<Ambulance*> heals;

	//Private Functions
	void initWindow();
	void initTextures();
	void initSounds();
	void initGUI();
	void initsky();
	void initcity();
	void initpath();
	void initSystems();

	void initPlayer();
	void initEnemies();

	//Sound
	sf::SoundBuffer gunshotBuffer;
	sf::Sound gunshot;

	sf::SoundBuffer bgmBuffer;
	sf::Sound bgm;

	sf::SoundBuffer bonkBuffer;
	sf::Sound bonk;

	sf::SoundBuffer healBuffer;
	sf::Sound heal;

	sf::SoundBuffer ambuspawnBuffer;
	sf::Sound ambuspawn;

	sf::SoundBuffer ultBuffer;
	sf::Sound ult;

	sf::SoundBuffer planeBuffer;
	sf::Sound plane;

public:
	Game(sf::RenderWindow& window);
	virtual ~Game();

	//Save player score
	struct PlayerData {
		std::string name;
		unsigned score;
	};
	void savePlayerData(const std::string& playerName, unsigned playerScore);

	//Functions
	void run();
	void reset();

	void updatePollEvents();
	void updateInput();
	void updateGUI(); //update GUI
	void updateBullets();
	void updateUlt();
	void updateEnemies();
	void updateCombatdoge();
	void updateCombatcat();
	void updateCombatplane();
	void updateCombatsisyphus();
	void updateCombatgroove();
	void updateCombatsussy();
	void updateCombatrick();
	void updateCombatambu();
	void updateWorld();

	void update(); //Realtime ingame data update
	void renderGUI(); //render the updated GUI
	void renderworld();
	void render(); //Draw the data updates
};