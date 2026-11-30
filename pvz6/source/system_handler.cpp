#include "system.hpp"

void System::handle_projectile_hit()
{
    for (auto projectile : projectiles)
    {
        for (auto zombie : zombies)
        {
            if (zombie->get_line() == projectile->get_line())
            {
                if (!projectile->check_has_hit() && zombie->is_alive())
                {
                    FloatRect z_rect = zombie->get_rect();
                    FloatRect p_rect = projectile->get_rect();
                    if (z_rect.intersects(p_rect))
                    {
                        projectile->change_has_hit();
                        zombie->take_damage(projectile->get_damage());
                        IceProjectile *i_projectile = dynamic_cast<IceProjectile *>(projectile);
                        if (i_projectile != NULL)
                        {
                            zombie->slow_projectile_hit();
                        }
                        trash_projectiles.push_back(projectile);
                        if (!zombie->is_alive())
                            trash_zombies.push_back(zombie);
                        audio.play_splat();
                    }
                }
            }
        }
    }
}

void System::handle_zombie_eating_plants()
{
    bool zombie_eating = false;
    for (auto plant : plants)
    {
        for (auto zombie : zombies)
        {
            if (zombie->get_line() == plant->get_line())
            {
                if (plant->is_alive() && zombie->is_alive())
                {
                    FloatRect z_rect = zombie->get_rect();
                    FloatRect p_rect = plant->get_rect();
                    if (z_rect.intersects(p_rect) && !zombie->is_zombie_eating())
                    {
                        zombie->zombie_start_eating(plant);
                    }
                }
            }
        }
    }
    for (auto zombie : zombies)
    {
        if (zombie->is_zombie_eating())
        {
            zombie->zombie_check_finish_eating();
            zombie_eating = YES;
        }
    }
    for (auto plant : plants)
    {
        if (!plant->is_alive())
        {
            audio.stop_gulp();
            audio.play_gulp();
            plants_location[plant->get_colomn()][plant->get_line()].is_occupied = NO;
            trash_plants.push_back(plant);
        }
    }
    if (!audio.zombie_eating_audio_check() && zombie_eating)
    {
        audio.switch_zombie_eating_YES();
        audio.play_eating();
    }
    if (audio.zombie_eating_audio_check() && !zombie_eating)
    {
        audio.switch_zombie_eating_NO();
        audio.stop_eating();
    }
}

void System::handle_trash()
{
    for (auto _projectile : trash_projectiles)
    {
        projectiles.erase(remove(projectiles.begin(), projectiles.end(), _projectile), projectiles.end());
        delete _projectile;
    }
    for (auto _plant : trash_plants)
    {
        plants.erase(remove(plants.begin(), plants.end(), _plant), plants.end());
        delete _plant;
    }
    for (auto _zombie : trash_zombies)
    {
        zombies.erase(remove(zombies.begin(), zombies.end(), _zombie), zombies.end());
        delete _zombie;
    }
    for (auto _sun : trash_suns)
    {
        suns.erase(remove(suns.begin(), suns.end(), _sun), suns.end());
        delete _sun;
    }
    trash_plants.clear();
    trash_projectiles.clear();
    trash_zombies.clear();
    trash_suns.clear();
}

void System::handle_out_of_bounds()
{
    for (auto projectile : projectiles)
    {
        if (projectile->get_width() > WIDTH)
        {
            trash_projectiles.push_back(projectile);
        }
    }
}

int System::check_zombie_in_path(Plant *plant)
{
    for (auto zombie : zombies)
    {
        if (zombie->get_line() == plant->get_line() && zombie->get_sprite_position().x >= plant->get_sprite_position().x)
        {
            return YES;
        }
    }
    return NONE;
}

void System::generate_normal_projectile(Vector2f pos, int _line)
{
    audio.stop_shoot();
    audio.play_shoot();
    NormalProjectile *n_projectile = new NormalProjectile(int(pos.x) + PROJECTILE_DELTA_X, int(pos.y) + PROJECTILE_DELTA_Y, _line);
    projectiles.push_back(n_projectile);
}

