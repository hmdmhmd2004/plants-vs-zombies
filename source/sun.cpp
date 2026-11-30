#include "sun.hpp"

Sun::Sun(int x, int y, bool _movable)
{
    change_x = ZERO;
    x_change_positive = NO;
    collected = NO;
    pos.x = x;
    pos.y = y;
    speed = SUN_SPEED;
    movable = _movable;
    if (!texture.loadFromFile(PICS_PATH + "sun.png"))
    {
        return;
    }
    sprite.setTexture(texture);
    IntRect rect;
    rect.width = SUN_WIDTH;
    rect.height = SUN_HEIGHT;
    sprite.setScale(SUN_SCALE, SUN_SCALE);
    sprite.setPosition(pos.x, pos.y);
    sprite.setTextureRect(rect);
    if (movable)
    {
        srand(time(0) + clock.getElapsedTime().asMicroseconds());
        height_to_stop = rand() % STOPING_RANGE + STARTING_RANGE;
    }
}

void Sun::render(RenderWindow &window)
{
    window.draw(sprite);
}

void Sun::update()
{
    Time elapsed = clock.getElapsedTime();
    if (elapsed.asMilliseconds() >= SUN_TIME_BETWEEN_MOVMENT)
    {
        clock.restart();
        if (movable)
        {
            pos.y += speed;
            if (x_change_positive)
            {
                change_x += ONE;
            }
            else
            {
                change_x -= ONE;
            }
            if (abs(change_x) == MAX_X_CHANGE)
            {
                x_change_positive = !x_change_positive;
            }
        }
        if (pos.y >= height_to_stop)
        {
            movable = NO;
        }
        sprite.setPosition(pos.x + change_x, pos.y);
    }
}