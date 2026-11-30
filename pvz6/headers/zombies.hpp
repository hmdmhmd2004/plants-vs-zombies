#include "base_zombie.hpp"



class NormalZombie : public Zombie {
public:
    NormalZombie(int x, int y, int line);
    void update();
private:
    int cur_zom = 0;
};

// class BigZombie : Zombie {
// public:
//     BigZombie(int x, int y, int line);
//     void update();
// private:
//     int cur_zom = 0;
// };

class BigZombie : public Zombie {
public:
    BigZombie(int x, int y, int line);
    void update();
private:
    int cur_zom = 0;
};