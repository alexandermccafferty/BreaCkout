//brick count will be 15 per row, screen width is 750, brick width of 50. height of 15 for now.
#include"gameObjects.h"

int Brick::activeBricks = 75;

//default constructor
Brick::Brick(){
    w = 50;
    h = 15;
    yOffset = 100;
    rectangle.h = h;
    rectangle.w = w;
}

//set location of the brick based on index
void Brick::setLocation(int index, int gridWidth){
    //math to turn x and y positions into indexes
    //y works because c++ truncates ints
    x = ((index % gridWidth)*w);
    y = ((index/gridWidth)*h + yOffset);
    //set rectangle drawing position to this as well
    rectangle.x = x;
    rectangle.y = y;
}

//decrement global brick counter to reach a win condition
void Brick::decrementBrick(){
    activeBricks--;
}