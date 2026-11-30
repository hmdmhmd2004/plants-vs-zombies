#include "player.hpp"
#include <iostream>

Player::Player()
{
    sun = STARTING_SUN;
    sun_time = TIME_BETWEEN_NATURAL_SUN * HALF;
    pos.x = ONE;
    pos.y = ONE;
    Cards *card = new Cards();
    cards.push_back(card);
    if (!texture_sf.loadFromFile(PICS_PATH + "sunflower.png"))
    {
        return;
    }
    if (!texture_ps.loadFromFile(PICS_PATH + "pshooter.png"))
    {
        return;
    }
    if (!texture_ips.loadFromFile(PICS_PATH + "icepshooter.png"))
    {
        return;
    }
    if (!texture_n.loadFromFile(PICS_PATH + "nut.png"))
    {
        return;
    }
}

void Player::render(RenderWindow &window)
{

    cards[0]->render(window);
    if (is_tagged)
        window.draw(sprite);
}

bool Player::update(Vector2i pos)
{
    Time elapsed = clock.getElapsedTime();
    if (elapsed.asSeconds() >= ONE) {
        clock.restart();
        sun_time += ONE;
    }
    cards[0]->update();
    Vector2i target = Vector2i(pos.x - PS_WIDTH * HALF, pos.y - PS_HEIGHT * HALF);
    if (is_tagged)
    {
        sprite.setPosition(target.x, target.y);
    }
    fix_position();
    if (sun_time >= TIME_BETWEEN_NATURAL_SUN) {
        sun_time = ZERO;
        return YES;
    }
    return NO;
}

void Player::fix_position()
{
    FloatRect rect = sprite.getGlobalBounds();
    rect.top = max(0.f, rect.top);
    rect.top = min(rect.top, HEIGHT - rect.height);
    rect.left = max(0.f, rect.left);
    rect.left = min(rect.left, WIDTH - rect.width);
    sprite.setPosition(rect.left, rect.top);
}

Vector2i Player::get_projectile_pos()
{
    return Vector2i(sprite.getPosition().x + sprite.getTextureRect().width * 1.5, sprite.getPosition().y + 10);
}

void Player::handle_mouse_pressed(Vector2i mousePos)
{
    plant_type = cards[0]->check_hit(mousePos, sun);
    if (plant_type != None)
    {
        switch (plant_type)
        {
            //IntRect rect;
        case SunFlowerPlant:
            sprite.setTexture(texture_sf);
            sprite.setScale(1, 1);
            rect.width = SF_WIDTH;
            rect.height = SF_HEIGHT;
            sprite.setPosition(pos.x, pos.y);
            sprite.setTextureRect(rect);
            break;
        case PshooterPlant:
            sprite.setTexture(texture_ps);
            sprite.setScale(1, 1);
            rect.width = PS_WIDTH;
            rect.height = PS_HEIGHT;
            sprite.setPosition(pos.x, pos.y);
            sprite.setTextureRect(rect);
            break;
        case IcepshooterPlant:
            sprite.setTexture(texture_ips);
            sprite.setScale(1, 1);
            rect.width = IPS_WIDTH;
            rect.height = IPS_HEIGHT;
            sprite.setPosition(pos.x, pos.y);
            sprite.setTextureRect(rect);
            break;
        case NutPlant:
            sprite.setTexture(texture_n);
            sprite.setScale(1, 1);
            rect.width = N_WIDTH;
            rect.height = N_HEIGHT;
            sprite.setPosition(pos.x, pos.y);
            sprite.setTextureRect(rect);
            break;
        default:
            break;
        }
        is_tagged = true;
    }
}

PlantType Player::handle_mouse_released(Vector2i mousePos)
{
    if (is_tagged)
    {
        is_tagged = false;
        return plant_type;
    }
    return None;
}