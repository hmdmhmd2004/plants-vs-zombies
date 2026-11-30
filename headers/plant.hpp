#include "projectiles.hpp"

class Plant {
public:
    virtual ~Plant();
    void render(RenderWindow& window);
    FloatRect get_rect();
    Vector2f get_sprite_position();
    bool is_alive();
    int get_line() {return line;}
    int get_colomn() {return column;}
    void take_damage(int damage_taken) {hp -= damage_taken;}
protected:
    bool is_shooting;
    int hp;
    int line;
    int column;
    Sprite sprite;
    Clock clock;
    Texture texture;
    Vector2i pos;
    int cur_rect = 0;
};