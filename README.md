# TM225-0308_COS212_ConsoleSnakeGame
Practicing C++ with small arcade games is a good way to get used to it since all components must perform synchronously: input, coordinates on the grid, collision detection, and the loop that ticks in time. Snake is a classic game for such an assignment. Every turn it draws the snake's body into memory, then tests if the snake has bumped into a wall or snake, and it redraws the board at a rate sufficient to make it feel playable.
Most console programs in the beginning get the input from the user, but if they press Enter, the whole program stops. This is not possible for Snake, as the snake should move even if no key is being pressed. To overcome this, I used a non-blocking input poller, made the frame delay smaller as the score increases and used a text file to store the best score between runs.
I'm going to take you through the requirements and explain the structure of the code, the major components of the code, what I've tested on Windows, and areas where the current version can be improved.
_________________________________________________________________________________________________________________________________

g++ -std=c++17 -O2 SnakeGame.cpp -o SnakeGame.exe SnakeGame.exe

Compilation (Microsoft Visual Studio): Create an Empty C++ Console Project, add SnakeGame.cpp under Source Files, build in Release or Debug mode (Ctrl+Shift+B), and run without debugging (Ctrl+F5).
Gameplay Controls:
W / A / S / D: Steer up, left, down, or right (case-insensitive).
P: Toggle pause during active play.
X: Exit the current round (or exit from the Game Over screen).
R: Return to the main menu from the Game Over screen.
Data File: highscore.txt is read from and written to the same working directory as the compiled executable.
