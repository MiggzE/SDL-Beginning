#include<iostream>
#include<SDL3/SDL.h>
using namespace std;

struct SDLState{
    SDL_Window *window;
    SDL_Renderer *renderer;
};

void cleanup(SDLState state){
    SDL_DestroyRenderer(state.renderer);
    SDL_DestroyWindow(state.window);
    SDL_Quit();
}

int main(){

    SDLState state; 

    printf("Initializing SDL.\n");
    
    /* Initialize defaults, Video and Audio */
    if((SDL_Init(SDL_INIT_VIDEO|SDL_INIT_AUDIO)==-1)) { 
        printf("Could not initialize SDL: %s.\n", SDL_GetError());
        exit(-1);
    }

    printf("SDL initialized.\n");

    int width = 800;
    int height = 600;

    state.window = SDL_CreateWindow("First Window", width, height, 0);

    if(!state.window){
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR,"ERROR", "ERROR CREATING WINDOW", nullptr);
        cleanup(state);
        return 1;
    }

    state.renderer = SDL_CreateRenderer(state.window, nullptr);

    if(!state.renderer){
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR,"ERROR", "ERROR CREATING RENDERER", nullptr);
        cleanup(state);
        return 1; 
    }

    bool running = true; 
    while(running){
        SDL_Event event{0};
        while(SDL_PollEvent(&event)){
            switch (event.type){
                case SDL_EVENT_QUIT:{
                    running = false;
                    break; 
                }
            }
            SDL_SetRenderDrawColor(state.renderer,255,255,255,255);
            SDL_RenderClear(state.renderer);

            SDL_RenderPresent(state.renderer);
        }
    }

    printf("Quiting SDL.\n");
    
    /* Shutdown all subsystems */
    cleanup(state);
    
    printf("Quiting....\n");

    exit(0);

    return 0;
}