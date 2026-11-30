#include "player.hpp"

const int LEVEL_STARTED = -1;
const int FIRST_LEVEL = 0;
const int NO_ZOMBIE_SPAWNED = 0;
const int N_OF_TIME_INTEVALS = 10;
const int BASIC_TIME_INTEVAL = 2000;
const int DECREASING_TIME_INTEVAL = 100;
const int PREPARATION_TIME = 5000;

enum ZombieType {
    NZombie,
    BZombie,
    NOSpawning,
    Finished
};

struct ZombieEntrance
{
    int time;
    ZombieType zombie_type;
};


class Level {
public :
    Level();
    ZombieType check_zombie_spawn();
    vector<ZombieEntrance> zombie_entrance;
private:
    int last_zombie_spawned = LEVEL_STARTED;
    Clock clock;
};

class Levels {
public :
    Levels();
    Level select_level(int _select_level);
private :
    vector<Level> level;
};