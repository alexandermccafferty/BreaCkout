#include<iostream>
#include"gameObjects.h"

void setColor(int row, SDL_Renderer* renderer){
    switch (row)
    {
    case 0:
        SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
        break;
    case 1:
        SDL_SetRenderDrawColor(renderer, 255, 128, 0, 255);
        break;
    case 2:
        SDL_SetRenderDrawColor(renderer, 255, 255, 0, 255);
        break;
    case 3:
        SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);
        break;
    case 4:
        SDL_SetRenderDrawColor(renderer, 0, 128, 255, 255);
        break;
    default:
        break;
    }
}

int main(int argc, char* argv[]){
    SDL_Window* window = nullptr;
    SDL_Renderer* renderer = nullptr;

    SDL_Init(SDL_INIT_EVERYTHING);

    window = SDL_CreateWindow("Test", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 750, 800, 0);
    renderer = SDL_CreateRenderer(window, -1, 0);

    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);

    const int gridWidth = 15;
    const int brickAmount = 75;
    Brick* brickGrid = new Brick[brickAmount];

    //render all bricks
    for(int i = 0; i < brickAmount; i++){
        brickGrid[i] = Brick();
        brickGrid[i].setLocation(i, gridWidth);
        setColor((i/gridWidth), renderer);
        SDL_RenderFillRect(renderer, &brickGrid[i].rectangle);
    }

    SDL_RenderPresent(renderer);
    SDL_Delay(5000);

    return 0;
}