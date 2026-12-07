#include<iostream>
#include"gameObjects.h"
#include<SDL_ttf.h>

//set color based on row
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
    if(player.active){
        SDL_RenderFillRect(renderer, &player.sprite);
    }

    if(ball.active){
    SDL_RenderFillRect(renderer, &ball.ballSprite);
    }

    SDL_RenderPresent(renderer);
}

int main(int argc, char* argv[]){
    //create a pointer for a window object and a renderer object that draws to the window
    SDL_Window* window = nullptr;
    SDL_Renderer* renderer = nullptr;

    SDL_Init(SDL_INIT_EVERYTHING);

    //give the window position and dimensions
    window = SDL_CreateWindow("BreaC++out", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, windowWidth, windowHeight, 0);
    //tell the renderer which window to render to
    renderer = SDL_CreateRenderer(window, -1, 0);

    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    //clears the entire screen with the current render color
    SDL_RenderClear(renderer);

    TTF_Init();
    TTF_Font* textFont = TTF_OpenFont("C:/GitHub/Breakout/CPP-Breakout-Clone/fonts/comic.ttf", 50);
    if(textFont == nullptr){
    std::cout << "Font error: " << TTF_GetError() << std::endl;
    }

    SDL_Surface* textSurface = TTF_RenderText_Solid(textFont, "your did iT!!1!1", {255, 255, 255});
    SDL_Texture* textMessage = SDL_CreateTextureFromSurface(renderer, textSurface);

    SDL_Rect textBox;
    textBox.x = windowWidth/2;
    textBox.y = windowHeight/2;
    textBox.w = 200;
    textBox.h = 200;

    SDL_RenderCopy(renderer, textMessage, NULL, &textBox);

    SDL_RenderDrawRect(renderer, &textBox);

    SDL_RenderPresent(renderer);

    SDL_Delay(5000);

    //set limits and dimensions for the grid layout
    const int gridWidth = 15;
    const int brickAmount = 75;
    Brick* brickGrid = new Brick[brickAmount];

    //first array = cells, nested array = bricks within that cell
    Brick* cellMap[cellAmount][maxCellEntities] = {nullptr};

    //track which index in a given cell to insert to next
    int openCellIndeces[cellAmount];
    for(int i = 0; i < cellAmount; i ++){
        //they all start at 0
        openCellIndeces[i] = 0;
    }

    //render all bricks
    for(int i = 0; i < brickAmount; i++){
        brickGrid[i] = Brick();
        brickGrid[i].setLocation(i, gridWidth);
        setColor((i/gridWidth), renderer);
        SDL_RenderFillRect(renderer, &brickGrid[i].rectangle);
    }

    //put brick pointers into spatial partitioning cells
    //this only needs to be done once, since bricks do not move
    for(int i = 0; i < brickAmount; i++){
        //turn cell coordinates into index math
        //loop through all rows (y) that the brick takes up, then for each y, loop through each x it takes up
        //we can assume they take up a rectangular space because they're all rectangles
        Brick* currentBrick = &brickGrid[i];
        int minY = (*currentBrick).y/cellHeight;
        int maxY = ((*currentBrick).y + (*currentBrick).h - 1)/cellHeight;
        int minX = (*currentBrick).x/cellWidth;
        int maxX = ((*currentBrick).x + (*currentBrick).w - 1)/cellWidth;
        for(int j = minY; j < maxY + 1; j++){
            for(int k = minX; k < maxX + 1; k++){
                int cellIndex = j * (windowWidth / cellWidth) + k;
                cellMap[cellIndex][openCellIndeces[cellIndex]] = currentBrick;
                openCellIndeces[cellIndex]++;
            }
        }
    }

    //spawn player
    Player player = Player(windowWidth/2, windowHeight - 100);
    //spawn ball
    Ball ball = Ball(player);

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
    
        //update player and ball position, then draw everything
        //bricks are updated in the draw cycle if ball collides with them
        //this will probably be wrapped into an update all or something in larger projects
        player.move(0, windowWidth);
        if(!ball.move(0, windowWidth, 0, windowHeight, player, cellMap)){

        }
        drawAll(player, ball, brickGrid, brickAmount, gridWidth, renderer);

        //Cap frame rate (~60 FPS)
        SDL_Delay(16);
    }

    return 0;
}