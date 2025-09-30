#include <SFML/Graphics.hpp>
#include <iostream>
#include "game_system.hpp"
#include "game_parameters.hpp"

sf::Texture spritesheet;
sf::Sprite invader;



void init() {
    std::cout << "print on the standard output of the console" <<  std::endl; //end of line
    std::cerr << "print on the error output of the console" << std::endl; 

  if (!spritesheet.loadFromFile("res/img/invaders_sheet.png")) {
    std::cerr << "Failed to load spritesheet!" << std::endl;
  }

  invader.setTexture(spritesheet);
  invader.setTextureRect(sf::IntRect(sf::Vector2i(0, 0), sf::Vector2i(32, 32)));

}

void render(sf::RenderWindow& window) {
  window.draw(invader);
}

int main(){
    sf::RenderWindow window(sf::VideoMode({200, 200}), "SFML works!");
    init();

    sf::Clock clock;
    while (window.isOpen()){
        sf::Event event;
        while (window.pollEvent(event)){
            if (event.type == sf::Event::Closed){
                window.close();
            }
        }
        float dt = clock.restart().asSeconds();

        GameSystem::update(dt);
        window.clear();
        render(window);
        window.display();
    }  

    GameSystem::clean();
    return 0;
}
