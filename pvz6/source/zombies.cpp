#include "zombies.hpp"


NormalZombie::NormalZombie(int x, int y, int _line)
{
    hp = NORMAL_ZOMBIE_HEALTH;
    damage = NORMAL_ZOMBIE_DAMAGE;
    movment_speed = NORMAL_ZOMBIE_SPEED;
    pos.x = x - ZOMBIE_WIDTH / 20 - 20;
    pos.y = y - ZOMBIE_HEIGHT / 20 - 20;
    line = _line;
    int i = STARTING_NORMAL_ZOMBIE_TEXTURE;
    for (int text = 0; text < 31; text++)
    {
        Texture temp;
        texture.push_back(temp);
        if (!texture[text].loadFromFile(PICS_PATH + "ezgif-frame-0" + to_string(i) + "_prev_ui.png"))
        {
            return;
        }
        i++;
    }
    i = STARTING_NORMAL_ZOMBIE_TEXTURE - ONE;
    for (int text = 0; text < 14; text++)
    {
        Texture temp;
        eating.push_back(temp);
        if (!eating[text].loadFromFile(PICS_PATH + "ezgif-frame-10" + to_string(i) + "_prev_ui.png"))
        {
            return;
        }
        i++;
    }
    sprite.setTexture(texture[STARTING_TEXTURE]);
    IntRect rect;
    rect.width = ZOMBIE_WIDTH;
    rect.height = ZOMBIE_HEIGHT;
    rect.top = 115;
    sprite.setScale(NORMAL_ZOMBIE_TEXTURE_SCALE, NORMAL_ZOMBIE_TEXTURE_SCALE);
    sprite.setPosition(pos.x, pos.y);
    sprite.setTextureRect(rect);
}

void NormalZombie::update()
{
    Time elapsed = clock.getElapsedTime();
    if (slowed_time_left != NONE)
    {
        time_between_animation = SLOWED_TOTAL_TIME;
    }
    else
    {
        time_between_animation = NORMAL_TOTAL_TIME;
    }
    if (elapsed.asMilliseconds() >= time_between_animation)
    {
        clock.restart();
        if (!is_eating)
        {
            pos.x -= movment_speed;
            cur_zom = (cur_zom + 1) % 30;
            sprite.setTexture(texture[cur_zom]);
            IntRect rect;
            rect.width = ZOMBIE_WIDTH;
            rect.height = ZOMBIE_HEIGHT;
            rect.top = 115;
            sprite.setScale(NORMAL_ZOMBIE_TEXTURE_SCALE, NORMAL_ZOMBIE_TEXTURE_SCALE);
            sprite.setTextureRect(rect);
            sprite.setPosition(pos.x, pos.y);
        }
        else
        {
            plant->take_damage(damage);
            cur_zom = (cur_zom + 1) % 14;
            sprite.setTexture(eating[cur_zom]);
            IntRect rect;
            rect.width = ZOMBIE_WIDTH;
            rect.height = ZOMBIE_HEIGHT;
            rect.top = 100;
            sprite.setScale(NORMAL_ZOMBIE_EATING_TEXTURE_SCALE, NORMAL_ZOMBIE_EATING_TEXTURE_SCALE);
            sprite.setTextureRect(rect);
            sprite.setPosition(pos.x, pos.y);
        }
        if (slowed_time_left != NONE)
        {
            slowed_time_left--;
            sprite.setColor(SLOWED_COLOR);
        }
        else
        {
            sprite.setColor(NORMAL_COLOR);
        }
    }
}

BigZombie::BigZombie(int x, int y, int _line)
{
    hp = BIG_ZOMBIE_HEALTH;
    damage = BIG_ZOMBIE_DAMAGE;
    movment_speed = BIG_ZOMBIE_SPEED;
    pos.x = x - BIG_ZOMBIE_WIDTH / 20;
    pos.y = y - BIG_ZOMBIE_HEIGHT / 20;
    line = _line;
    int i = STARTING_NORMAL_ZOMBIE_TEXTURE - ONE;
    for (int text = 0; text < 57; text++)
    {
        Texture temp;
        texture.push_back(temp);
        if (i != 2 && i != 6 && i != 57)
        {
            if (!texture[text].loadFromFile(BZOMBIE_PATH + "ezgif-frame-0" + to_string(i) + "-removebg-preview.png"))
            {
                return;
            }
        }
        else{
            text--;
        }
        i++;
    }
    i = STARTING_NORMAL_ZOMBIE_TEXTURE - ONE;
    for (int text = 0; text < 26; text++)
    {
        Texture temp;
        eating.push_back(temp);
        if (!eating[text].loadFromFile(BZOMBIE_SMASH_PATH + "ezgif-frame-0" + to_string(i) + "-removebg-preview.png"))
        {
            return;
        }
        i++;
    }
    sprite.setTexture(texture[STARTING_TEXTURE]);
    IntRect rect;
    rect.width = BIG_ZOMBIE_WIDTH;
    rect.height = BIG_ZOMBIE_DAMAGE;
    rect.top = 0;
    sprite.setScale(BIG_ZOMBIE_TEXTURE_SCALE, BIG_ZOMBIE_TEXTURE_SCALE);
    sprite.setPosition(pos.x, pos.y);
    sprite.setTextureRect(rect);
}

void BigZombie::update()
{
    Time elapsed = clock.getElapsedTime();
    if (slowed_time_left != NONE)
    {
        time_between_animation = SLOWED_TOTAL_TIME;
    }
    else
    {
        time_between_animation = NORMAL_TOTAL_TIME;
    }
    if (elapsed.asMilliseconds() >= time_between_animation)
    {
        clock.restart();
        if (!is_eating)
        {
            pos.x -= movment_speed;
            cur_zom = (cur_zom + 1) % 57;
            sprite.setTexture(texture[cur_zom]);
            IntRect rect;
            rect.width = BIG_ZOMBIE_WIDTH;
            rect.height = BIG_ZOMBIE_HEIGHT;
            rect.top = 0;
            sprite.setScale(BIG_ZOMBIE_TEXTURE_SCALE, BIG_ZOMBIE_TEXTURE_SCALE);
            sprite.setTextureRect(rect);
            sprite.setPosition(pos.x, pos.y);
        }
        else
        {
            plant->take_damage(damage);
            cur_zom = (cur_zom + 1) % 26;
            sprite.setTexture(eating[cur_zom]);
            IntRect rect;
            rect.width = BIG_ZOMBIE_WIDTH;
            rect.height = BIG_ZOMBIE_HEIGHT;
            rect.top = 70;
            rect.left = 50;
            sprite.setScale(BIG_ZOMBIE_EATING_TEXTURE_SCALE, BIG_ZOMBIE_EATING_TEXTURE_SCALE);
            sprite.setTextureRect(rect);
            sprite.setPosition(pos.x, pos.y);
        }
        if (slowed_time_left != NONE)
        {
            slowed_time_left--;
            sprite.setColor(SLOWED_COLOR);
        }
        else
        {
            sprite.setColor(NORMAL_COLOR);
        }
    }
}