#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <windows.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define MAX_TAIL (WIDTH * HEIGHT)
#define WRAP_WALLS 0 





		int gameOver;
		int paused;
		int x, y, fruitX, fruitY, score;
		int tailX[MAX_TAIL], tailY[MAX_TAIL];
		int nTail;
		
		enum eDirection { STOP = 0, LEFT, RIGHT, UP, DOWN };
		enum eDirection dir;
		
		void HideCursor(void) {
		    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
		    CONSOLE_CURSOR_INFO cursorInfo;
		    GetConsoleCursorInfo(hOut, &cursorInfo);
		    cursorInfo.bVisible = FALSE;
		    SetConsoleCursorInfo(hOut, &cursorInfo);
		}
		
		void ResetCursor(void) {
		    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
		    COORD coord;
		    coord.X = 0;
		    coord.Y = 0;
		    SetConsoleCursorPosition(hOut, coord);
		}
		
		int IsOnSnake(int px, int py) {
		    int k;
		    if (px == x && py == y) return 1;
		    for (k = 0; k < nTail; k++) {
		        if (tailX[k] == px && tailY[k] == py) return 1;
		    }
		    return 0;
		}
		
		void SpawnFruit(void) {
		    int tries = 0;
		    if (nTail >= MAX_TAIL - 1) {
		        gameOver = 1;
		        return;
		    }
		    do {
		        fruitX = rand() % WIDTH;
		        fruitY = rand() % HEIGHT;
		        tries++;
		    } while (IsOnSnake(fruitX, fruitY) && tries < 1000);
		}
		
		void Setup(void) {
		    gameOver = 0;
		    paused = 0;
		    dir = STOP;
		    x = WIDTH / 2;
		    y = HEIGHT / 2;
		    score = 0;
		    nTail = 0;
		    SpawnFruit();
		}
		
		void Draw(void) {
		    int i, j, k;
		    ResetCursor();
		
		    
		    for (i = 0; i < WIDTH + 2; i++)
		        printf("_");
		    printf("\n");
		
		    
		    for (i = 0; i < HEIGHT; i++) {
		        for (j = 0; j < WIDTH; j++) {
		            if (j == 0)
		                printf("|");
		
		            if (i == y && j == x)
		                printf("O");
		            else if (i == fruitY && j == fruitX)
		                printf("F");
		            else {
		                int printTail = 0;
		                for (k = 0; k < nTail; k++) {
		                    if (tailX[k] == j && tailY[k] == i) {
		                        printf("o");
		                        printTail = 1;
		                        break;
		                    }
		                }
		                if (!printTail)
		                    printf(" ");
		            }
		
		            if (j == WIDTH - 1)
		                printf("|");
		        }
		        printf("\n");
		    }
		
		    
		    for (i = 0; i < WIDTH + 2; i++)
		        printf("_");
		    printf("\n");
		
		    printf("Score: %d   Length: %d   Mode: %s\n",
		           score, nTail + 1, WRAP_WALLS ? "Wrap" : "Walls");
		    printf("Controls: W/A/S/D Move | P Pause | X Exit    \n");
		    if (paused)
		        printf("PAUSED - Press P to resume...                \n");
		    else
		        printf("                                             \n");
		}
		
		void Input(void) {
		    if (_kbhit()) {
		        char ch = (char)_getch();
		        switch (ch) {
		            case 'a':
		            case 'A':
		                if (dir != RIGHT) dir = LEFT;
		                break;
		            case 'd':
		            case 'D':
		                if (dir != LEFT) dir = RIGHT;
		                break;
		            case 'w':
		            case 'W':
		                if (dir != DOWN) dir = UP;
		                break;
		            case 's':
		            case 'S':
		                if (dir != UP) dir = DOWN;
		                break;
		            case 'p':
		            case 'P':
		                paused = !paused;
		                break;
		            case 'x':
		            case 'X':
		                gameOver = 1;
		                break;
		        }
		    }
		}
		
		void Logic(void) {
		    int prevX, prevY, prev2X, prev2Y;
		    int i;
		    int ateFruit = 0;
		
		    if (paused || dir == STOP)
		        return;
		
		    /* Save previous head position to shift tail */
		    prevX = tailX[0];
		    prevY = tailY[0];
		    tailX[0] = x;
		    tailY[0] = y;
		
		    for (i = 1; i < nTail; i++) {
		        prev2X = tailX[i];
		        prev2Y = tailY[i];
		        tailX[i] = prevX;
		        tailY[i] = prevY;
		        prevX = prev2X;
		        prevY = prev2Y;
		    }
		
		    /* Move head */
		    switch (dir) {
		        case LEFT:  x--; break;
		        case RIGHT: x++; break;
		        case UP:    y--; break;
		        case DOWN:  y++; break;
		        default:    break;
		    }
		
		    /* Wall handling */
		    if (WRAP_WALLS) {
		        if (x < 0) x = WIDTH - 1;
		        else if (x >= WIDTH) x = 0;
		        if (y < 0) y = HEIGHT - 1;
		        else if (y >= HEIGHT) y = 0;
		    } else {
		        if (x >= WIDTH || x < 0 || y >= HEIGHT || y < 0) {
		            gameOver = 1;
		            return;
		        }
		    }
		
		    /* Self collision check */
		    for (i = 0; i < nTail; i++) {
		        if (tailX[i] == x && tailY[i] == y) {
		            gameOver = 1;
		            return;
		        }
		    }
		
		    /* Fruit check */
		    if (x == fruitX && y == fruitY) {
		        score += 10;
		        ateFruit = 1;
		        if (nTail < MAX_TAIL - 1) {
		            /* Seed the new tail segment at the previous tail end */
		            if (nTail == 0) {
		                tailX[0] = prevX;
		                tailY[0] = prevY;
		            }
		            nTail++;
		        }
		        SpawnFruit();
		    }
		
		    (void)ateFruit;
		}
		
		int main(void) {
			int n;
printf("--- SNAKE GAME---\n");
printf("menu\n 1-start a new game \n 2-exit\n");
scanf("%d",&n);
if(n=1){

		    int delayMs;
		    srand((unsigned)time(NULL));
		    HideCursor();
		    Setup();
		
		    while (!gameOver) {
		        Draw();
		        Input();
		        Logic();
		
		        /* Gradually speed up from 120ms down to 55ms */
		        delayMs = 120 - (score / 20) * 5;
		        if (delayMs < 55) delayMs = 55;
		        Sleep(delayMs);
		    }
		
		    Draw();
		    printf("\nGame Over! Final Score: %d\n", score);
		    system("pause");
		    return 0;}
		else
	{
		printf("byee !!");
	}
	return 0;
		    
		}
	
	


