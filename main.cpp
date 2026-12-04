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

//draw player, active bricks, and ball (once ball is done)
void drawAll(const Player& player, const Ball& ball, Brick* brickGrid, int brickAmount, int gridWidth, SDL_Renderer* renderer){
    SDL_SetRenderDrawColor(renderer, 0, 0 ,0, 255);
    SDL_RenderClear(renderer);

    for(int i = 0; i < brickAmount; i++){
        if(brickGrid[i].active){
            setColor((i/gridWidth), renderer);
            SDL_RenderFillRect(renderer, &brickGrid[i].rectangle);
        }
    }

    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderFillRect(renderer, &player.sprite);

    SDL_RenderFillRect(renderer, &ball.ballSprite);

    SDL_RenderPresent(renderer);
}

int main(int argc, char* argv[]){
    //create a pointer for a window object and a renderer object that draws to the window
    SDL_Window* window = nullptr;
    SDL_Renderer* renderer = nullptr;
    int windowWidth = 750;
    int windowHeight = 800;
    //cells for spatial partitioning method
    int cellWidth = 75;
    int cellHeight = 80;
    int cellAmount = (windowWidth/cellWidth) * (windowHeight/cellHeight);

    SDL_Init(SDL_INIT_EVERYTHING);

    //give the window position and dimensions
    window = SDL_CreateWindow("BreaC++kout", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, windowWidth, windowHeight, 0);
    //tell the renderer which window to render to
    renderer = SDL_CreateRenderer(window, -1, 0);

    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    //clears the entire screen with the current render color
    SDL_RenderClear(renderer);

    const int gridWidth = 15;
    const int brickAmount = 75;
    Brick* brickGrid = new Brick[brickAmount];
    Brick* cellMap[cellAmount];

    //render all bricks
    for(int i = 0; i < brickAmount; i++){
        brickGrid[i] = Brick();
        brickGrid[i].setLocation(i, gridWidth);
        setColor((i/gridWidth), renderer);
        SDL_RenderFillRect(renderer, &brickGrid[i].rectangle);
    }

    //put brick pointers into spatial partitioning cells
    for(int i = 0; i < brickAmount; i++){

    }

    //spawn player
    Player player = Player(windowWidth/2, windowHeight - 100);
    //draw player
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderFillRect(renderer, &player.sprite);

    //spawn ball
    Ball ball = Ball(player);
    //draw ball
    SDL_RenderFillRect(renderer, &ball.ballSprite);

    //draws to the window everything you have queued up for the renderer
    SDL_RenderPresent(renderer);

    //GAME LOOP
    bool running = true;
    //this is where events are stored
    SDL_Event event;

    while(running){
        //"Pumps" the event queue, meaning it grabs all current input from the OS
        //returns events, like keyboard state or hitting the close window button, to be read
        //putting it in a while loop means it goes until it gets everything currently in the queue
        while(SDL_PollEvent(&event)){
            if(event.type == SDL_QUIT){
                running = false;
            }
        }
    
        player.move(0, windowWidth);
        ball.move(0, windowWidth, 0, windowHeight, player);
        drawAll(player, ball, brickGrid, brickAmount, gridWidth, renderer);

        //Cap frame rate (~60 FPS)
        SDL_Delay(16);
    }

    return 0;
}