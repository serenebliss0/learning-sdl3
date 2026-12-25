#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <iostream>
#include <cstdlib>
#include <ctime>

using namespace std;

const int WINDOW_WIDTH = 1280;
const int WINDOW_HEIGHT = 720;
const char* WINDOW_TITLE = "On and on and on again...";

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

    srand(time(nullptr));

    SDL_Window *window;
    SDL_Renderer *renderer;

    if(!initializeSDL(&window, &renderer, WINDOW_TITLE)){
        return -1;
    };

    bool running = true;
    SDL_Event event;

    int randomNumber = rand() % (100 - 10 + 1) + 10;
    cout << randomNumber << '\n';
    
    while(running){
        while(SDL_PollEvent(&event)){
            if(event.type == SDL_EVENT_QUIT){
                running = false;
            }
        }
        
        //clear -> draw -> present
        //do some rendering stuff
        SDL_SetRenderDrawColor(renderer, 20,20,40,255);
        SDL_RenderClear(renderer);

        //Draw some lines
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);

        for(int i = 0; i < randomNumber; i++){
            float x = (static_cast<float>(WINDOW_WIDTH) / randomNumber) * i;
            if(!SDL_RenderLine(renderer, x, 0, x, WINDOW_HEIGHT)){
                cout << "Error! " << SDL_GetError() << '\n';
            }
        }

        SDL_RenderPresent(renderer);
    }

    return 0;
}