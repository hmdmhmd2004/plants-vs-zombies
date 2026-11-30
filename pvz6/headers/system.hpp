#include "levels.hpp"

enum State {
    IN_GAME,
    PAUSE_MENU,
    MAIN_MENU,
    VICTORY_SCREEN,
    GAME_OVER_SCREEN,
    EXIT
};

class System {
public :
    System(int width, int height);
    void run();
    RenderWindow window;
private :
    Clock clock;
    Levels levels;
    Level level;
    int selected_level = FIRST_LEVEL;
    float mouse_width_scale = 1;
    float mouse_height_scale = 1;
    Player* player = new Player();
    vector<Plant*> plants;
    vector<Zombie*> zombies;
    vector<Projectile*> projectiles;
    vector<Sun*> suns;
    vector<Plant*> trash_plants;
    vector<Zombie*> trash_zombies;
    vector<Projectile*> trash_projectiles;
    vector<Sun*> trash_suns;
    State state;
    Texture bg_texture;
    Sprite bg_sprite;
    Audio audio;
    PlantsLocation plants_location[NUMBER_OF_WIDTH_TILES][NUMBER_OF_HEIGHT_TILES];

    void handle_projectile_hit();
    void handle_zombie_eating_plants();
    void handle_out_of_bounds();
    void handle_trash();

    int check_zombie_in_path(Plant* plant);
    void generate_normal_projectile(Vector2f pos, int line);
    void generate_ice_projectile(Vector2f pos, int line);
    void generate_sun(int x, int y, bool movable);
    void create_plants_location();
    void handle_planting(Vector2i pos);
    void update();
    void update_in_game();
    void update_plants();
    void update_projectiles();
    void update_zombies();
    void hande_spawning_zombies();
    void handle_sun_collect();
    void render();
    void render_in_game();
    void handle_events();
    void handle_mouse_pressed(Event event);
    void handle_mouse_released(Event event);
    void handle_key_pressed(Event event);
};