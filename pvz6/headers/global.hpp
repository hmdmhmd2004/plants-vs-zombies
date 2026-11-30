#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <SFML/System.hpp>
#include <time.h>

using namespace sf;
using namespace std;

const int WIDTH = 1080;
const int HEIGHT = 600;
const int NUMBER_OF_WIDTH_TILES = 9;
const int NUMBER_OF_HEIGHT_TILES = 5;
const int DELTA_X = 80;
const int DELTA_Y = 98;
const int X0 = 294;
const int Y0 = 130;
const int NONE = 0;
const int ZERO = 0;
const int ONE = 1;
const int NEXT = 1;
const int NUMBER_OF_LINES = 5;
const int SPAWN_WIDTH = 1100;
const float HALF = 0.5;
const string PICS_PATH = "./files/texture/";
const string AUDIO_PATH = "./files/audio/";
const string FONTS_PATH = "./files/font/";
const string BZOMBIE_PATH = "./files/texture/Big_zombie/";
const string BZOMBIE_SMASH_PATH = "./files/texture/New_zam/";
const bool NO = false;
const bool YES = true;

struct PlantsLocation {
    bool is_occupied;
    Vector2i center;
};