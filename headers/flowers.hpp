#include "plant.hpp"

const int SF_WIDTH = 80;
const int SF_HEIGHT = 85;
const int PS_WIDTH = 95;
const int PS_HEIGHT = 96;
const int IPS_WIDTH = 104;
const int IPS_HEIGHT = 96;
const int N_WIDTH = 86;
const int N_HEIGHT = 92;
const float SCALE = 0.95;
const int NUT_HEALTH = 1500;
const int FLOWER_HEALTH = 100;
const int SUN_INTERVAL = 40;
const int FIRST_SUN_INTERVAL = 5;

class Sunflower : public Plant
{
public:
    Sunflower(int x, int y, int line, int column);
    bool update();

private:
    int time_from_last_sun;
    int poses[6] = {0, 102, 204, 306, 408, 510}; // 80 * 85, height = 0
};

class Pshooter : public Plant
{
public:
    Pshooter(int x, int y, int line, int column);
    bool update(int zombie_in_path);

private:
    Texture shooting;
    int poses[6] = {0, 110, 220, 330, 440, 550};
    int shooting_poses[3] = {0, 110, 220};
    int time_from_last_shoot = 2;
};

class Icepshooter : public Plant
{
public:
    Icepshooter(int x, int y, int line, int column);
    bool update(int zombie_in_path);

private:
    Texture shooting;
    Vector2i pos;
    int poses[6] = {0, 117, 234, 351, 468, 585};
    int shooting_poses[3] = {0, 113, 226};
    int time_from_last_shoot = 2;
};

class Nut : public Plant
{
public:
    Nut(int x, int y, int line, int column);
    bool update();

private:
    Texture healthy;
    Texture damaged;
    Texture super_damaged;
    int poses[4] = {0, 98, 198, 98};
};