#include "plant.hpp"

void Plant::render(RenderWindow &window)
{
    window.draw(sprite);
}

bool Plant::is_alive()
{
    return hp > NONE;
}

FloatRect Plant::get_rect()
{
    return sprite.getGlobalBounds();
}

Vector2f Plant::get_sprite_position()
{
    return sprite.getPosition();
}

Plant::~Plant()
{
}