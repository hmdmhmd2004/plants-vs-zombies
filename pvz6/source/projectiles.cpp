#include "projectiles.hpp"

void Projectile::render(RenderWindow& window) {
    window.draw(sprite);
}

int Projectile::get_line() {
    return line;
}

FloatRect Projectile::get_rect() {
    return sprite.getGlobalBounds();
}

bool Projectile::check_has_hit() {
    return has_hit;
}

NormalProjectile::NormalProjectile(int x, int y, int _line) {
    damage = NORMAL_PROJECTILE_DAMAGE;
    line = _line;
    pos.x = x;
    pos.y = y;
    if (!texture.loadFromFile(PICS_PATH + "ps_pt.png")) {
        return;   
    }
    sprite.setTexture(texture);
    sprite.setScale(1,1);
    IntRect rect;
    rect.width = PS_PT_WIDTH;
    rect.height = PS_PT_HEIGHT;
    sprite.setPosition(pos.x,pos.y);
    sprite.setTextureRect(rect);
}

void NormalProjectile::update() {
    Time elapsed = clock.getElapsedTime();
    if(elapsed.asMilliseconds() >= 2) {
        pos.x+=PROJECTILE_SPEED;
        clock.restart();
        sprite.setTexture(texture);
        sprite.setScale(1,1);
        IntRect rect;
        rect.width = PS_PT_WIDTH;
        rect.height = PS_PT_HEIGHT;
        sprite.setPosition(pos.x,pos.y);
        sprite.setTextureRect(rect);
    }
}

IceProjectile::IceProjectile(int x, int y, int _line) {
    damage = NORMAL_PROJECTILE_DAMAGE;
    line = _line;
    pos.x = x;
    pos.y = y;
    if (!texture.loadFromFile(PICS_PATH + "ips_pt.png")) {
        return;   
    }
    sprite.setTexture(texture);
    sprite.setScale(1,1);
    IntRect rect;
    rect.width = PS_PT_WIDTH;
    rect.height = PS_PT_HEIGHT;
    sprite.setPosition(pos.x,pos.y);
    sprite.setTextureRect(rect);
}

void IceProjectile::update() {
    Time elapsed = clock.getElapsedTime();
    if(elapsed.asMilliseconds() >= 2) {
        pos.x+=PROJECTILE_SPEED;
        clock.restart();
        sprite.setTexture(texture);
        sprite.setScale(1,1);
        IntRect rect;
        rect.width = PS_PT_WIDTH;
        rect.height = PS_PT_HEIGHT;
        sprite.setPosition(pos.x,pos.y);
        sprite.setTextureRect(rect);
    }
}