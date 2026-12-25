#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <iostream>

using namespace std;

const int WINDOW_WIDTH = 1280;
const int WINDOW_HEIGHT = 720;
const char* WINDOW_TITLE = "Something";

float clamp(float val, float minVal = 0.0f, float maxVal = 1.0f) {
    if (val < minVal) return minVal;
    if (val > maxVal) return maxVal;
    return val;
}

bool initializeSDL(SDL_Window **window, SDL_Renderer **renderer, const char* windowTitle){
    if(!SDL_Init(SDL_INIT_VIDEO)){
        cout << "Could not initialize SDL\n";
        return false;
    }

    *window = SDL_CreateWindow(windowTitle, WINDOW_WIDTH, WINDOW_HEIGHT, 0);

    if(!*window){
        cout << "Window creation failed!\n";
        SDL_Quit();
        return false;
    }

    *renderer = SDL_CreateRenderer(*window, NULL);

    if(!*renderer){
        cout << "Renderer Creation Failed!\n";
        SDL_DestroyWindow(*window);
        SDL_Quit();
        return false;
    }
    
    cout << "Window created successfully\n";
    return true;
}


int main(int argc, char** argv){

    float health = clamp(0.7f);
    SDL_Log("Health: %1f", health);

    SDL_Window *window;
    SDL_Renderer *renderer;

    if(!initializeSDL(&window, &renderer, WINDOW_TITLE)){
        return -1;
    }


    return 0;
}