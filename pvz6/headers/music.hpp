#include "sun.hpp"

class Audio {
public:
    Audio();
    void play_shoot();
    void stop_shoot();
    void play_splat();
    void stop_splat();
    void play_eating();
    void stop_eating();
    void play_gulp();
    void stop_gulp();
    void play_plant();
    void stop_plant();
    void set_audio();
    bool zombie_eating_audio_check() {return zombie_eating_audio;}
    void switch_zombie_eating_YES();
    void switch_zombie_eating_NO();
private:
    bool zombie_eating_audio;
    Music shoot;
    Music splat;
    Music eating;
    Music gulp;
    Music plant;
};