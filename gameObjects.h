#include"entity.h"
#include<SDL2/SDL.h>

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

class Ball : public Entity{
    public:
        Ball(const Player& player);
        SDL_Rect ballSprite;
        void move(int windowLeft, int windowRight, int windowTop, int windowBottom, const Player& player /*,Brick* cellObjects*/);
};