#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <time.h>
#include <dos.h>
#include <string.h>

#define MAX_HISTORY 50
#define SCORE_FILE "HIGHSCOR.DAT"

/* Function Prototypes */
void drawBox(int x1, int y1, int x2, int y2, int color);
void centerText(int y, char *text, int color);
void playSound(int freq, int duration);
void showTitleScreen(void);
int selectDifficulty(int *maxRange, int *maxAttempts, int *multiplier);
void playGame(int maxRange, int maxAttempts, int multiplier);
void updateHighScore(int newScore);
int getHighScore(void);
void showHint(int target, int guess, int attempt, int maxRange);

void main() {
    char choice;
    int maxRange, maxAttempts, multiplier;

    srand((unsigned)time(NULL));
    textbackground(BLACK);

    do {
        showTitleScreen();
        if (!selectDifficulty(&maxRange, &maxAttempts, &multiplier)) {
            break; /* User chose Exit */
        }
        playGame(maxRange, maxAttempts, multiplier);

        gotoxy(22, 23);
        textcolor(LIGHTCYAN);
        cprintf("Play again? (Y/N): ");
        choice = getch();
    } while (choice == 'Y' || choice == 'y');

    clrscr();
    centerText(12, "Thanks for playing! Exiting...", YELLOW);
    delay(800);
}

/* Draws a double-lined ASCII border box */
void drawBox(int x1, int y1, int x2, int y2, int color) {
    int i;
    textcolor(color);

    gotoxy(x1, y1); putch(201); /* Top-left */
    gotoxy(x2, y1); putch(187); /* Top-right */
    gotoxy(x1, y2); putch(200); /* Bottom-left */
    gotoxy(x2, y2); putch(188); /* Bottom-right */

    for (i = x1 + 1; i < x2; i++) {
        gotoxy(i, y1); putch(205);
        gotoxy(i, y2); putch(205);
    }
    for (i = y1 + 1; i < y2; i++) {
        gotoxy(x1, i); putch(186);
        gotoxy(x2, i); putch(186);
    }
}

/* Prints centered colored text at a given Y coordinate */
void centerText(int y, char *text, int color) {
    int x = (80 - strlen(text)) / 2;
    gotoxy(x, y);
    textcolor(color);
    cprintf("%s", text);
}

/* Generates PC speaker sound effects */
void playSound(int freq, int duration) {
    sound(freq);
    delay(duration);
    nosound();
}

void showTitleScreen(void) {
    char scoreMsg[40];
    clrscr();
    drawBox(5, 2, 75, 24, CYAN);
    drawBox(7, 3, 73, 7, LIGHTBLUE);

    centerText(5, "=== MASTERMIND NUMBER GUESSING ARENA ===", YELLOW);

    sprintf(scoreMsg, "All-Time High Score: %d", getHighScore());
    centerText(9, scoreMsg, LIGHTGREEN);
}

int selectDifficulty(int *maxRange, int *maxAttempts, int *multiplier) {
    char opt;
    drawBox(18, 11, 62, 20, DARKGRAY);
    centerText(12, "SELECT DIFFICULTY LEVEL", WHITE);

    gotoxy(22, 14); textcolor(LIGHTGREEN); cprintf("[1] Easy   (1 - 50   | 10 Tries | 1x Pts)");
    gotoxy(22, 15); textcolor(YELLOW);     cprintf("[2] Medium (1 - 100  |  8 Tries | 2x Pts)");
    gotoxy(22, 16); textcolor(LIGHTRED);   cprintf("[3] Hard   (1 - 500  | 10 Tries | 4x Pts)");
    gotoxy(22, 17); textcolor(LIGHTMAGENTA);cprintf("[4] Insane (1 - 1000 | 10 Tries | 8x Pts)");
    gotoxy(22, 18); textcolor(LIGHTGRAY);  cprintf("[0] Exit Game");

    while (1) {
        opt = getch();
        playSound(600, 40);
        switch (opt) {
            case '1': *maxRange = 50;   *maxAttempts = 10; *multiplier = 1; return 1;
            case '2': *maxRange = 100;  *maxAttempts = 8;  *multiplier = 2; return 1;
            case '3': *maxRange = 500;  *maxAttempts = 10; *multiplier = 4; return 1;
            case '4': *maxRange = 1000; *maxAttempts = 10; *multiplier = 8; return 1;
            case '0': return 0;
        }
    }
}

