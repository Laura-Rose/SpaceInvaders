#include <memory>
#include "game_parameters.hpp"
#include "game_system.hpp"
#include "ship.hpp"             
#include <iostream>
#include <stdexcept>


std::vector<std::shared_ptr<Ship>> GameSystem::ships{};
sf::Texture GameSystem::spritesheet{};

void GameSystem::init() {

std::shared_ptr<Invader> inv = std::make_shared<Invader>(sf::IntRect(sf::Vector2i(0, 0), sf::Vector2i(32, 32)), sf::Vector2i(100, 100));
ships.push_back(inv); //This is when the copy constructor is called.

}

void GameSystem::update(const float& dt) {
  for (std::shared_ptr<Ship> &s : ships) {
    s->update(dt);
  }
}

void GameSystem::render(sf::RenderWindow &window) {

  for (const std::shared_ptr<Ship> &s : ships) {
    window.draw(*(s.get()));
  }
}

void GameSystem::clean() {
    for (auto& p : ships) p.reset();
    ships.clear();
}