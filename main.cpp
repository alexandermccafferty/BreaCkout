#include<iostream>
#include"gameObjects.h"
#include<SDL_ttf.h>
#include <filesystem>
#include <fstream>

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

//pass false for lose, true for win
//return 0 for exit, 1 for retry, 2 for no decision
bool reset(bool loseOrWin, SDL_Renderer* renderer, SDL_Window* window){
    bool running = true;
    bool retry = true;

    //get individual file path for fonts
    std::filesystem::path fontPath = std::filesystem::current_path().parent_path() / "fonts" / "comic.ttf";
    TTF_Font* textFont = TTF_OpenFont(fontPath.string().c_str(), 50);

    if (textFont == nullptr) {
        std::cout << "Font error: " << TTF_GetError() << "\nTried path: " << fontPath << std::endl;
        TTF_CloseFont(textFont);
        return 0;
    }
    
    //reset menu loop
    while(running){
        //PollEvent loop, similar to main
        SDL_Event event;
        while(SDL_PollEvent(&event)){
            if(event.type == SDL_QUIT){
                running = false;
                TTF_CloseFont(textFont);
                return false;
            }
            //Use SDL_KEYDOWN instead, to get OS hold down key delay window, making it feels more smooth
            //can use event.key.repeat = 0 to disable holding
            else if(event.type == SDL_KEYDOWN){
                if(event.key.keysym.scancode == SDL_SCANCODE_UP || event.key.keysym.scancode == SDL_SCANCODE_DOWN || event.key.keysym.scancode == SDL_SCANCODE_W || event.key.keysym.scancode == SDL_SCANCODE_S){
                    //retry true = retry, retry false = quit
                    retry = !retry;
                }
                //lock in the decision with space
                else if(event.key.keysym.scancode == SDL_SCANCODE_SPACE){
                    if(retry){
                        TTF_CloseFont(textFont);
                        return 1;
                    }
                    else{
                        TTF_CloseFont(textFont);
                        return 0;
                    }
                }
            }
        }

        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);

        //initialize text surface
        SDL_Surface* textSurface = nullptr;


        if(loseOrWin){
            textSurface = TTF_RenderText_Solid(textFont, "Your did it", {255, 255, 255});
        }
        else{
            textSurface = TTF_RenderText_Solid(textFont, "Lose :(", {255, 255, 255});
        }

        //turn text surface into drawable texture
        SDL_Texture* status = SDL_CreateTextureFromSurface(renderer, textSurface);
        //free texture when done
        SDL_FreeSurface(textSurface);

        SDL_Texture* retryText = nullptr;
        SDL_Texture* quitText = nullptr;
        //do the same create text surface into create texture process for retry and quit
        if(retry){
            //if retry is true, make it red
            textSurface = TTF_RenderText_Solid(textFont, "Retry", {255, 0, 0});
            retryText = SDL_CreateTextureFromSurface(renderer, textSurface);
            SDL_FreeSurface(textSurface);

            textSurface = TTF_RenderText_Solid(textFont, "Quit", {255, 255, 255});
            quitText = SDL_CreateTextureFromSurface(renderer, textSurface);
            SDL_FreeSurface(textSurface);
        }else{
            //if retry is false make quit red
            textSurface = TTF_RenderText_Solid(textFont, "Retry", {255, 255, 255});
            retryText = SDL_CreateTextureFromSurface(renderer, textSurface);
            SDL_FreeSurface(textSurface);

            textSurface = TTF_RenderText_Solid(textFont, "Quit", {255, 0, 0});
            quitText = SDL_CreateTextureFromSurface(renderer, textSurface);
            SDL_FreeSurface(textSurface);
        }

        //create and copy to all the text boxes
        SDL_Rect statusBox;
        statusBox.w = 300;
        statusBox.h = 200;
        statusBox.x = windowWidth/2 - statusBox.w/2;
        statusBox.y = 50;
        SDL_RenderCopy(renderer, status, NULL, &statusBox);

        SDL_Rect retryBox;
        retryBox.w = 200;
        retryBox.h = 125;
        retryBox.x = windowWidth/2 - retryBox.w/2;
        retryBox.y = statusBox.y + statusBox.h + 150;
        SDL_RenderCopy(renderer, retryText, NULL, &retryBox);

        SDL_Rect quitBox;
        quitBox.w = 200;
        quitBox.h = 125;
        quitBox.x = windowWidth/2 - quitBox.w/2;
        quitBox.y = retryBox.y + retryBox.h + 100;
        SDL_RenderCopy(renderer, quitText, NULL, &quitBox);

        SDL_RenderPresent(renderer);

        //free textures when done
        SDL_DestroyTexture(status);
        SDL_DestroyTexture(retryText);
        SDL_DestroyTexture(quitText);

        SDL_Delay(16);
    }
    //close font when done
    TTF_CloseFont(textFont);
    //default to a true return
    return true;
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


