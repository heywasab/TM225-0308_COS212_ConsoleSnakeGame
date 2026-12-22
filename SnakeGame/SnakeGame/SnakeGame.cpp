
#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <conio.h>
#include <windows.h>
#include <fstream>

using namespace std;


struct Point {
    int x;
    int y;
};


void setColor(int color) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}

class SnakeGame {
private:
    int width = 40;
    int height = 20;

    int score = 0;
    int highScore = 0;
    int delay = 150;

    bool gameOver = false;
    bool isPaused = false;

    Point food;
    vector<Point> snake;

    char direction = 'R';

public:

    SnakeGame() {
        loadHighScore();
        resetGame();
    }

    
    void resetGame() {
        score = 0;
        delay = 150;
        gameOver = false;
        isPaused = false;
        direction = 'R';

        snake.clear();

        Point head;
        head.x = width / 2;
        head.y = height / 2;

        snake.push_back(head);

        generateFood();
    }

    
    void loadHighScore() {
        ifstream file("highscore.txt");

        if (file.is_open()) {
            file >> highScore;
            file.close();
        }
        else {
            highScore = 0;
        }
    }

    
    void saveHighScore() {
        if (score > highScore) {
            highScore = score;

            ofstream file("highscore.txt");

            if (file.is_open()) {
                file << highScore;
                file.close();
            }
        }
    }

   
    void generateFood() {
        bool occupied;

        do {
            occupied = false;

            food.x = rand() % width;
            food.y = rand() % height;

            for (int i = 0; i < snake.size(); i++) {
                if (snake[i].x == food.x &&
                    snake[i].y == food.y) {
                    occupied = true;
                    break;
                }
            }

        } while (occupied);
    }

    
    void draw() {
        system("cls");

        setColor(11);

        for (int i = 0; i < width + 2; i++) {
            cout << "#";
        }

        cout << endl;

        for (int y = 0; y < height; y++) {

            cout << "#";

            for (int x = 0; x < width; x++) {

                if (x == snake[0].x && y == snake[0].y) {
                    setColor(10);
                    cout << "O";
                }

                else if (x == food.x && y == food.y) {
                    setColor(12);
                    cout << "*";
                }

                else {
                    bool body = false;

                    for (int i = 1; i < snake.size(); i++) {

                        if (snake[i].x == x &&
                            snake[i].y == y) {

                            setColor(10);
                            cout << "o";

                            body = true;
                            break;
                        }
                    }

                    if (!body) {
                        setColor(7);
                        cout << " ";
                    }
                }
            }

            setColor(11);
            cout << "#" << endl;
        }

        for (int i = 0; i < width + 2; i++) {
            cout << "#";
        }

        cout << endl;

        setColor(14);
        cout << "Score: " << score;
        cout << "    High Score: " << highScore << endl;

        setColor(7);
        cout << "Controls: W A S D | P = Pause | X = Exit" << endl;

        if (isPaused) {
            setColor(13);
            cout << "\nGAME PAUSED!" << endl;
        }

        setColor(7);
    }

    
    void input() {

        if (_kbhit()) {

            char key = _getch();

            if ((key == 'a' || key == 'A') && direction != 'R') {
                direction = 'L';
            }

            else if ((key == 'd' || key == 'D') && direction != 'L') {
                direction = 'R';
            }

            else if ((key == 'w' || key == 'W') && direction != 'D') {
                direction = 'U';
            }

            else if ((key == 's' || key == 'S') && direction != 'U') {
                direction = 'D';
            }

            else if (key == 'p' || key == 'P') {
                isPaused = !isPaused;
            }

            else if (key == 'x' || key == 'X') {
                gameOver = true;
            }
        }
    }

   
    void logic() {

        if (isPaused) {
            return;
        }

        Point next = snake[0];

        if (direction == 'L') {
            next.x--;
        }
        else if (direction == 'R') {
            next.x++;
        }
        else if (direction == 'U') {
            next.y--;
        }
        else if (direction == 'D') {
            next.y++;
        }

        
        if (next.x < 0 || next.x >= width ||
            next.y < 0 || next.y >= height) {

            gameOver = true;
            return;
        }

        bool eating = (next.x == food.x && next.y == food.y);

        
        int bodySize = snake.size();

        if (!eating) {
            bodySize--;
        }

        for (int i = 0; i < bodySize; i++) {

            if (snake[i].x == next.x &&
                snake[i].y == next.y) {

                gameOver = true;
                return;
            }
        }

        snake.insert(snake.begin(), next);

        if (eating) {

            score += 10;

            generateFood();

            if (delay > 60) {
                delay -= 5;
            }
        }
        else {
            snake.pop_back();
        }
    }

    
    void showMenu() {

        system("cls");

        setColor(11);
        cout << "==============================" << endl;

        setColor(10);
        cout << "         SNAKE GAME" << endl;

        setColor(11);
        cout << "==============================" << endl;

        setColor(7);
        cout << "1. Start Game" << endl;
        cout << "2. High Score" << endl;
        cout << "3. Exit" << endl;

        setColor(11);
        cout << "==============================" << endl;

        setColor(14);
        cout << "Choose: ";

        setColor(7);
    }

   
    void showGameOver() {

        system("cls");

        setColor(12);

        cout << "==============================" << endl;
        cout << "          GAME OVER" << endl;
        cout << "==============================" << endl;

        setColor(14);

        cout << "Your Score: " << score << endl;
        cout << "High Score: " << highScore << endl;

        setColor(12);
        cout << "==============================" << endl;

        setColor(7);
        cout << "Press R to restart or X to exit" << endl;
    }

   
    void run() {

        while (true) {

            showMenu();

            char choice;
            cin >> choice;

            if (choice == '1') {

                resetGame();

                while (!gameOver) {

                    draw();

                    input();

                    logic();

                    Sleep(delay);
                }

                saveHighScore();

                showGameOver();

                char again;
                cin >> again;

                if (again != 'r' && again != 'R') {
                    break;
                }
            }

            else if (choice == '2') {

                system("cls");

                setColor(14);
                cout << "High Score: " << highScore << endl;

                setColor(7);
                cout << "Press any key to return...";

                _getch();
            }

            else if (choice == '3') {
                break;
            }
        }
    }
};

int main() {

    srand(time(0));

  
    HANDLE out = GetStdHandle(STD_OUTPUT_HANDLE);

    CONSOLE_CURSOR_INFO cursorInfo;

    GetConsoleCursorInfo(out, &cursorInfo);

    cursorInfo.bVisible = false;

    SetConsoleCursorInfo(out, &cursorInfo);

    SnakeGame game;

    game.run();

    return 0;
}
