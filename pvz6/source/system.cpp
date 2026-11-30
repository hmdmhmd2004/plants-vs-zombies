#include "system.hpp"
#include <iostream>

void System::create_plants_location()
{
    for (int i = 0; i < NUMBER_OF_WIDTH_TILES; i++)
    {
        for (int j = 0; j < NUMBER_OF_HEIGHT_TILES; j++)
        {
            plants_location[i][j].center = {X0 + i * DELTA_X, Y0 + DELTA_Y * j};
            plants_location[i][j].is_occupied = NO;
        }
    }
}

System::System(int width, int height)
{
    clock.restart();
    create_plants_location();
    window.create(VideoMode(width, height), "Plants Vs. Zombies", Style::Default);
    state = IN_GAME;
    if (!bg_texture.loadFromFile(PICS_PATH + "bg.png"))
    {
        return;
    }
    bg_sprite.setTexture(bg_texture);
}
void System::run()
{
    level = levels.select_level(selected_level);
    while (window.isOpen() && state != EXIT)
    {
        update();
        render();
        handle_events();
    }
    exit(0);
}

void System::handle_events()
{
    Event event;
    while (window.pollEvent(event))
    {
        // sf::Vector2i localPosition = sf::Mouse::getPosition(window);
        // cout << localPosition.x << " " << localPosition.y << endl;
        switch (event.type)
        {
        case (Event::KeyPressed):
            handle_key_pressed(event);
            break;
        case (Event::Closed):
            window.close();
            state = EXIT;
            break;
        case (Event::MouseButtonPressed):
            handle_mouse_pressed(event);
            break;
        case (Event::MouseButtonReleased):
            handle_mouse_released(event);
            break;
        default:
            break;
        }
    }
}

void System::handle_mouse_pressed(Event event)
{
    if (event.mouseButton.button == Mouse::Right)
    {
        return;
    }
    Vector2i pos = {event.mouseButton.x, event.mouseButton.y};
    pos.x = int(float(pos.x) * mouse_width_scale);
    pos.y = int(float(pos.y) * mouse_height_scale);
    switch (state)
    {
    case (IN_GAME):
        player->handle_mouse_pressed(pos);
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

void System::handle_mouse_released(Event event)
{
    if (event.mouseButton.button == Mouse::Right)
    {
        return;
    }
    Vector2i pos = {event.mouseButton.x, event.mouseButton.y};
    pos.x = int(float(pos.x) * mouse_width_scale);
    pos.y = int(float(pos.y) * mouse_height_scale);
    if (state == IN_GAME)
    {
        handle_planting(pos);
    }
    else
    {
        switch (state)
        {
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
}
void System::handle_key_pressed(Event event) {

}