#include "cards.hpp"

const int SLOW_TIME = 32;
const int SLOWED_TOTAL_TIME = 180;
const int NORMAL_TOTAL_TIME = 90;
const int NORMAL_ZOMBIE_SPEED = 2;
const int BIG_ZOMBIE_SPEED = 1;
const int ZOMBIE_WIDTH = 315;
const int ZOMBIE_HEIGHT = 1000;
const int BIG_ZOMBIE_WIDTH = 1000;
const int BIG_ZOMBIE_HEIGHT = 2000;
const int NORMAL_ZOMBIE_DAMAGE = 5;
const int BIG_ZOMBIE_DAMAGE = 10;
const int STARTING_NORMAL_ZOMBIE_TEXTURE = 2;
const float NORMAL_ZOMBIE_TEXTURE_SCALE = 0.3;
const float NORMAL_ZOMBIE_EATING_TEXTURE_SCALE = 0.28;
const float BIG_ZOMBIE_TEXTURE_SCALE = 0.32;
const float BIG_ZOMBIE_EATING_TEXTURE_SCALE = 0.40;
const int STARTING_TEXTURE = 0;
const int NORMAL_ZOMBIE_HEALTH = 100;
const int BIG_ZOMBIE_HEALTH = 500;



const sf::Color SLOWED_COLOR = sf::Color(150, 150, 255);

class Zombie
{
public:
    virtual ~Zombie();
    void render(RenderWindow &window);
    void slow_projectile_hit();
    FloatRect get_rect();
    Vector2f get_sprite_position();
    bool is_alive();
    int get_line();
    void take_damage(int damage_taken) { hp -= damage_taken; }
    void zombie_start_eating(Plant *plant);
    void zombie_check_finish_eating();
    bool is_zombie_eating();

protected:
    Sprite sprite;
    int hp;
    int damage;
    int line;
    int time_between_animation;
    int movment_speed;
    int slowed_time_left = 0;
    bool is_eating = false;
    Plant *plant;
    Clock clock;
    vector<Texture> texture;
    vector<Texture> eating;
    Vector2i pos;
};