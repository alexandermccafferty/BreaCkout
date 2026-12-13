#include"entity.h"
#include<SDL2/SDL.h>

//window and cell related variables must be global now so both objects and main can access them for spatial partioning pooling
//brick amount and grid width also need to be in here for bounce to do math
const int windowWidth = 750;
const int windowHeight = 800;
const int maxCellEntities = 20;
const int brickAmount = 75;
const int gridWidth = 15;
const int cellWidth = 75;
const int cellHeight = 80;
const int cellAmount = (windowWidth/cellWidth) * (windowHeight/cellHeight);


//axis-aligned bounding box collision detection: this will be used a lot in the future
//this won't be inline for the ROR project, but I wanted to practice it here since it makes sense scope-wise
inline bool aabbCheck(const Entity& a, const Entity& b){
    return a.x < b.x + b.w   //is left edge of a less more left than right edge of b?
    && a.x + a.w > b.x       //is right edge of a more right than left edge of b?
    && a.y < b.y + b.h       //is top edge of a higher than bottom edge of b? (+y is down with SDL2, but if it were flipped logic would hold)
    && a.y + a.h > b.y;      //is bottom edge of a lower than top edge of b?
}                            //if all are true, objects are colliding. if any false, there is space between the 2, no collision possible.

class Brick : public Entity{
    public:
        Brick();
        void setLocation(int index, int width);
        static void decrementBrick();
        SDL_Rect rectangle;
        static int getActive();
        static void resetActive();
    private:
        int yOffset; //to push bricks off of top of screen
        int brickGap; //space between the bricks
        static int activeBricks;
};
class Player : public Entity{
    public:
        Player(int xStart, int yStart);
        SDL_Rect sprite;
        void move(int windowLeft, int windowRight);
};

struct CollisionData {
    float time;
    float tx;
    float ty;
};

class Ball : public Entity{
    public:
        //going to need to do vector math for ball when colliding with paddle.
        //velocities will have to change based on angles, but speed should remain constant
        float speed;
        float angle;
        float radianNum;
        //player reference to do paddle + spawn math
        Ball(const Player& player);
        //to track previous location for collision math
        float prevX;
        float prevY;
        SDL_Rect ballSprite;
        bool move(int windowLeft, int windowRight, int windowTop, int windowBottom, const Player& player, Brick* cellMap[cellAmount][maxCellEntities], const Brick* brickGrid);
        CollisionData getCollisionTime(const Brick& brick);
        void bounce(Brick& brick, const Brick* brickGrid, float tx, float ty);
};