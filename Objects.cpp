//brick count will be 15 per row, screen width is 750, brick width of 50. height of 15 for now.
#include"gameObjects.h"
#include<cmath>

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
float Ball::getCollisionTime(const Brick& brick){
    float tx = 2;
    float ty = 2;
    //check horizontal time
    if(vx > 0){
        
    }
}

//move and check bounds + collisions
bool Ball::move(int windowLeft, int windowRight, int windowTop, int windowBottom, const Player& player, Brick* cellMap[cellAmount][maxCellEntities]){
    if(active){
        prevX = x;
        prevY = y;
        x += vx;
        y += vy;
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

        for(int i = minY; i < maxY + 1; i++){
            for(int j = minX; j < maxX + 1; j++){
                for(int k = 0; k < maxCellEntities; k++){
                    int cellIndex = i * (windowWidth / cellWidth) + j;
                    if(cellMap[cellIndex][k] != nullptr && (*cellMap[cellIndex][k]).active && aabbCheck(*this, *cellMap[cellIndex][k])){
                        //IN HERE, ADD getCollisionTime() CHECK, AND BOUNCE OFF OF THE EARLIEST COLLISION TIME
                        bounce(*cellMap[cellIndex][k]);
                        return true;
                    }
                }
            }
        }
        return true;
    }
    else{
        return false;
    }
}

//ADD 3 WAY TIE FIX, ADJUST BOUNCE TO USE TX OR TY
//too complicated for a comment, this will be written about in detail in readme
void Ball::bounce(Brick& brick){
    //up right
    if(vx > 0 && vy < 0){
        //bouncing off of bottom of brick
        if(std::abs(((prevY - (brick.y + brick.h))/vy)) > std::abs((((brick.x - (prevX + w)))/vx)) || prevX + w > brick.x){
            y = brick.y + brick.h;
            ballSprite.y = y;
            vy = -vy;
        }
        //bounce off right side if its a side bounce or tied 
        else{
            //since we default to bounce sideways on tie, we need to check the case that we have a neighbor to our bounce direction and go down anyway
            //get address of neighbor in bounce direction and check if it is on the same y level and active
            Brick* neighbor = &brick - 1;
            if((*neighbor).y == brick.y && (*neighbor).active){
                y = brick.y + brick.h;
                ballSprite.y = y;
                vy = -vy;
            } else{
            x = brick.x - w;
            ballSprite.x = x;
            vx = -vx;
            }
        }
    }
    //down right
    else if(vx > 0 && vy > 0){
        //bouncing off of top of brick
        if(std::abs((((brick.y - (prevY + h)))/vy)) > std::abs(((brick.x - (prevX + w))/vx)) || prevX + w > brick.x){
            y = brick.y - h;
            ballSprite.y = y;
            vy = -vy;
        }
        //bounce off right side if its a side bounce or tied 
        else{
            Brick* neighbor = &brick - 1;
            if((*neighbor).y == brick.y && (*neighbor).active){
                y = brick.y - h;
                ballSprite.y = y;
                vy = -vy;
            } else{
            x = brick.x - w;
            ballSprite.x = x;
            vx = -vx;
            }
        }
    }
    //up left
    else if(vx < 0 && vy < 0){
        //bouncing off of bottom of brick
        if(std::abs((((prevY - (brick.y + brick.h)))/vy)) > std::abs(((prevX - (brick.x + brick.w)))/vx) || prevX < (brick.x + brick.w)){
            y = brick.y + brick.h;
            ballSprite.y = y;
            vy = -vy;
        }
        //bounce off left side if its a side bounce or tied 
        else{
            Brick* neighbor = &brick + 1;
            if((*neighbor).y == brick.y && (*neighbor).active){
                y = brick.y + brick.h;
                ballSprite.y = y;
                vy = -vy;
            } else{
            x = brick.x + brick.w;
            ballSprite.x = x;
            vx = -vx;
            }
        }
    }
    //down left
    else if(vx < 0 && vy > 0){
        //bouncing off of top of brick
        if(std::abs((((brick.y - (prevY + h)))/vy)) > std::abs(((prevX - (brick.x + brick.w)))/vx) || prevX < (brick.x + brick.w)){
            y = brick.y - h;
            ballSprite.y = y;
            vy = -vy;
        }
        //bounce off left side if its a side bounce or tied 
        else{
            Brick* neighbor = &brick + 1;
            if((*neighbor).y == brick.y && (*neighbor).active){
                y = brick.y - h;
                ballSprite.y = y;
                vy = -vy;
            } else{
            x = brick.x + brick.w;
            ballSprite.x = x;
            vx = -vx;
            }
        }
    }
    Brick::decrementBrick();
    brick.active = false;
}