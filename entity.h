//for this project, all classes will inherit entity. this is suboptimal but ok for the small scope of this specific code
//for future projects and ultimately the ROR remake, compositional class building will be implemented for strict optimization
//structs are public by default. Entity will be used by lots of other things, so it makes sense for it to be a struct
struct Entity {
    bool active;
    float x, y;       //position
    float vx, vy;    //velocity in either direction
    float h, w;     //height and width of hitbox (since this game is all rectangles, hitboxes and sprites will align directly)
};                 //don't these comments look so cool like this