#include "base_zombie.hpp"

Zombie::~Zombie()
{
}

void Zombie::slow_projectile_hit()
{
    slowed_time_left = SLOW_TIME;
}

int Zombie::get_line() {
    return line;
}

void Zombie::render(RenderWindow &window)
{
    window.draw(sprite);
}

bool Zombie::is_alive()
{
    return hp > NONE;
}

FloatRect Zombie::get_rect()
{
    return sprite.getGlobalBounds();
}

Vector2f Zombie::get_sprite_position()
{
    return sprite.getPosition();
}

void Zombie::zombie_start_eating(Plant* _plant) {
    plant = _plant;
    is_eating = YES;
}

void Zombie::zombie_check_finish_eating() {
    if (!plant->is_alive()) {
        is_eating = NO;
    }
}

bool Zombie::is_zombie_eating() {
    return is_eating;
}