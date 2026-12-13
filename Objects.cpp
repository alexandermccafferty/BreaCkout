//brick count will be 15 per row, screen width is 750, brick width of 50. height of 15 for now.
#include"gameObjects.h"
#include<cmath>
#include <algorithm>

int Brick::activeBricks = 75;

//default constructor
Brick::Brick(){
    active = true;
    w = 50;
    h = 15;
    yOffset = 150;
    brickGap = 2;
    rectangle.h = h - brickGap;
    rectangle.w = w - brickGap;
}

//set location of the brick based on index
void Brick::setLocation(int index, int gridWidth){
    //math to turn x and y positions into indexes
    //y works because c++ truncates ints
    x = ((index % gridWidth)*w);
    y = ((index/gridWidth)*h + yOffset);
    //set rectangle drawing position to this as well
    rectangle.x = x + brickGap/2;
    rectangle.y = y + brickGap/2;
}

//decrement global brick counter to reach a win condition
void Brick::decrementBrick(){
    activeBricks--;
}

int Brick::getActive(){
    return activeBricks;
}

void Brick::resetActive(){
    activeBricks = 75;
}



//PLAYER CLASS
Player::Player(int xStart, int yStart){
    active = true;
    h = 8;
    w = 100;
    //to make start position centered for good looking sake
    x = xStart - w/2;
    y = yStart - h/2;

    //only needs x velocity
    vx = 5;

    sprite.h = h;
    sprite.w = w;
    sprite.x = x;
    sprite.y = y;
}

void Player::move(int windowLeft, int windowRight){
    //SDL_GetKeyboardState gets the keyboard state event from the event state that SDL_PollEvent provided
    //this event state is stored within SDL's own state making it accessible in anything that includes SDL
    //any keys currently down are stored in the state as 1, and keys not down are 0
    //SDL_GetKeyboardState returns a pointer to an array containing the state (0 or 1) for each key
    const Uint8* state = SDL_GetKeyboardState(NULL);

    //the keyboard state array is indexed using SDL_SCANCODE_(desired key)
    //scancodes are based on the physical location on a qwerty layout, so other layouts, even if labeled differently, will return scancode w if they press the 2nd letter button
    if(state[SDL_SCANCODE_A] || state[SDL_SCANCODE_LEFT]){
        x -= vx;
        sprite.x -= vx;
    }
    if(state[SDL_SCANCODE_D] || state[SDL_SCANCODE_RIGHT]){
        x += vx;
        sprite.x += vx;
    }

    //screen bounds check
    if(x + w > windowRight){
        x = windowRight - w;
        sprite.x = windowRight - w;
    } else if(x < windowLeft){
        x = windowLeft;
        sprite.x = windowLeft;
    }
}



//BALL CLASS
Ball::Ball(const Player& player){
    //all things must spawn centered. no exceptions.
    active = true;
    speed = 8;
    radianNum = .0174533;
    angle = 45 * radianNum;
    vx = std::cos(angle) * speed;
    vy = std::sin(angle) * -speed;
    w = 12;
    h = 12;
    x = player.x + player.w/2 - w/2;
    y = player.y - h;
    //initial values for previous
    prevX = x;
    prevY = y;

    ballSprite.x = x;
    ballSprite.y = y;
    ballSprite.w = w;
    ballSprite.h = h;
}
//get earliest time to collide with a given brick
CollisionData Ball::getCollisionTime(const Brick& brick){
    float tx = 2;
    float ty = 2;
    //check horizontal time
    if(vx > 0){
        tx = (brick.x - (prevX + w))/vx;
    } else if (vx < 0){
        tx = ((brick.x + brick.w) - prevX)/vx;
    }

    //check vertical time
    if(vy > 0){
        ty = (brick.y - (prevY + h))/vy;
    } else if(vy < 0){
        ty = ((brick.y + brick.h) - prevY)/vy;
    }

    //return all collision data, time being whatever it hit second due to our collision logic
    return {std::max(tx, ty), tx, ty};
}

