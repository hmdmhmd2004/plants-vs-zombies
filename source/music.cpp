#include "music.hpp"

Audio::Audio() {
    zombie_eating_audio = NO;
    if (!shoot.openFromFile(AUDIO_PATH + "throw.ogg")) {
        return;   
    }
    if (!splat.openFromFile(AUDIO_PATH + "splat.ogg")) {
        return;   
    }
    if (!eating.openFromFile(AUDIO_PATH + "chomp.ogg")) {
        return;   
    }
    if (!gulp.openFromFile(AUDIO_PATH + "gulp.ogg")) {
        return;
    }
    if (!plant.openFromFile(AUDIO_PATH + "plant2.ogg")) {
        return;   
    }
}

void Audio::set_audio() {
    if (!shoot.openFromFile(AUDIO_PATH + "throw.ogg")) {
        return;   
    }
    if (!splat.openFromFile(AUDIO_PATH + "splat.ogg")) {
        return;   
    }
    if (!gulp.openFromFile(AUDIO_PATH + "gulp.ogg")) {
        return;   
    }
    if (!eating.openFromFile(AUDIO_PATH + "chomp.ogg")) {
        return;   
    }
    if (!plant.openFromFile(AUDIO_PATH + "plant2.ogg")) {
        return;   
    }

}

void Audio::switch_zombie_eating_YES() {
    zombie_eating_audio = YES;
}

void Audio::switch_zombie_eating_NO() {
    zombie_eating_audio = NO;
}

void Audio::play_shoot() {
    stop_shoot();
    shoot.play();
}

void Audio::play_splat() {
    stop_splat();
    splat.play();
}

void Audio::play_eating() {
    eating.setLoop(true);
    eating.play();
}

void Audio::play_gulp() {
    gulp.play();
}

void Audio::play_plant() {
    stop_plant();
    plant.play();
}

void Audio::stop_eating() {
    eating.stop();
}

void Audio::stop_shoot() {
    shoot.stop();
}

void Audio::stop_splat() {
    splat.stop();
}

void Audio::stop_gulp() {
    gulp.stop();
}

void Audio::stop_plant() {
    plant.stop();
}