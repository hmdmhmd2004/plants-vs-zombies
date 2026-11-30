#include "cards.hpp"

const int CARDS_WIDTH_POS = 5;
const int FIRST_HEIGHT_POS = 80;
const int DELTA_HEIGHT_POS = 100;
const int RECT_WIDTH = 72;
const int RECT_HEIGHT = 100;
const int COOLDOWN_FONT_SIZE = 60;
const float ADJUST_TEXT_X = 5;
const float NUT_SCALE = 4.2;
const float SF_SCALE = 1.12;
const sf::Color COOLDOWN_TEXTURE = sf::Color(100, 100, 100);

Cards::Cards()
{
    clock.restart();
    sf_current_cooldown = ZERO;
    p_current_cooldown = ZERO;
    ip_current_cooldown = ZERO;
    n_current_cooldown = ZERO;
    IntRect rect;
    rect.width = RECT_WIDTH * SF_SCALE;
    rect.height = RECT_HEIGHT * SF_SCALE;
    if (!texture_sf.loadFromFile(PICS_PATH + "sunflowericon.png"))
    {
        return;
    }
    sprite_sf.setTexture(texture_sf);
    sprite_sf.setScale(SF_SCALE, SF_SCALE);
    sprite_sf.setPosition(CARDS_WIDTH_POS, FIRST_HEIGHT_POS);
    sprite_sf.setTextureRect(rect);
    if (!texture_ps.loadFromFile(PICS_PATH + "pshootericon.png"))
    {
        return;
    }
    rect.width = RECT_WIDTH;
    rect.height = RECT_HEIGHT;
    sprite_ps.setTexture(texture_ps);
    sprite_ps.setScale(1, 1);
    sprite_ps.setPosition(CARDS_WIDTH_POS, FIRST_HEIGHT_POS + DELTA_HEIGHT_POS);
    sprite_ps.setTextureRect(rect);
    if (!texture_ips.loadFromFile(PICS_PATH + "icepshootericon.png"))
    {
        return;
    }
    sprite_ips.setTexture(texture_ips);
    sprite_ips.setScale(1, 1);
    sprite_ips.setPosition(CARDS_WIDTH_POS, FIRST_HEIGHT_POS + DELTA_HEIGHT_POS * 2);
    sprite_ips.setTextureRect(rect);
    if (!texture_n.loadFromFile(PICS_PATH + "nuticon.png"))
    {
        return;
    }
    rect.width = RECT_WIDTH * NUT_SCALE;
    rect.height = RECT_HEIGHT * NUT_SCALE;
    sprite_n.setTexture(texture_n);
    sprite_n.setScale(1 / (NUT_SCALE), 1 / (NUT_SCALE));
    sprite_n.setPosition(CARDS_WIDTH_POS, FIRST_HEIGHT_POS + DELTA_HEIGHT_POS * 3);
    sprite_n.setTextureRect(rect);
}

void Cards::render(RenderWindow &window)
{
    window.draw(sprite_sf);
    window.draw(sprite_ips);
    window.draw(sprite_ps);
    window.draw(sprite_n);
    Text text;
    Font font;
    if (sf_current_cooldown != ZERO)
    {
        if (!font.loadFromFile(FONTS_PATH + "normal2.ttf"))
        {
            return;
        }
        string cl = to_string(sf_current_cooldown);
        text.setString(cl);
        text.setCharacterSize(COOLDOWN_FONT_SIZE);
        text.setFont(font);
        text.setFillColor(sf::Color::Red);
        text.setPosition(sprite_sf.getPosition().x + ADJUST_TEXT_X, sprite_sf.getPosition().y);
        window.draw(text);
    }
    if (p_current_cooldown != ZERO)
    {
        if (!font.loadFromFile(FONTS_PATH + "normal2.ttf"))
        {
            return;
        }
        string cl = to_string(p_current_cooldown);
        text.setString(cl);
        text.setCharacterSize(COOLDOWN_FONT_SIZE);
        text.setFont(font);
        text.setFillColor(sf::Color::Red);
        text.setPosition(sprite_ps.getPosition().x + ADJUST_TEXT_X, sprite_ps.getPosition().y);
        window.draw(text);
    }
    if (ip_current_cooldown != ZERO)
    {
        if (!font.loadFromFile(FONTS_PATH + "normal2.ttf"))
        {
            return;
        }
        string cl = to_string(ip_current_cooldown);
        text.setString(cl);
        text.setCharacterSize(COOLDOWN_FONT_SIZE);
        text.setFont(font);
        text.setFillColor(sf::Color::Red);
        text.setPosition(sprite_ips.getPosition().x + ADJUST_TEXT_X, sprite_ips.getPosition().y);
        window.draw(text);
    }
    if (n_current_cooldown != ZERO)
    {
        if (!font.loadFromFile(FONTS_PATH + "normal2.ttf"))
        {
            return;
        }
        string cl = to_string(n_current_cooldown);
        text.setString(cl);
        text.setCharacterSize(COOLDOWN_FONT_SIZE);
        text.setFont(font);
        text.setFillColor(sf::Color::Red);
        text.setPosition(sprite_n.getPosition().x + ADJUST_TEXT_X, sprite_n.getPosition().y);
        window.draw(text);
    }
}

