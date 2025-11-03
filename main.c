#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <unistd.h>

//values
const int SCREEN_H = 20;
const int SCREEN_W = 40;

const int PADDLE_HEIGHT = 2;
const int PADDLE_WIDTH = 4;

const char WALL = 'W';
const char PADDLE = 'P';
const char BALL = 'O';

//functions
void clear_screen(char screen[SCREEN_H][SCREEN_W]);
void draw_screen_optimized(char current[SCREEN_H][SCREEN_W], char previous[SCREEN_H][SCREEN_W]);

void move_ball(int *y, int *x, int *speedX, int *speedY, int paddle_x, int paddle_y, bool *isOn);
void move_paddle(int *x, int y, int speedX);

int main() {
    char buffers[2][SCREEN_H][SCREEN_W];
    bool isOn = true;

    // initialize buffer
    for (int b = 0; b < 2; b++) {
        clear_screen(buffers[b]);
    }

    int ball_x = SCREEN_W / 2;
    int ball_y = SCREEN_H / 2;
    int ballSpeedX = 1;
    int ballSpeedY = 1;

    int paddle_x = (SCREEN_W - PADDLE_WIDTH) / 2;
    int paddle_y = SCREEN_H - PADDLE_HEIGHT;
    int paddleSpeedX = 3;

    int currentBuffer = 0;

    while (isOn) {
        usleep(50000);

        clear_screen(buffers[currentBuffer]);

        for (int i = 0; i < SCREEN_H; i++) {
            buffers[currentBuffer][i][0] = WALL;
            buffers[currentBuffer][i][SCREEN_W - 1] = WALL;
        }
        for (int j = 0; j < SCREEN_W; j++) {
            buffers[currentBuffer][0][j] = WALL;
        }

        buffers[currentBuffer][ball_y][ball_x] = BALL;

        // CLEAR PADDle
        for (int i = paddle_y; i < paddle_y + PADDLE_HEIGHT; i++) {
            for (int j = paddle_x; j < paddle_x + PADDLE_WIDTH; j++) {
                buffers[currentBuffer][i][j] = ' ';
            }
        }

        // DRAWW PADDle
        for (int i = paddle_y; i < paddle_y + PADDLE_HEIGHT; i++) {
            for (int j = paddle_x; j < paddle_x + PADDLE_WIDTH; j++) {
                buffers[currentBuffer][i][j] = PADDLE;
            }
        }

        move_paddle(&paddle_x, paddle_y, paddleSpeedX);

        move_ball(&ball_y, &ball_x, &ballSpeedX, &ballSpeedY, paddle_x, paddle_y, &isOn);

        draw_screen_optimized(buffers[currentBuffer], buffers[1 - currentBuffer]);

        // Copy current buffer as previous for comparing
        for (int i = 0; i < SCREEN_H; i++) {
            for (int j = 0; j < SCREEN_W; j++) {
                buffers[1 - currentBuffer][i][j] = buffers[currentBuffer][i][j];
            }
        }

        // Set next buffer
        currentBuffer = 1 - currentBuffer;
    }
    return 0;
}

void clear_screen(char screen[SCREEN_H][SCREEN_W]) {
    for (int i = 0; i < SCREEN_H; i++) {
        for (int j = 0; j < SCREEN_W; j++) {
            screen[i][j] = ' ';
        }
    }
}

void draw_screen_optimized(char current[SCREEN_H][SCREEN_W], char previous[SCREEN_H][SCREEN_W]) {
    for (int i = 0; i < SCREEN_H; i++) {
        for (int j = 0; j < SCREEN_W; j++) {
            // Compare previous buffer with current one
            if (current[i][j] != previous[i][j]) {
                printf("\033[%d;%dH", i + 1, j + 1); // move coursor
                printf("%c", current[i][j]); // draw new signs
            }
        }
    }
    printf("\033[%d;%dH", 0, 0); // Сброс курсора в верхний левый угол
    fflush(stdout); // Выводим всё на экран
}

void move_ball(int *y, int *x, int *speedX, int *speedY, int paddle_x, int paddle_y, bool *isOn) {
    *y += *speedY;
    *x += *speedX;

    // Проигрыш?
    if (*y >= SCREEN_H - 1) {
        *isOn = false;
        return;
    }

    // Обнаружение столкновений со стенами
    if (*y <= 0) {
        *y = 1;
        *speedY = -(*speedY);
    } else if (*y >= SCREEN_H - 1) {
        *y = SCREEN_H - 2;
        *speedY = -(*speedY);
    }

    if (*x <= 0) {
        *x = 1;
        *speedX = -(*speedX);
    } else if (*x >= SCREEN_W - 1) {
        *x = SCREEN_W - 2;
        *speedX = -(*speedX);
    }

    // -||- с ракеткой
    if (*y >= paddle_y - 1 && *x >= paddle_x && *x < paddle_x + PADDLE_WIDTH) {
        *y = paddle_y - 1;
        *speedY = -(*speedY);
    }
}

void move_paddle(int *x, int y, int speedX) {
    char keyPressed;

    if (kbhit()) {
        keyPressed = getch();

        if (keyPressed == 'a') {
            *x -= speedX;
            if (*x < 1) {
                *x = 1;
            }
        } else if (keyPressed == 'd') {
            *x += speedX;
            if (*x > SCREEN_W - PADDLE_WIDTH - 1) {
                *x = SCREEN_W - PADDLE_WIDTH - 1;
            }
        }
    }
}