//move and check bounds + collisions
bool Ball::move(int windowLeft, int windowRight, int windowTop, int windowBottom, const Player& player, Brick* cellMap[cellAmount][maxCellEntities], const Brick* brickGrid){
    if(active){
        prevX = x;
        prevY = y;
        x += vx;
        y += vy;
        //clean up sprite drawing by rounding float positions to ints
        ballSprite.x = static_cast<int>(std::round(x));
        ballSprite.y = static_cast<int>(std::round(y));

        //wall checks
        if(x < windowLeft){
            x = windowLeft;
            ballSprite.x = windowLeft;
            vx = -vx;
        } else if (x + w > windowRight){
            x = windowRight - w;
            ballSprite.x = windowRight - w;
            vx = - vx;
        }
        //top check
        if(y < windowTop){
            y = windowTop;
            ballSprite.y = windowTop;
            vy = -vy;
        }
        //add lose case for bottom
        if(y + h >= windowBottom){
            y = windowBottom - h;
            return false;
        }

        //paddle check
        if(aabbCheck(*this, player)){
            y = player.y - h;
            ballSprite.y = y;
            //get center of ball and paddle
            float ballCenter = x + w/2;
            float paddleCenter = player.x + player.w/2;
            //get distance between ball and paddle, absolute value
            float distanceRatio = std::abs(ballCenter - paddleCenter)/(player.w/2);
            //angle can be anywhere from 60-15
            float maxAngle = 60;
            float angleRange = 45;

            //angle calculations, change based on distance from center, convert to radians (roughly)
            float angle = (maxAngle - distanceRatio*angleRange) * radianNum;

            //if on right of paddle go right, if on left go left
            if (ballCenter > paddleCenter) {
                vx = std::cos(angle)*speed;
            } else {
                vx = -std::cos(angle)*speed;
            }

            //set y velocity to maintain vector speed
            vy = -std::sin(angle) * speed;
        }

        //basically the same logic as checking what cells a brick is in
        //check what cells the ball overlaps, check all bricks in those cells
        int minY = y/cellHeight;
        int maxY = (y + h - 1)/cellHeight;
        int minX = x/cellWidth;
        int maxX = (x + w - 1)/cellWidth;
        //2 so that the first number is guaranteed to be under it
        float lowestTime = 2;
        Brick* closestBrick = nullptr;
        float tempTime = 0;
        float tempX = 0;
        float tempY = 0;

        //loop through all y cells ball overlaps
        for(int i = minY; i < maxY + 1; i++){
            //for each y cell, loop through each x cell ball overlaps
            for(int j = minX; j < maxX + 1; j++){
                //loop through each entity in the current cell
                for(int k = 0; k < maxCellEntities; k++){
                    //get a tracker for the index of the current cell
                    int cellIndex = i * (windowWidth / cellWidth) + j;
                    //for each brick in the current cell, see if it is active and if we overlap it
                    if(cellMap[cellIndex][k] != nullptr && (*cellMap[cellIndex][k]).active && aabbCheck(*this, *cellMap[cellIndex][k])){
                        //if we overlap a brick, get how long it would take for us to hit it
                        tempTime = getCollisionTime(*cellMap[cellIndex][k]).time;
                        //keep replacing lowestTime for each brick we collide with this frame
                        if(tempTime < lowestTime){
                            lowestTime = tempTime;
                            tempX = getCollisionTime(*cellMap[cellIndex][k]).tx;
                            tempY = getCollisionTime(*cellMap[cellIndex][k]).ty;
                            closestBrick = cellMap[cellIndex][k];
                        }
                    }
                }
            }
        }
        if(closestBrick != nullptr){
            bounce(*closestBrick, brickGrid, tempX, tempY);
        }
        return true;
    }
    else{
        return false;
    }
}


//too complicated for a comment, this will be written about in detail in readme
void Ball::bounce(Brick& brick, const Brick* brickGrid, float tx, float ty){
    Brick* xNeighbor = nullptr;
    Brick* yNeighbor = nullptr;
    
    //tie (hitting corner of checked brick)
    //use a small buffer to account for floating point trig math (AI suggested this when grading my revised collision system)
    if(std::abs(tx - ty) < 0.001f){
        //get neighbors
        //x neighbor will never need a bounds check, walls prevent that case from happening
        if(vx > 0){
            xNeighbor = &brick - 1;
        }
        else{
            xNeighbor = &brick + 1;
        }

        //y does need to be checked
        if(vy > 0){
            //subtracting brickGrid (pointer to start of array) from brick pointer gives us the index of that poiner, allowing us to bounds check
            //check if brick's index is >= gridWidth, so that we don't subtract out of bounds
            if(&brick - brickGrid >= gridWidth){
                yNeighbor = &brick - gridWidth;
            }
        }
        else{
            //check if index of brick is above the bottom row. if it isn't we can't have a brick below it
            if(&brick - brickGrid < brickAmount - gridWidth){
                yNeighbor = &brick + gridWidth;
            }
        }

        //if a neighbor is active, make it inactive and bounce opposite of which neighbor it was (x or y)
        if((*xNeighbor).y == brick.y && (*xNeighbor).active){
            if(vy > 0){
                y = brick.y - h;
            } else{
                y = brick.y + brick.h;
            }
            ballSprite.y = static_cast<int>(std::round(y));
            vy = -vy;
            (*xNeighbor).active = false;
            Brick::decrementBrick();
        }
        if(yNeighbor != nullptr && (*yNeighbor).active){
            if(vx > 0){
                x = brick.x - w;
            } else{
                x = brick.x + brick.w;
            }
            ballSprite.x = static_cast<int>(std::round(x));
            vx = -vx;
            (*yNeighbor).active = false;
            Brick::decrementBrick();
        }
        //if no neighbors are active, do a reverse in both directions and deactivate brick instead of the neighbors
        else if((yNeighbor == nullptr || !(*yNeighbor).active) && (!(*xNeighbor).active || (*xNeighbor).y != brick.y)){
            if(vx > 0){
                x = brick.x - w;
            } else{
                x = brick.x + brick.w;
            }
            ballSprite.x = static_cast<int>(std::round(x));
            vx = -vx;

            if(vy > 0){
                y = brick.y - h;
            } else{
                y = brick.y + brick.h;
            }
            ballSprite.y = static_cast<int>(std::round(y));
            vy = -vy;
            brick.active = false;
            Brick::decrementBrick();
        }
    }
    else if(tx > ty){
        //going right
        if(vx > 0){
            x = brick.x - w;
            vx = -vx;
            ballSprite.x = static_cast<int>(std::round(x));
            brick.active = false;
            Brick::decrementBrick();
        }
        else{
            x = brick.x + brick.w;
            vx = -vx;
            ballSprite.x = static_cast<int>(std::round(x));
            brick.active = false;
            Brick::decrementBrick();
        }
    }
    //going down
    else if(tx < ty){
        if(vy > 0){
            y = brick.y - h;
            vy = -vy;
            ballSprite.y = static_cast<int>(std::round(y));
            brick.active = false;
            Brick::decrementBrick();
        }
        else{
            y = brick.y + brick.h;
            vy = -vy;
            ballSprite.y = static_cast<int>(std::round(y));
            brick.active = false;
            Brick::decrementBrick();
        }
    }
}