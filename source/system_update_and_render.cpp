#include "system.hpp"

void System::update()
{
    mouse_width_scale = float(float(WIDTH) / float(window.getSize().x));
    mouse_height_scale = float(float(HEIGHT) / float(window.getSize().y));
    Vector2i pos = Mouse::getPosition(window);
    pos.x = int(float(pos.x) * mouse_width_scale);
    pos.y = int(float(pos.y) * mouse_height_scale);
    switch (state)
    {
    case (IN_GAME):
        update_in_game();
        break;
    case (PAUSE_MENU):
        break;
    case (MAIN_MENU):
        break;
    case (VICTORY_SCREEN):
        break;
    case (GAME_OVER_SCREEN):
        break;
    default:
        break;
    }
}

void System::render()
{
    window.clear();
    switch (state)
    {
    case (IN_GAME):
        render_in_game();
        break;
    case (PAUSE_MENU):
        break;
    case (MAIN_MENU):
        break;
    case (VICTORY_SCREEN):
        break;
    case (GAME_OVER_SCREEN):
        break;
    default:
        break;
    }
    window.display();
}

void System::render_in_game()
{
    window.draw(bg_sprite);
    for (auto _plant : plants)
    {
        _plant->render(window);
    }
    for (int _line = 0; _line < 5; _line++)
    {
        for (auto _zombie : zombies)
        {
            if (_zombie->get_line() == _line)
            {
                _zombie->render(window);
            }
        }
    }
    for (auto _projectile : projectiles)
    {
        _projectile->render(window);
    }
    player->render(window);
    for (auto sun : suns)
    {
        sun->render(window);
    }
}

void System::update_in_game()
{
    Vector2i pos = Mouse::getPosition(window);
    pos.x = int(float(pos.x) * mouse_width_scale);
    pos.y = int(float(pos.y) * mouse_height_scale);
    handle_zombie_eating_plants();
    hande_spawning_zombies();
    update_plants();
    update_projectiles();
    update_zombies();
    handle_projectile_hit();
    handle_out_of_bounds();
    handle_sun_collect();
    handle_trash();
    if (player->update(pos))
    {
        generate_sun(NONE,SUN_SPAWN_HEIGHT, MOVABLE);
    }
    for (auto sun : suns)
    {
        sun->update();
    }
}

void System::update_plants()
{
    for (auto _plant : plants)
    {
        Sunflower *plant_s = dynamic_cast<Sunflower *>(_plant);
        if (plant_s != NULL)
        {
            if (plant_s->update())
            {
                generate_sun((int)_plant->get_sprite_position().x, (int)_plant->get_sprite_position().y, NOT_MOVABLE);
            }
        }
        Nut *plant_n = dynamic_cast<Nut *>(_plant);
        if (plant_n != NULL)
        {
            plant_n->update();
        }
        Pshooter *plant_p = dynamic_cast<Pshooter *>(_plant);
        if (plant_p != NULL)
        {
            if (plant_p->update(check_zombie_in_path(plant_p)))
            {
                generate_normal_projectile(plant_p->get_sprite_position(), plant_p->get_line());
            }
        }
        Icepshooter *plant_ip = dynamic_cast<Icepshooter *>(_plant);
        if (plant_ip != NULL)
        {
            if (plant_ip->update(check_zombie_in_path(plant_ip)))
            {
                generate_ice_projectile(plant_ip->get_sprite_position(), plant_ip->get_line());
            }
        }
    }
}

void System::update_projectiles()
{
    for (auto _projectile : projectiles)
    {
        NormalProjectile *n_projectile = dynamic_cast<NormalProjectile *>(_projectile);
        if (n_projectile != NULL)
        {
            n_projectile->update();
        }
        IceProjectile *i_projectile = dynamic_cast<IceProjectile *>(_projectile);
        if (i_projectile != NULL)
        {
            i_projectile->update();
        }
    }
}

void System::update_zombies()
{
    for (auto _zombie : zombies)
    {
        NormalZombie *normal_zombie = dynamic_cast<NormalZombie *>(_zombie);
        if (normal_zombie != NULL)
        {
            normal_zombie->update();
        }
        BigZombie *big_zombie = dynamic_cast<BigZombie *>(_zombie);
        if (big_zombie != NULL)
        {
            big_zombie->update();
        }
    }
}