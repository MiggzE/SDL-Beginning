#include<iostream>
#include<SDL3/SDL.h>
using namespace std;

void cleanup(SDL_Window *window){
    SDL_DestroyWindow(window);
    SDL_Quit();
}

int main(){

    printf("Initializing SDL.\n");
    
    /* Initialize defaults, Video and Audio */
    if((SDL_Init(SDL_INIT_VIDEO|SDL_INIT_AUDIO)==-1)) { 
        printf("Could not initialize SDL: %s.\n", SDL_GetError());
        exit(-1);
    }

    printf("SDL initialized.\n");

    int width = 800;
    int height = 600;

    SDL_Window *window = SDL_CreateWindow("First Window", width, height, 0);

    printf("Quiting SDL.\n");
    
    /* Shutdown all subsystems */
    cleanup(window);
    
    printf("Quiting....\n");

    exit(0);

    return 0;
}