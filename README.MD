**BreaC++out:**

This is the second project in my 3DS development progression. Through this project, I aimed to learn deeper class structure + game states, custom optimized collisions, SDL2 usage.

**Functionality:** It's Breakout. Use arrow keys or a d to move, break all the bricks and hit the top wall to win. Ball can only hit one brick per frame, and ricochet angle changes based on where on the paddle you hit. Use space to select an option on the retry menu.
Particularly important code segments for functionality:
Array:
- Used 1-d array for bricks and spatial partitioning, using index math such as y = i/gridWidth (truncation makes that work) and x = i%gridWidth, to save on memory complexity, keep it contiguous, and make lookups faster. 

- Collisions:
Collisions were implemented using a spatial partitioning system and AABB math. The spatial partitioning aims to reduce the amount of more complicated collision checks the program performs by pooling collidable objects using more simple math. As a result of this, the colliding object can do the more complex collision math only in the cell(s) it currently occupies, improving performance.
All bricks were pre-placed into their respective cells, and stayed there since they don't move. I handled an object being within multiple cells by using the mentioned index math to find its y and x range, then going through its x range for each y and inserting the pointer to the cell corresponding to each loop.
The actual collision math was done using a delta time comparison sort of thing. To start, I kept the previous location of the ball updated along with the current.
When colliding, the ball would use its previous position to measure the (x distance to brick)/(x velocity) and similarly for y. I then compared the times to either boundary. The boundary it crosses second would be the one it bounces off of. I decided to keep it consistent and check for the y bounce condition, and then make the x bounce the else across all cases.
This math, however, assumed that the ball started fully outside the brick. This introduces my first bug and fix. The bug was that the ball's previous position could be well within the x boundary of the block, but very close to the bottom. This should of course bounce off the bottom since we're already past the point where we could have bounced off of the x boundary, but my math saw this as x being further away, therefore crossing it second, and triggering a false x bounce. To fix this, I added a condition to see if the ball's previous position had already crossed the x boundary. If so, a y bounce is the only option.
The second bug came from ties. I let ties default to x bounces, however failed to consider that this could lead to the ball hitting the exact boundary between 2 blocks, defaulting to an x bounce off of the first one, knocking out the second along with it and bouncing after that fact in the wrong direction. The same thing could also happen with y directions. To fix this, I checked to see if the target had an active neighbor in the desired x and y bounce directions. If so, it would force a bounce against (and into the open space away from) the neighbor(s) instead.
The cool thing about this solution is that, because of the walls, it cannot check a non-existent x index. For example, checking the index after the 75th (bottom right) brick would require you to approach it from its right side, moving left. But to do that you would have to be beyond the wall, which is not allowed. The y index does however need to be checked.

**What I learned**:
- How to use SDL2 for real-time visual and text output and user input.
- How to make a live game loop for real time (to-do for next project: proper delta time. SDL_Delay uses real time, but calculations are still done on a CPU time basis, leading to potential variability in time were performance to fall behind)
- How to make a 2-d collisions system (including Spatial Partitioning and Axis Aligned Bounding Boxes)
- How to make 2d tile structures with 1d arrays
- Inline function usage
- Class inheritance in C++
- Library usage with CMake
- How to get a user specific file path for assets

**Next Steps**
- Next project will be a basic platformer that will use SDL to render images and sprites, proper delta time game calculation, as well as a full handmade tilemap (no game engine).
- This project will also be the first to be ported onto the 3DS, using the 3DS Devkit (devKitARM) with SDL2

**Learning Resources and AI Disclaimer**
- **AI was not used to generate any code. Whenever asking a question, AI was explicitly instructed to not recommend code. It provided only math help (more detail below) because as much as I like trig I am not perfect.**
- Collision and paddle math was my own doing, but I did use an AI along with the debugger to help me catch the tie with conflicting neighbor case. Code to fix this case was my own.
- AI recommended this project to learn SDL2 and game loop basics, and gave a set of requirements based on my 3ds goals (such as precise memory allocation and clean exit, similarly to the matrix project). It will, once I finish writing this, grade this project based on those specifications.
- Throughout this progression, I have been watching videos from TheCherno on YouTube's C++ playlist to learn the basics.
- Used SDL2 documentation for functions, and read Stack Overflow for some specifics, like how to use SDL_ttf for text and how exactly PollEvent works.
- Some online resources (videos and articles) on how AABB's and Spatial Partitioning work and how they improve performance.