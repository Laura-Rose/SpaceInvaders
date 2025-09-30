//ship.cpp
#include "ship.hpp"
#include "game_system.hpp"
#include "game_parameters.hpp"

using param = Parameters;
using gs    = GameSystem;

Ship::Ship() : sf::Sprite() {}

Ship::Ship(const Ship& s) : sf::Sprite(s), _sprite(s._sprite) {}

Ship::Ship(sf::IntRect ir) : sf::Sprite(), _sprite(ir) {
    setTexture(gs::spritesheet);
    setTextureRect(_sprite);
    setOrigin(param::sprite_size * 0.5f, param::sprite_size * 0.5f);
}

Ship::~Ship() = default; // obligatoire même si virtuel pur

void Ship::update(const float &dt) {}

//Define the ship deconstructor. 
//Although we set this to pure virtual, we still have to define it.
Ship::~Ship() = default;

Invader::Invader() : Ship() {}
Invader::Invader(const Invader &inv): Ship(inv){}
Invader::Invader(sf::IntRect ir, sf::Vector2f pos) : Ship(ir) {
    setOrigin(sf::Vector2f(16.f, 16.f));;
    setPosition(pos);
}

void Invader::update(const float &dt) {
    Ship::update(dt);
    // horizontal mov
    const float dir = (direction ? 1.f : -1.f);
    move(dt * dir * speed, 0.f);

    // collision
    const float x = getPosition().x;
    const float half = param::sprite_size * 0.5f;
    const float rightLimit = static_cast<float>(param::game_width) - half;
    const float leftLimit  = half;

    if ((direction && x > rightLimit) || (!direction && x < leftLimit)) {
        direction = !direction;
        speed += acc;

        // ships descend
        for (auto& s : gs::ships) {
            s->move_down(24.f);
        }
    }
}