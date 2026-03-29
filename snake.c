#include<stdio.h>
#include<Windows.h>
#include<conio.h>

#define mapX 15
#define mapY 15

int map[mapY][mapX];

void gotoxy(int x, int y);
void render();
void erase();
void tail();
COORD player[11];
int top = 1;

int main(void) {
    player[top].X = 1;
    player[top].Y = 1;
    render();

    while (1) {
        if (_kbhit()) {
            char key = _getch();
            erase();
            switch (key) {
            case 'a':
                tail();
                player[top].X--;
                break;
            case 'd':
                tail();
                player[top].X++;
                break;
            case 'w':
                tail();
                player[top].Y--;
                break;
            case 's':
                tail();
                player[top].Y++;
                break;
            case ' ':

                if (top <= 10) {
                    top++;
                    player[top].X = player[top - 1].X, player[top].Y = player[top - 1].Y;
                    player[top].X++;
                }

                break;
            case '`':
                return 0;
            }


            render();

        }
    }
    return 0;
}

void gotoxy(int x, int y) {
    COORD pos = { x,y };
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), pos);
}

void render() {

    for (int i = 0; i < top; i++) {
        gotoxy(player[i].X, player[i].Y);
        putchar('*');
    }

    gotoxy(player[top].X, player[top].Y);
    putchar('O');

}

void erase() {
    for (int i = 0; i <= top; i++) {
        gotoxy(player[i].X, player[i].Y);
        putchar(' ');
    }
}

void tail() {
    for (int i = 1; i <= top; i++) {
        player[i - 1].X = player[i].X;
        player[i - 1].Y = player[i].Y;
    }
}
