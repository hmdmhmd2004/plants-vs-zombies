#include "flowers.hpp"
#include<iostream>

const int sf_cooldown = 10;
const int p_cooldown = 10;
const int ip_cooldown = 10;
const int n_cooldown = 10;
const sf::Color NORMAL_COLOR = sf::Color(255, 255, 255);

enum PlantType
{
    SunFlowerPlant,
    PshooterPlant,
    IcepshooterPlant,
    NutPlant,
    None
};

class Cards
{
public:
    Cards();
    PlantType check_hit(Vector2i pos, int sun);
    void render(RenderWindow &window);
    void update();
    void set_cooldown(PlantType plant_type);
private:
    Clock clock;
    int sf_current_cooldown;
    int p_current_cooldown;
    int ip_current_cooldown;
    int n_current_cooldown;
    int sf_cooldown = 5;
    int p_cooldown = 10;
    int ip_cooldown = 15;
    int n_cooldown = 10;
    PlantType plant_type;
    Sprite sprite_sf;
    Texture texture_sf;
    Sprite sprite_ips;
    Texture texture_ips;
    Sprite sprite_ps;
    Texture texture_ps;
    Sprite sprite_n;
    Texture texture_n;
};