void playGame(int maxRange, int maxAttempts, int multiplier) {
    int target = (rand() % maxRange) + 1;
    int guess, attemptsUsed = 0, won = 0;
    int history[MAX_HISTORY], histCount = 0;
    int lowBound = 1, highBound = maxRange;
    int i, score = 0;
    time_t startTime, endTime;
    double elapsed;

    clrscr();
    drawBox(3, 2, 77, 24, LIGHTBLUE);
    centerText(3, "GAME IN PROGRESS - GUESS THE SECRET NUMBER", YELLOW);

    startTime = time(NULL);

    while (attemptsUsed < maxAttempts) {
        /* Clear status area */
        for (i = 5; i <= 21; i++) {
            gotoxy(5, i);
            cprintf("                                                                      ");
        }

        /* HUD Display */
        gotoxy(6, 5); textcolor(WHITE);
        cprintf("Target Range : %d to %d", lowBound, highBound);
        gotoxy(48, 5); textcolor(LIGHTCYAN);
        cprintf("Attempts Left: %d / %d", maxAttempts - attemptsUsed, maxAttempts);

        /* Guess History Bar */
        gotoxy(6, 7); textcolor(LIGHTGRAY);
        cprintf("Previous Guesses: ");
        for (i = 0; i < histCount; i++) {
            textcolor(history[i] < target ? LIGHTBLUE : LIGHTRED);
            cprintf("%d ", history[i]);
        }

        /* Input Prompt */
        gotoxy(6, 10); textcolor(YELLOW);
        cprintf("Enter your guess (%d - %d): ", lowBound, highBound);
        
        /* Validate numeric input */
        if (scanf("%d", &guess) != 1) {
            fflush(stdin);
            gotoxy(6, 12); textcolor(RED);
            cprintf("Invalid input! Please enter a valid integer.");
            playSound(200, 150);
            delay(900);
            continue;
        }
        fflush(stdin);

        if (guess < 1 || guess > maxRange) {
            gotoxy(6, 12); textcolor(RED);
            cprintf("Out of bounds! Guess between 1 and %d.", maxRange);
            playSound(200, 150);
            delay(900);
            continue;
        }

        attemptsUsed++;
        history[histCount++] = guess;

        if (guess == target) {
            won = 1;
            break;
        }

        /* Narrow dynamic bounds */
        if (guess < target && guess >= lowBound) lowBound = guess + 1;
        if (guess > target && guess <= highBound) highBound = guess - 1;

        /* Directional & Proximity Feedback */
        gotoxy(6, 13);
        if (guess < target) {
            textcolor(LIGHTBLUE);
            cprintf("TOO LOW!  Aim higher.");
            playSound(350, 80);
        } else {
            textcolor(LIGHTRED);
            cprintf("TOO HIGH! Aim lower.");
            playSound(450, 80);
        }

        /* Smart Hint System after 3 failed attempts */
        if (attemptsUsed >= 3) {
            showHint(target, guess, attemptsUsed, maxRange);
        }

        gotoxy(6, 19); textcolor(DARKGRAY);
        cprintf("Press any key for next attempt...");
        getch();
    }

    endTime = time(NULL);
    elapsed = difftime(endTime, startTime);

    /* Results Screen */
    clrscr();
    drawBox(10, 5, 70, 20, won ? LIGHTGREEN : RED);

    if (won) {
        int timeBonus = (elapsed < 30) ? (int)(30 - elapsed) * 10 : 0;
        score = ((maxAttempts - attemptsUsed + 1) * 100 * multiplier) + timeBonus;

        centerText(7, "*** CONGRATULATIONS! YOU CRACKED THE CODE! ***", LIGHTGREEN);
        playSound(523, 100); playSound(659, 100); playSound(784, 200);

        gotoxy(18, 10); textcolor(WHITE);     cprintf("Secret Number   : %d", target);
        gotoxy(18, 11); textcolor(LIGHTCYAN); cprintf("Attempts Used   : %d / %d", attemptsUsed, maxAttempts);
        gotoxy(18, 12); textcolor(YELLOW);    cprintf("Time Taken      : %.0f seconds", elapsed);
        gotoxy(18, 13); textcolor(LIGHTGREEN);cprintf("Final Score     : %d pts", score);

        if (score > getHighScore()) {
            updateHighScore(score);
            centerText(16, "NEW ALL-TIME HIGH SCORE RECORDED!", YELLOW + BLINK);
        }
    } else {
        centerText(7, "=== GAME OVER! OUT OF ATTEMPTS ===", LIGHTRED);
        playSound(300, 150); playSound(200, 300);

        gotoxy(18, 11); textcolor(WHITE);     cprintf("The secret number was: %d", target);
        gotoxy(18, 13); textcolor(LIGHTGRAY); cprintf("Better luck next time!");
    }
}

/* Provides mathematical clues on later attempts */
void showHint(int target, int guess, int attempt, int maxRange) {
    int diff = abs(target - guess);
    gotoxy(6, 15); textcolor(LIGHTMAGENTA);

    if (diff <= maxRange * 0.05) {
        cprintf("[THERMAL SCAN]: BURNING HOT! You are within 5%% of the target!");
    } else if (diff <= maxRange * 0.15) {
        cprintf("[THERMAL SCAN]: WARM! Getting close.");
    } else {
        cprintf("[THERMAL SCAN]: ICE COLD! Still far away.");
    }

    gotoxy(6, 16); textcolor(CYAN);
    if (attempt == 3) {
        cprintf("[INTEL CLUE]: The secret number is %s.", (target % 2 == 0) ? "EVEN" : "ODD");
    } else if (attempt == 5) {
        cprintf("[INTEL CLUE]: The number %s divisible by 5.", (target % 5 == 0) ? "IS" : "is NOT");
    } else if (attempt >= 7) {
        cprintf("[INTEL CLUE]: Sum of digits is %d.", (target / 100) + ((target / 10) % 10) + (target % 10));
    }
}

int getHighScore(void) {
    FILE *fp = fopen(SCORE_FILE, "rb");
    int high = 0;
    if (fp != NULL) {
        fread(&high, sizeof(int), 1, fp);
        fclose(fp);
    }
    return high;
}

void updateHighScore(int newScore) {
    FILE *fp = fopen(SCORE_FILE, "wb");
    if (fp != NULL) {
        fwrite(&newScore, sizeof(int), 1, fp);
        fclose(fp);
    }
}