//MAIN FUNCTION
int main(int argc, char* argv[]){
    //create a pointer for a window object and a renderer object that draws to the window
    SDL_Window* window = nullptr;
    SDL_Renderer* renderer = nullptr;

    SDL_Init(SDL_INIT_EVERYTHING);
    TTF_Init();

    //give the window position and dimensions
    window = SDL_CreateWindow("BreaC++out", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, windowWidth, windowHeight, 0);
    //tell the renderer which window to render to
    renderer = SDL_CreateRenderer(window, -1, 0);

    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    //clears the entire screen with the current render color
    SDL_RenderClear(renderer);

    SDL_RenderPresent(renderer);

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
            //turn everything off and trigger lose
            ball.active = false;
            player.active = false;
            for(int i = 0; i < brickAmount; i++){
                brickGrid[i].active = false;
            }
            //false = loss, true = win
            int choice = reset(false, renderer, window);
            if(!choice){
                //quit
                running = false;
                delete[] brickGrid;
                SDL_DestroyRenderer(renderer);
                SDL_DestroyWindow(window);
                TTF_Quit();
                SDL_Quit();
                break;
            }
            else{
                //reset everything for retry
                player.active = true;
                ball.active = true;
                for(int i = 0; i < brickAmount; i++){
                    brickGrid[i].active = true;
                }
                //relocate player
                player.x = windowWidth/2 - player.w/2;
                player.sprite.x = player.x;
                //relocate ball
                ball.x = windowWidth/2 - ball.w/2;
                ball.y = player.y - ball.h;
                ball.ballSprite.x = ball.x;
                ball.ballSprite.y = ball.y;
                ball.angle = 45*ball.radianNum;
                ball.vx = std::cos(ball.angle) * ball.speed;
                ball.vy = std::sin(ball.angle) * -ball.speed;
                Brick::resetActive();
            }
        }
        drawAll(player, ball, brickGrid, brickAmount, gridWidth, renderer);
        if(Brick::getActive() == 0 && ball.y <= 0){
            //turn everything off and trigger win
            ball.active = false;
            player.active = false;
            for(int i = 0; i < brickAmount; i++){
                brickGrid[i].active = false;
            }
            //false = loss, true = win
            int choice = reset(true, renderer, window);
            if(!choice){
                //quit
                running = false;
                delete[] brickGrid;
                SDL_DestroyRenderer(renderer);
                SDL_DestroyWindow(window);
                TTF_Quit();
                SDL_Quit();
                break;
            }
            else{
                //reset everything for retry
                player.active = true;
                ball.active = true;
                for(int i = 0; i < brickAmount; i++){
                    brickGrid[i].active = true;
                }
                //relocate player
                player.x = windowWidth/2 - player.w/2;
                player.sprite.x = player.x;
                //relocate ball
                ball.x = windowWidth/2 - ball.w/2;
                ball.y = player.y - ball.h;
                ball.ballSprite.x = ball.x;
                ball.ballSprite.y = ball.y;
                ball.angle = 45*ball.radianNum;
                ball.vx = std::cos(ball.angle) * ball.speed;
                ball.vy = std::sin(ball.angle) * -ball.speed;
                Brick::resetActive();
            }
        }

        //Cap frame rate (~60 FPS)
        SDL_Delay(16);
    }
    delete[] brickGrid;
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    TTF_Quit();
    SDL_Quit();
    return 0;
}