#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <memory>
#include "ship.hpp"

class Ship;

struct GameSystem{
    //The global variables goes here
    

    //game system functions
    static void init();
    static void clean();
    static void update(const float &dt);
    static void render(sf::RenderWindow &window);
    static std::vector<std::shared_ptr<Ship>> ships; //vector of shared pointers to Ships.
    static sf::Texture spritesheet;
};