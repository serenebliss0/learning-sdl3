#include <iostream>
#include <SDL3/SDL.h>
#include<SDL3/SDL_main.h>

using namespace std;

int main(int argc, char** argv){

    int score = 100;
    int lives = 3;
    float speed = 10.0f;

    score+=50;
    lives--;
    speed*=2;

    SDL_Log(
        "Score: %d \nLives: %d \nSpeed: %.1f", score, lives, speed
    );

    return 0;
}