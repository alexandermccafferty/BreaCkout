#include<iostream>
#include<SDL2/SDL.h>

int main(int argc, char* argv[]){
    std::cout << "Compiled";
    SDL_Window* window = nullptr;
    SDL_Renderer* renderer = nullptr;

    SDL_Init(SDL_INIT_EVERYTHING);

    window = SDL_CreateWindow("Test", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 500, 500, 0);
    renderer = SDL_CreateRenderer(window, -1, 0);

    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);
    
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderDrawPoint(renderer, 250, 250);

    SDL_Rect rectangle;
    rectangle.w = 200;
    rectangle.h = 100;
    rectangle.x = 0;
    rectangle.y = 0;

    SDL_RenderDrawRect(renderer, &rectangle);

    SDL_RenderPresent(renderer);
    SDL_Delay(5000);

    return 0;
}