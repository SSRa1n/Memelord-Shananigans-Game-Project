#include "Game.h"

#include <time.h>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>

struct Playerscore {
    std::string name;
    int score;
};

int main()
{
	srand(time(NULL));

	sf::RenderWindow window(sf::VideoMode(1600, 900), "Memelord Shenanigans",sf::Style::Close | sf::Style::Titlebar); //Resolution, Window Title
	window.setFramerateLimit(144); //Cap FPS so the game doesn't update too fast or too slow
	window.setVerticalSyncEnabled(false); //Disable VSync cuz it sucks

    //Windows Icon//
    auto icon = sf::Image{};
    if (!icon.loadFromFile("FinalGame-Texture/Finalgame-Icon.png"))
    {
        std::cout << "Icon file not found" << "\n";
    }
    window.setIcon(icon.getSize().x, icon.getSize().y, icon.getPixelsPtr());
    //Windows Icon//

    //Main menu//
    sf::Clock menuClock;

    sf::Sprite menu;
    sf::Texture menutex;
    sf::IntRect menusheet;

    if (!menutex.loadFromFile("FinalGame-Texture/Main menu/Menu-Main.png"))
    {
        std::cout << "Menu File not found" << "\n";
    }

    menu.setTexture(menutex); //Set texture to sprite
    menu.setPosition(0, 0);
    window.draw(menu);
    //Main menu//

    //Leaderboard//
    bool leaderboardopen = false;

    sf::Clock buttonClock;

    sf::Sprite leaderboard;
    sf::Texture leaderboardtex;

    if (!leaderboardtex.loadFromFile("FinalGame-Texture/Main menu/Menu-Leaderboard.png"))
    {
        std::cout << "Leaderboard File not found" << "\n";
    }

    leaderboard.setTexture(leaderboardtex); //Set texture to sprite
    leaderboard.setPosition(0, 0);
    //Leaderboard//

    //Leaderboard text//
    sf::Font font;
    if (!font.loadFromFile("FinalGame-Font/MinecraftRegular-Bmg3.otf")) 
    {
        std::cerr << "Font not found!" << std::endl;
    }
    std::vector<Playerscore> playerscore;

   

    sf::Text leaderboardText;

    leaderboardText.setFont(font);
    leaderboardText.setCharacterSize(50);
    leaderboardText.setFillColor(sf::Color::White);
    leaderboardText.setOutlineThickness(5);

    sf::Text leaderboardScore;

    leaderboardScore.setFont(font);
    leaderboardScore.setCharacterSize(50);
    leaderboardScore.setFillColor(sf::Color::White);
    leaderboardScore.setOutlineThickness(5);

    //Leaderboard text//

    //Tutorials//
    bool guideopen = false;

    sf::Sprite guide;
    sf::Texture guidetex;

    if (!guidetex.loadFromFile("FinalGame-Texture/Main menu/Menu-Guides.png"))
    {
        std::cout << "Tutotials File not found" << "\n";
    }

    guide.setTexture(guidetex); //Set texture to sprite
    guide.setPosition(0, 0);
    //Tutorials//

    //Credits//
    bool creditopen = false;

    sf::Sprite credit;
    sf::Texture credittex;

    if (!credittex.loadFromFile("FinalGame-Texture/Main menu/Menu-Credits.png"))
    {
        std::cout << "Credits File not found" << "\n";
    }

    credit.setTexture(credittex); //Set texture to sprite
    credit.setPosition(0, 0);
    //Credits//

    //BGM//
    sf::SoundBuffer menuBGMBuffer;
    sf::Sound menuBGM;
    if (!menuBGMBuffer.loadFromFile("FinalGame-Sound/Sound_MenuBGM.wav"))
    {
        std::cout << "ERROR::PLAYER::INITSOUND::BGM File not found" << "\n"; //If shit goes wrong, output eror
    }
    menuBGM.setBuffer(menuBGMBuffer);
    menuBGM.setVolume(10.f);
    menuBGM.setLoop(true);
    menuBGM.play();
    //BGM//

    Game game(window);

    window.display();

    while (window.isOpen())
    {
        sf::Event event;
        window.pollEvent(event);

        if (event.type == sf::Event::Closed)
        {
            window.close();
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num1) && leaderboardopen == false && guideopen == false && creditopen == false)
        {
            menuBGM.stop();
            game.reset();
            game.run();
            window.draw(menu);
            window.display();
            menuBGM.play();
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num2) && guideopen == false && creditopen == false)
        {
            //Get Leaderboard data from file//
            playerscore.clear();
            std::ifstream file("FinalGame-Score/FinalGame-Score.txt");
            if (file.is_open())
            {
                std::string line;
                while (std::getline(file, line))
                {
                    std::istringstream iss(line);
                    std::string name;
                    int score;
                    if (iss >> name >> score) {
                        playerscore.push_back({ name, score });
                    }
                }
                file.close();
            }
            else
            {
                std::cerr << "Failed to open FinalGame-Score.txt" << std::endl;
            }
            //Get Leaderboard data from file//

            if (leaderboardopen == false && buttonClock.getElapsedTime().asSeconds() >= 0.5f)
            {
                leaderboardopen = true;
                window.draw(leaderboard);

                for (size_t i = 0; i < playerscore.size(); ++i)
                {
                    leaderboardText.setString(playerscore[i].name);
                    leaderboardText.setPosition(45, 250 + i * 72); // Adjust the position as needed
        
                    leaderboardScore.setString(std::to_string(playerscore[i].score));
                    leaderboardScore.setPosition(1375, 250 + i * 72); // Adjust the position as needed
                    window.draw(leaderboardScore);
                    window.draw(leaderboardText);
                }
        
                window.display();
                buttonClock.restart();
            }
            if (leaderboardopen == true && buttonClock.getElapsedTime().asSeconds() >= 0.5f)
            {
                leaderboardopen = false;
                buttonClock.restart();
                window.display();
            }
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num3) && leaderboardopen == false && creditopen == false)
        {
            if (guideopen == false && buttonClock.getElapsedTime().asSeconds() >= 0.5f)
            {
                guideopen = true;
                window.draw(guide);
                window.display();
                buttonClock.restart();
            }
            if (guideopen == true && buttonClock.getElapsedTime().asSeconds() >= 0.5f)
            {
                guideopen = false;
                buttonClock.restart();
                window.display();
            }
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num4) && leaderboardopen == false && guideopen == false)
        {
            if (creditopen == false && buttonClock.getElapsedTime().asSeconds() >= 0.5f)
            {
                creditopen = true;
                window.draw(credit);
                window.display();
                buttonClock.restart();
            }
            if (creditopen == true && buttonClock.getElapsedTime().asSeconds() >= 0.5f)
            {
                creditopen = false;
                buttonClock.restart();
                window.display();
            }
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Escape) && buttonClock.getElapsedTime().asSeconds() >= 0.5f)
        {
            window.close();
        }
    }
	//End of Application
	return 0;
}