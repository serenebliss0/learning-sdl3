#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <vector>

using namespace std;

const int WINDOW_WIDTH = 1280;
const int WINDOW_HEIGHT = 720;
const char* WINDOW_TITLE = "Contiguous Memory...";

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

    //Draw some points

    float positionsX[5000];
    float positionsY[5000];


    //gen some points first
    for(int i = 0; i < 5000; i++){
            positionsX[i] = rand() % (WINDOW_WIDTH - 10 + 1) + 10;
            positionsY[i] = rand() % (WINDOW_HEIGHT - 10 + 1) + 10;
        }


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



        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 224);
        SDL_SetRenderScale(renderer, 1.15f, 1.15f);
        SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_ADD);
        for(int i = 0; i < 5000; i++){
            if(!SDL_RenderPoint(renderer, positionsX[i], positionsY[i])){
                cout << "Error! " << SDL_GetError();
            }
        }

        SDL_RenderPresent(renderer);
    }

    SDL_DestroyRenderer(renderer);
    renderer = nullptr;

    SDL_DestroyWindow(window);
    window = nullptr;
    
    return 0;
}