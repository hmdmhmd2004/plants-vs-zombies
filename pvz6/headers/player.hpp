#include "zombies.hpp"

class Player{
public:
    Player();
    void render(RenderWindow &window);
    bool update(Vector2i pos);
    void handle_mouse_pressed(Vector2i pos);
    PlantType handle_mouse_released(Vector2i pos);
    Vector2i get_projectile_pos();
    void set_cooldown(PlantType plant_type) {cards[0]->set_cooldown(plant_type);}
    void increase_sun(int increase_sun) {sun += increase_sun;}
private:
    int sun;
    int sun_time;
    Clock clock;
    vector<Cards*> cards;
    Sprite sprite;
    PlantType plant_type;
    Texture texture_sf;
    Texture texture_ps;
    Texture texture_ips;
    Texture texture_n;
    IntRect rect;
    Vector2i pos;
    bool is_tagged = false;
    void fix_position();
};