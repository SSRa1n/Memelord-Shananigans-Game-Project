#pragma once

#include "Game.h"

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <SFML/System.hpp>
#include <SFML/Window.hpp>
#include <SFML/Network.hpp>
#include <iostream>

class Mainmenu
{
public:
    Mainmenu(sf::RenderWindow& window); // Constructor
    ~Mainmenu(); // Destructor

    // Add functions for initializing, updating, and rendering the menu buttons
    void init();
    void update();
    void render();

    // Add a function to check which button is pressed
    int checkButtonPressed(sf::Event& event);

    // Add private functions to handle button clicks (e.g., startGame(), showTutorial(), etc.)
    void startGame();
    void showTutorial();
    void showScoreboard();
    void showCredits();

private:
    sf::RenderWindow& window;
    // Add private variables for menu elements (buttons, textures, fonts, etc.)
    sf::Text startButton;
    sf::Text tutorialButton;
    sf::Text scoreboardButton;
    sf::Text creditsButton;

    sf::Sprite menu;
    sf::Texture menutex;
    sf::IntRect menusheet;

    sf::Clock menuclock;

    void draw();
};

