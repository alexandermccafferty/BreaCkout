#include<iostream>
#include"gameObjects.h"

int main(int argc, char* argv[]){
    std::cout << "Compiled";
    SDL_Window* window = nullptr;
    SDL_Renderer* renderer = nullptr;

    SDL_Init(SDL_INIT_EVERYTHING);

    window = SDL_CreateWindow("Test", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 750, 800, 0);
    renderer = SDL_CreateRenderer(window, -1, 0);

    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);
    
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderDrawPoint(renderer, 250, 250);

    Brick brick1 = Brick();
    Brick brick2 = Brick();
    Brick brick3 = Brick();

    brick1.setLocation(4, 3);
    brick2.setLocation(5, 3);
    brick3.setLocation(6,3);
    SDL_RenderDrawRect(renderer, &brick1.rectangle);
    SDL_RenderDrawRect(renderer, &brick2.rectangle);
    SDL_RenderDrawRect(renderer, &brick3.rectangle);

    SDL_RenderPresent(renderer);
    SDL_Delay(5000);

    return 0;
}