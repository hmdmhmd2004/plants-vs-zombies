#include "levels.hpp"

Levels::Levels() {
    int time_intervals[N_OF_TIME_INTEVALS];
    for (int t = BASIC_TIME_INTEVAL, i = 0; i < N_OF_TIME_INTEVALS; i++, t -= DECREASING_TIME_INTEVAL) {
        time_intervals[i] = t;
    }
    Level level1;
    level1.zombie_entrance.push_back({PREPARATION_TIME,NOSpawning});
    for (int i = 0; i < N_OF_TIME_INTEVALS; i++) {
        level1.zombie_entrance.push_back({time_intervals[i], BZombie});
    }
    level.push_back(level1);
}

Level::Level() {
    clock.restart();
}

Level Levels::select_level(int selected_level) {
    return level[selected_level];
}

ZombieType Level::check_zombie_spawn() {
    if (last_zombie_spawned == LEVEL_STARTED) {
        clock.restart();
        last_zombie_spawned += NEXT;
        return NOSpawning;
    }
    Time elapsed = clock.getElapsedTime();
    if (last_zombie_spawned >= zombie_entrance.size()) return Finished;
    if (elapsed.asMilliseconds() >= zombie_entrance[last_zombie_spawned].time) {
        clock.restart();
        last_zombie_spawned += NEXT;
        return zombie_entrance[last_zombie_spawned-1].zombie_type;
    }
    return NOSpawning;
}