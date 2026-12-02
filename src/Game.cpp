
#include "Game.h"
#include "Tile.h"
#include <iostream>

Game::Game(sf::RenderWindow& game_window)
  : window(game_window)
{
  
}

Game::~Game()
{
    
}

bool Game::init()
{
    board = std::make_shared<Board>(window);
    board->init();   

    if (!font.openFromFile("../Data/Fonts/OpenSans-Bold.ttf"))
    {
        std::cout << "font did not load \n";
    }

    host_button = new sf::Text(font);
    host_button->setString("Host Game");
    host_button->setCharacterSize(30);
    host_button->setFillColor(sf::Color(255, 255, 255, 255));
    host_button->setPosition({ 900, 325 });

    join_button = new sf::Text(font);
    join_button->setString("Join Game");
    join_button->setCharacterSize(30);
    join_button->setFillColor(sf::Color(255, 255, 255, 255));
    join_button->setPosition({ 900, 375 });


    return true;
}

void Game::update(float dt)
{

}

void Game::render()
{
    board->render();   
   
    if (in_menu)
    {
        window.draw(*host_button);
        window.draw(*join_button);
    }
}

void Game::mouseButtonPressed(const sf::Event::MouseButtonPressed* event)
{
    if (in_menu)
    {
        sf::Vector2f click = static_cast<sf::Vector2f>(event->position);

        if (host_button->getGlobalBounds().contains(click))
        {
            in_menu = false;
            std::cout << "Creating server." << std::endl;
            server = std::make_unique<Server>();
            server->init();
            server->run();
        }
        else if (join_button->getGlobalBounds().contains(click))
        {
            in_menu = false;
            std::cout << "Attempting to connect to Server." << std::endl;
            client = std::make_unique<Client>();
            client->connect();
            client->run();
        }
    }
    else
    {
        board->mouseButtonPressed(event);
    }
}

void Game::mouseButtonReleased(const sf::Event::MouseButtonReleased* event)
{
    board->mouseButtonReleased(event);    
}

void Game::keyPressed(const sf::Event::KeyPressed* event)
{

}

void Game::keyReleased(const sf::Event::KeyReleased* event)
{

}

void Game::mouseMoved(const sf::Event::MouseMoved* event)
{
    board->mouseMoved(event);
}




