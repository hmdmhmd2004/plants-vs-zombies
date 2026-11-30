#include "music.hpp"

const int PS_PT_WIDTH = 34;
const int PS_PT_HEIGHT = 31;
const int PROJECTILE_DELTA_X = 50;
const int PROJECTILE_DELTA_Y = 5;
const int NORMAL_PROJECTILE_DAMAGE = 10;

const int PROJECTILE_SPEED = 1;

class Projectile
{
public:
    void render(RenderWindow &window);
    virtual void update() = 0;
    int get_line();
    bool check_has_hit();
    FloatRect get_rect();
    int get_damage() { return damage; }
    void change_has_hit() { has_hit = YES; }
    int get_width() {return sprite.getPosition().x;}
protected:
    int damage;
    int line;
    Sprite sprite;
    bool has_hit = NO;
    Clock clock;
    Texture texture;
    Vector2i pos;
    int cur_rect = 0;
};

class NormalProjectile : public Projectile
{
public:
    NormalProjectile(int x, int y, int line);
    void update();
};

class IceProjectile : public Projectile
{
public:
    IceProjectile(int x, int y, int line);
    void update();
};