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
    printf("Initializing SDL.\n");
    if((SDL_Init(SDL_INIT_VIDEO|SDL_INIT_AUDIO)==-1)) { 
        printf("Could not initialize SDL: %s.\n", SDL_GetError());
        exit(-1);
    }

    int width;
    int height;
    SDLState state; 
    SDL_DisplayID display = SDL_GetPrimaryDisplay();
    const SDL_DisplayMode *mode = SDL_GetCurrentDisplayMode(display);
    float speedMulti;

    printf("SDL initialized.\n");

    if(mode != nullptr){
        width = mode->w;
        height = mode->h;
    }
    else{
        printf("no display\n");
        return 0;
    }
    speedMulti = 0.5;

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

    SDL_FRect rect = {100, 100, 100, 100};
    const bool *keystates = SDL_GetKeyboardState(NULL);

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
        }
        SDL_SetRenderDrawColor(state.renderer, 255, 255, 255, 255);
        SDL_RenderClear(state.renderer);
        SDL_SetRenderDrawColor(state.renderer, 255, 0, 0, 255);
        SDL_RenderFillRect(state.renderer, &rect);
        if(keystates[SDL_SCANCODE_A]){
            rect.x -= 1 * speedMulti;
        }
        if(keystates[SDL_SCANCODE_D]){
            rect.x += 1 * speedMulti;
        }
        if(keystates[SDL_SCANCODE_W]){
            rect.y -= 1 * speedMulti;
        }
        if(keystates[SDL_SCANCODE_S]){
            rect.y += 1 * speedMulti;
        }



        SDL_RenderPresent(state.renderer);
    }

    printf("Quiting SDL.\n");
    
    /* Shutdown all subsystems */
    cleanup(state);
    
    printf("Quiting....\n");

    exit(0);

    return 0;
}