void System::generate_ice_projectile(Vector2f pos, int _line)
{
    audio.play_shoot();
    IceProjectile *i_projectile = new IceProjectile(int(pos.x) + PROJECTILE_DELTA_X, int(pos.y) + PROJECTILE_DELTA_Y, _line);
    projectiles.push_back(i_projectile);
}

void System::generate_sun(int x, int y, bool movable)
{
    srand(time(0) + clock.getElapsedTime().asMicroseconds());
    if (!movable)
    {
        int random_location = rand() % MAX_DISTANCE_FROM_PLANT;
        int left_or_right = rand() % 2;
        int up_or_down = rand() % 2;
        if (left_or_right)
            x += random_location;
        else
            x -= random_location;
        if (up_or_down)
            y += random_location;
        else
            y -= random_location;
    }
    else
    {
        int location_x = rand() % (START_OF_SUN_WIDTH - END_OF_SUN_WIDTH) + START_OF_SUN_WIDTH;
        x = location_x;
    }
    Sun *sun = new Sun(x, y, movable);
    suns.push_back(sun);
}

void System::hande_spawning_zombies()
{
    ZombieType spawning_zombie = level.check_zombie_spawn();
    if (spawning_zombie != Finished && spawning_zombie != NOSpawning)
    {
        srand(time(0));
        int line = rand() % NUMBER_OF_LINES;
        if (spawning_zombie == NZombie)
        {
            zombies.push_back(new NormalZombie(SPAWN_WIDTH, plants_location[NONE][line].center.y, line));
        }
        if (spawning_zombie == BZombie)
        {
            zombies.push_back(new BigZombie(SPAWN_WIDTH, plants_location[NONE][line].center.y, line));
        }
    }
}

void System::handle_planting(Vector2i pos)
{
    PlantType plant_type = player->handle_mouse_released(pos);
    int plant_x, plant_y;
    bool can_plant = NO;
    if (plant_type != None)
    {
        for (int i = 0; i < 9 && !can_plant; i++)
        {
            for (int j = 0; j < 5 && !can_plant; j++)
            {
                if (!plants_location[i][j].is_occupied)
                {
                    if (abs(plants_location[i][j].center.x - pos.x) <= DELTA_X / 2 && abs(plants_location[i][j].center.y - pos.y) <= DELTA_Y / 2)
                    {
                        plants_location[i][j].is_occupied = YES;
                        can_plant = YES;
                        plant_x = i;
                        plant_y = j;
                    }
                }
            }
        }
    }
    if (can_plant)
    {
        audio.play_plant();
        if (plant_type == SunFlowerPlant)
        {
            plants.push_back(new Sunflower(plants_location[plant_x][plant_y].center.x, plants_location[plant_x][plant_y].center.y, plant_y, plant_x));
        }
        if (plant_type == PshooterPlant)
        {
            plants.push_back(new Pshooter(plants_location[plant_x][plant_y].center.x, plants_location[plant_x][plant_y].center.y, plant_y, plant_x));
        }
        if (plant_type == IcepshooterPlant)
        {
            plants.push_back(new Icepshooter(plants_location[plant_x][plant_y].center.x, plants_location[plant_x][plant_y].center.y, plant_y, plant_x));
        }
        if (plant_type == NutPlant)
        {
            plants.push_back(new Nut(plants_location[plant_x][plant_y].center.x, plants_location[plant_x][plant_y].center.y, plant_y, plant_x));
        }
        player->set_cooldown(plant_type);
    }
}

void System::handle_sun_collect() {
    Vector2i pos = Mouse::getPosition(window);
    pos.x = int(float(pos.x) * mouse_width_scale);
    pos.y = int(float(pos.y) * mouse_height_scale);
    for (auto sun : suns) {
        if (sun->contain(pos) && !sun->is_collected()) {
            sun->change_to_collected();
        }
    }
    for (auto sun : suns) {
        if (sun->is_collected()) {
            trash_suns.push_back(sun);
        }
    }
}
