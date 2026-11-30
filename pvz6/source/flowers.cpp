#include "flowers.hpp"
#include <iostream>

Sunflower::Sunflower(int x, int y, int _line, int _column)
{
    time_from_last_sun = SUN_INTERVAL - FIRST_SUN_INTERVAL;
    hp = FLOWER_HEALTH;
    line = _line;
    column = _column;
    pos.x = x - SF_WIDTH / 2;
    pos.y = y - SF_HEIGHT / 2;
    if (!texture.loadFromFile(PICS_PATH + "sunflower.png"))
    {
        return;
    }
    sprite.setTexture(texture);
    sprite.setScale(1, 1);
    IntRect rect;
    rect.width = SF_WIDTH;
    rect.height = SF_HEIGHT;
    sprite.setPosition(pos.x, pos.y);
    sprite.setTextureRect(rect);
}

Pshooter::Pshooter(int x, int y, int _line, int _column)
{
    is_shooting = NO;
    hp = FLOWER_HEALTH;
    line = _line;
    column = _column;
    pos.x = x - PS_WIDTH / 2;
    pos.y = y - PS_HEIGHT / 2;
    if (!texture.loadFromFile(PICS_PATH + "pshooter.png"))
    {
        return;
    }
    if (!shooting.loadFromFile(PICS_PATH + "ps_shooting.png"))
    {
        return;
    }
    sprite.setTexture(texture);
    sprite.setScale(SCALE, SCALE);
    IntRect rect;
    rect.width = PS_WIDTH;
    rect.height = PS_HEIGHT;
    sprite.setPosition(pos.x, pos.y);
    sprite.setTextureRect(rect);
}

Icepshooter::Icepshooter(int x, int y, int _line, int _column)
{
    is_shooting = NO;
    hp = FLOWER_HEALTH;
    line = _line;
    column = _column;
    pos.x = x - IPS_WIDTH / 2;
    pos.y = y - IPS_HEIGHT / 2;
    if (!texture.loadFromFile(PICS_PATH + "icepshooter.png"))
    {
        return;
    }
    if (!shooting.loadFromFile(PICS_PATH + "ips_shooting.png"))
    {
        return;
    }
    sprite.setTexture(texture);
    sprite.setScale(SCALE, SCALE);
    IntRect rect;
    rect.width = IPS_WIDTH;
    rect.height = IPS_HEIGHT;
    sprite.setPosition(pos.x, pos.y);
    sprite.setTextureRect(rect);
}

Nut::Nut(int x, int y, int _line, int _column)
{
    hp = NUT_HEALTH;
    line = _line;
    column = _column;
    hp = NUT_HEALTH;
    pos.x = x - N_WIDTH / 2;
    pos.y = y - N_HEIGHT / 2;
    if (!healthy.loadFromFile(PICS_PATH + "nut.png"))
    {
        return;
    }
    if (!damaged.loadFromFile(PICS_PATH + "damaged_nut.png"))
    {
        return;
    }
    if (!super_damaged.loadFromFile(PICS_PATH + "super_damaged_nut.png"))
    {
        return;
    }
    sprite.setTexture(healthy);
    sprite.setScale(SCALE, SCALE);
    IntRect rect;
    rect.width = N_WIDTH;
    rect.height = N_HEIGHT;
    sprite.setPosition(pos.x, pos.y);
    sprite.setTextureRect(rect);
}

bool Sunflower::update()
{
    Time elapsed = clock.getElapsedTime();
    if (elapsed.asMilliseconds() >= 200)
    {
        clock.restart();
        cur_rect = (cur_rect + 1) % 6;
        IntRect rect;
        rect.width = SF_WIDTH;
        rect.height = SF_HEIGHT;
        rect.left = poses[cur_rect];
        sprite.setTextureRect(rect);
        sprite.setPosition(pos.x, pos.y);
        time_from_last_sun += ONE;
        if (time_from_last_sun == SUN_INTERVAL) {
            time_from_last_sun = ZERO;
            return true;
        }
    }
    return false;
}

bool Pshooter::update(int zombie_in_path)
{
    Time elapsed = clock.getElapsedTime();
    if (((time_from_last_shoot >= 2 && elapsed.asMilliseconds() >= 100) && zombie_in_path) && ((is_shooting == NO && cur_rect == 0) || is_shooting == YES))
    {
        if (cur_rect == 0)
        {
            sprite.setTexture(shooting);
            is_shooting = YES;
        }
        clock.restart();
        IntRect rect;
        rect.width = PS_WIDTH;
        rect.height = PS_HEIGHT;
        rect.left = shooting_poses[cur_rect];
        sprite.setTextureRect(rect);
        sprite.setPosition(pos.x, pos.y);
        cur_rect++;
        if (cur_rect == 2)
        {
            time_from_last_shoot = 0;
            cur_rect = 0;
            is_shooting = NO;
            return true;
        }
    }
    else if (elapsed.asMilliseconds() >= 200)
    {
        if (cur_rect == 0 && time_from_last_shoot == 0)
        {
            sprite.setTexture(texture);
        }
        clock.restart();
        if (cur_rect == 5)
            time_from_last_shoot++;
        cur_rect = (cur_rect + 1) % 6;
        IntRect rect;
        rect.width = PS_WIDTH;
        rect.height = PS_HEIGHT;
        rect.left = poses[cur_rect];
        sprite.setTextureRect(rect);
        sprite.setPosition(pos.x, pos.y);
    }
    return false;
}

bool Icepshooter::update(int zombie_in_path)
{
    Time elapsed = clock.getElapsedTime();
    if (((time_from_last_shoot >= 2 && elapsed.asMilliseconds() >= 100) && zombie_in_path) && ((is_shooting == NO && cur_rect == 0) || is_shooting == YES))
    {
        if (cur_rect == 0)
        {
            sprite.setTexture(shooting);
            is_shooting = YES;
        }
        clock.restart();
        IntRect rect;
        rect.width = IPS_WIDTH;
        rect.height = IPS_HEIGHT;
        rect.left = shooting_poses[cur_rect];
        sprite.setTextureRect(rect);
        sprite.setPosition(pos.x, pos.y);
        cur_rect++;
        if (cur_rect == 2)
        {
            time_from_last_shoot = 0;
            cur_rect = 0;
            is_shooting = NO;
            return true;
        }
    }
    else if (elapsed.asMilliseconds() >= 200)
    {
        if (cur_rect == 0 && time_from_last_shoot == 0)
        {
            sprite.setTexture(texture);
        }
        clock.restart();
        if (cur_rect == 5)
            time_from_last_shoot++;
        cur_rect = (cur_rect + 1) % 6;
        IntRect rect;
        rect.width = IPS_WIDTH;
        rect.height = IPS_HEIGHT;
        rect.left = poses[cur_rect];
        sprite.setTextureRect(rect);
        sprite.setPosition(pos.x, pos.y);
    }
    return false;
}

bool Nut::update()
{
    Time elapsed = clock.getElapsedTime();
    if (elapsed.asMilliseconds() >= 250)
    {
        clock.restart();
        if (hp <= NUT_HEALTH / 3)
        {
            sprite.setTexture(super_damaged);
        }
        else if (hp <= 2 * (NUT_HEALTH / 3))
        {
            sprite.setTexture(damaged);
        }
        else
        {
            sprite.setTexture(healthy);
        }
        cur_rect = (cur_rect + 1) % 4;
        IntRect rect;
        rect.width = N_WIDTH;
        rect.height = N_HEIGHT;
        rect.left = poses[cur_rect];
        sprite.setTextureRect(rect);
        sprite.setPosition(pos.x, pos.y);
    }
    return false;
}