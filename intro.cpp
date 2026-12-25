#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <iostream>

//A few constants here and there

const int WINDOW_WIDTH = 800;
const int WINDOW_HEIGHT = 600;

//pointer to like an array of strings i guess 
//char**
int main(int argc, char* argv[]){

    if(!SDL_Init(SDL_INIT_VIDEO)){
        //video covers window creation and display func
        std::cout << "SDL Init failed: " << SDL_GetError() << '\n';
        return -1;
    }

    SDL_Window* window = SDL_CreateWindow("Welcome!", WINDOW_WIDTH, WINDOW_HEIGHT, 0);

    if(!window){
        std::cout << "Window Creation failed" << SDL_GetError() << '\n';
        SDL_Quit();
        return -1;
    }

    //now how do we render stuff inside our window?
    SDL_Renderer* renderer = SDL_CreateRenderer(window, NULL);

    if(!renderer){
        std::cout << "Could not create renderer" << SDL_GetError() << '\n';
        SDL_DestroyWindow(window);
        SDL_Quit();
        return -1;
    }

    bool isRunning = true;
    SDL_Event event; //create event
    //An event is something that happens while the program is running

    while(isRunning){
        while(SDL_PollEvent(&event)){
            //poll checks whether there are pending events to process
            if(event.type == SDL_EVENT_QUIT){
                std::cout << "Closing window now!" << '\n';
                isRunning = false;
            }
        }

        SDL_SetRenderDrawColor(renderer, 30,30,50,255);
        SDL_RenderClear(renderer);
        SDL_RenderPresent(renderer);
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}