void Cards::set_cooldown(PlantType plant_type)
{
    if (plant_type == SunFlowerPlant)
    {
        sf_current_cooldown = sf_cooldown;
    }
    if (plant_type == PshooterPlant)
    {
        p_current_cooldown = p_cooldown;
    }
    if (plant_type == IcepshooterPlant)
    {
        ip_current_cooldown = ip_cooldown;
    }
    if (plant_type == NutPlant)
    {
        n_current_cooldown = n_cooldown;
    }
}

void Cards::update()
{
    Time elapsed = clock.getElapsedTime();
    if (elapsed.asSeconds() >= ONE)
    {
        clock.restart();
        sf_current_cooldown = max(ZERO, sf_current_cooldown - ONE);
        p_current_cooldown = max(ZERO, p_current_cooldown - ONE);
        ip_current_cooldown = max(ZERO, ip_current_cooldown - ONE);
        n_current_cooldown = max(ZERO, n_current_cooldown - ONE);
    }
    IntRect rect;
    rect.width = RECT_WIDTH * SF_SCALE;
    rect.height = RECT_HEIGHT * SF_SCALE;

    sprite_sf.setTexture(texture_sf);
    sprite_sf.setScale(SF_SCALE, SF_SCALE);
    sprite_sf.setPosition(CARDS_WIDTH_POS, FIRST_HEIGHT_POS);
    sprite_sf.setTextureRect(rect);

    rect.width = RECT_WIDTH;
    rect.height = RECT_HEIGHT;

    sprite_ps.setTexture(texture_ps);
    sprite_ps.setScale(1, 1);
    sprite_ps.setPosition(CARDS_WIDTH_POS, FIRST_HEIGHT_POS + DELTA_HEIGHT_POS);
    sprite_ps.setTextureRect(rect);

    sprite_ips.setTexture(texture_ips);
    sprite_ips.setScale(1, 1);
    sprite_ips.setPosition(CARDS_WIDTH_POS, FIRST_HEIGHT_POS + DELTA_HEIGHT_POS * 2);
    sprite_ips.setTextureRect(rect);

    rect.width = RECT_WIDTH * NUT_SCALE;
    rect.height = RECT_HEIGHT * NUT_SCALE;

    sprite_n.setTexture(texture_n);
    sprite_n.setScale(1 / (NUT_SCALE), 1 / (NUT_SCALE));
    sprite_n.setPosition(CARDS_WIDTH_POS, FIRST_HEIGHT_POS + DELTA_HEIGHT_POS * 3);
    sprite_n.setTextureRect(rect);

    sprite_sf.setColor(NORMAL_COLOR);
    sprite_ps.setColor(NORMAL_COLOR);
    sprite_ips.setColor(NORMAL_COLOR);
    sprite_n.setColor(NORMAL_COLOR);

    if (sf_current_cooldown != ZERO /*|| money < sf_price*/)
    {
        sprite_sf.setColor(COOLDOWN_TEXTURE);
        // if (sf_current_cooldown != ZERO)print number
    }
    if (p_current_cooldown != ZERO)
    {
        sprite_ps.setColor(COOLDOWN_TEXTURE);
    }
    if (ip_current_cooldown != ZERO)
    {
        sprite_ips.setColor(COOLDOWN_TEXTURE);
    }
    if (n_current_cooldown != ZERO)
    {
        sprite_n.setColor(COOLDOWN_TEXTURE);
    }
}

PlantType Cards::check_hit(Vector2i mouse_pos, int sun)
{
    Vector2f spritePos = sprite_sf.getPosition();
    Vector2f spriteSize = {sprite_sf.getTextureRect().width, sprite_sf.getTextureRect().height};
    if (mouse_pos.x >= spritePos.x && mouse_pos.x <= spritePos.x + spriteSize.x / SF_SCALE &&
        mouse_pos.y >= spritePos.y && mouse_pos.y <= spritePos.y + spriteSize.y / SF_SCALE)
    {
        if (sf_current_cooldown == ZERO)
            return SunFlowerPlant;
    }
    spritePos = sprite_ps.getPosition();
    spriteSize = {sprite_ps.getTextureRect().width, sprite_ps.getTextureRect().height};
    if (mouse_pos.x >= spritePos.x && mouse_pos.x <= spritePos.x + spriteSize.x &&
        mouse_pos.y >= spritePos.y && mouse_pos.y <= spritePos.y + spriteSize.y)
    {
        if (p_current_cooldown == ZERO)
            return PshooterPlant;
    }
    spritePos = sprite_ips.getPosition();
    spriteSize = {sprite_ips.getTextureRect().width, sprite_ips.getTextureRect().height};
    if (mouse_pos.x >= spritePos.x && mouse_pos.x <= spritePos.x + spriteSize.x &&
        mouse_pos.y >= spritePos.y && mouse_pos.y <= spritePos.y + spriteSize.y)
    {
        if (ip_current_cooldown == ZERO)
            return IcepshooterPlant;
    }
    spritePos = sprite_n.getPosition();
    spriteSize = {sprite_n.getTextureRect().width, sprite_n.getTextureRect().height};
    if (mouse_pos.x >= spritePos.x && mouse_pos.x <= spritePos.x + spriteSize.x / NUT_SCALE &&
        mouse_pos.y >= spritePos.y && mouse_pos.y <= spritePos.y + spriteSize.y / NUT_SCALE)
    {
        if (n_current_cooldown == ZERO)
            return NutPlant;
    }
    return None;
}