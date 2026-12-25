#include <SDL3/SDL.h>
#include<SDL3/SDL_main.h>

int main(int argc, char** argv){
    const int WINDOW_WIDTH = 1280;
    const int WINDOW_HEIGHT = 720;

    int centerX = WINDOW_WIDTH / 2;
    int centerY = WINDOW_HEIGHT / 2;

    SDL_Log(
        "Midpoint is (%d, %d)\nCenter X: %d, \nCenter Y: %d", centerX, centerY, centerX, centerY
    );

}