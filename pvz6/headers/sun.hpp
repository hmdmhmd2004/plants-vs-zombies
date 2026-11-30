#include "global.hpp"

const int TIME_BETWEEN_NATURAL_SUN  = 10;
const int SUN_TIME_BETWEEN_MOVMENT = 50;
const int SUN_SPEED = 2;
const int SUN_WIDTH = 1000;
const int SUN_HEIGHT = 1000;
const int STOPING_RANGE = 200;
const int STARTING_RANGE = 300;
const int MAX_DISTANCE_FROM_PLANT = 20;
const int SUN_SPAWN_HEIGHT = 0;
const int START_OF_SUN_WIDTH = 300;
const int END_OF_SUN_WIDTH = 800;
const int MAX_X_CHANGE = 20;
const int STARTING_SUN = 50;
const float SUN_SCALE = 0.15;
const bool NOT_MOVABLE = false;
const bool MOVABLE = true;

class Sun {
public:
    Sun(int x, int y, bool _movable);
    void render(RenderWindow &window);
    void update();
    void change_to_collected() {collected = YES;}
    bool is_collected() {return collected;}
    bool contain(Vector2i pos) {return (sprite.getGlobalBounds().contains(Vector2f(pos.x,pos.y)));}
private:
    int change_x;
    bool x_change_positive;
    bool collected;
    Clock clock;
    bool movable;
    int speed;
    int height_to_stop;
    Vector2i pos;
    Sprite sprite;
    Texture texture;
};