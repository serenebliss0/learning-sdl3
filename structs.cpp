#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <iostream>
#include <ctime>
#include <cstdlib>

using namespace std;

const char* windowName = "Uhhh. Structures";
const int WINDOW_WIDTH = 1280;
const int WINDOW_HEIGHT = 720;

typedef struct{
    float x,y;
    float speed;
    int health;
    bool isAlive = true;
} Enemy;

bool initializeSDL(SDL_Window **window, SDL_Renderer **renderer, const char* windowName){
    if(!SDL_Init(SDL_INIT_VIDEO)){
        cout << "SDL couldn't be initialized! " << SDL_GetError();
        return false;
    }

    *window = SDL_CreateWindow(windowName, WINDOW_WIDTH, WINDOW_HEIGHT, 0);

    if(!*window){
        cout << "Window couldn't be created" << SDL_GetError();
        SDL_Quit();
        return false;
    }

    *renderer = SDL_CreateRenderer(*window, NULL);

    if(!*renderer){
        cout << "Renderer couldn't be created" << SDL_GetError();
        SDL_DestroyWindow(*window);
        SDL_Quit();
        return false;
    }

    return true;
}

int main(int argc, char** argv){
    SDL_Renderer *renderer;
    SDL_Window *window;

    initializeSDL(&window, &renderer, windowName);

    bool isRunning = true;
    SDL_Event event;

    Enemy goblin;

    goblin.x = rand() % (WINDOW_WIDTH - 50 + 1) + 50;
    goblin.y = rand() % (WINDOW_HEIGHT - 50 + 1) + 50;
    goblin.speed = 120.0f;
    goblin.health = 50;

    SDL_FRect enemyBox = {goblin.x, goblin.y, 80.0f, 80.0f};


    while(isRunning){
        enemyBox.y = goblin.y;
        
        while(SDL_PollEvent(&event)){
            if(event.type == SDL_EVENT_QUIT){
                isRunning = false;
            }
            else if(event.type == SDL_EVENT_KEY_UP){
                goblin.y-=goblin.speed;
            }
            else if(event.type == SDL_EVENT_KEY_DOWN){
                goblin.y+=goblin.speed;
            }
        }

        SDL_SetRenderDrawColor(renderer, 0,0,0,255);
        SDL_RenderClear(renderer);

        SDL_SetRenderDrawColor(renderer,255,255,255,255);
        SDL_RenderFillRect(renderer, &enemyBox);

        SDL_RenderPresent(renderer);
    }


    return 0;
}