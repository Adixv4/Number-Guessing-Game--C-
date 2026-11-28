The game runs as a text-user-interface (TUI) loop in Turbo C: it seeds a random number generator, lets you pick a difficulty tier, loops through guesses while updating valid bounds and clues, calculates a time- and attempt-weighted score, and stores the top score in a binary file.

---

1. Program Startup & Main Loop ("main")

i. "Seeding RNG:" "srand((unsigned)time(NULL))" seeds the pseudo-random number generator once at startup using the current system clock so "rand()" produces different sequences across runs.

ii. "Screen & Loop Control:" "textbackground(BLACK)" sets the base console background. A "do...while" loop repeats the full cycle—title screen, difficulty menu, gameplay round, and replay prompt ("Y" or "y")—until you exit from the menu or decline a rematch.

iii. "Clean Exit:" Choosing "[0]" in difficulty selection or pressing any key other than "Y"/"y" clears the screen ("clrscr()"), centers a closing message, pauses with "delay(800)" (800 milliseconds), and exits.

---

2. Title Screen & Difficulty Tiers ("showTitleScreen", "selectDifficulty")

"showTitleScreen()" draws double-lined border boxes using extended ASCII codes ("201", "187", "200", "188", "205", "186") via "putch()" and calls "getHighScore()" to show the current record.

"selectDifficulty()" uses "getch()" (which reads a key immediately without waiting for Enter) and passes parameters back via pointers ("*maxRange", "*maxAttempts", "*multiplier"):

| Mode | Secret Range | Max Tries | Score Multiplier |
| --- | --- | --- | --- |
| "Easy ("1")" | 1 to 50 | 10 | 1x |
| "Medium ("2")" | 1 to 100 | 8 | 2x |
| "Hard ("3")" | 1 to 500 | 10 | 4x |
| "Insane ("4")" | 1 to 1000 | 10 | 8x |

---

3. Gameplay Loop, Bounds & Input Validation ("playGame")

Each round picks "target = (rand() % maxRange) + 1" (shifting the 0-based remainder up by 1 so "target" stays inside "[1, maxRange]") and records "startTime = time(NULL)".

Inside "while (attemptsUsed < maxAttempts)":

1. "HUD & History Refresh:" Clears rows 5–21 with spaces, prints the active range ("lowBound" to "highBound") and remaining attempts, and lists prior guesses from "history[]"—colored "LIGHTBLUE" if less than "target" or "LIGHTRED" if greater than "target".

2. "Input & Validation:" Uses "scanf("%d", &guess)". If you type non-numeric text ("scanf" returns "1" false), "fflush(stdin)" flushes leftover input, plays a low error tone ("200 Hz"), and retries without spending an attempt. Out-of-range numbers ("less than 1" or "greater than maxRange") also retry without costing an attempt.

3. "Win or Narrow Range:"
i. If "guess == target", sets "won = 1" and breaks out of the loop.
ii. Otherwise, increments "attemptsUsed", appends "guess" to "history[]", and tightens the displayed bounds: "lowBound = guess + 1" when "guess < target" (and "guess >= lowBound"), or "highBound = guess - 1" when "guess > target" (and "guess <= highBound").


4. "Directional Tone & Hints:" Prints "TOO LOW!" ("350 Hz") or "TOO HIGH!" ("450 Hz"). Starting at attempt 3 ("attemptsUsed >= 3"), it calls "showHint()".

---

4. Hints, Scoring & Binary High Score ("showHint", "getHighScore", "updateHighScore")

i."Thermal Proximity:" Computes "abs(target - guess)" against "maxRange":
ii. Within 5% ("diff <= maxRange * 0.05"): "BURNING HOT"
iii. Within 15% ("diff <= maxRange * 0.15"): "WARM"
iv. Beyond 15%: "ICE COLD"


* "Progressive Intel Clues:"
i. "Attempt 3:" Reveals whether "target" is "EVEN" or "ODD" ("target % 2 == 0").
ii. "Attempt 5:" Reveals whether "target" is divisible by 5 ("target % 5 == 0").
iii. "Attempt 7 and later:" Prints "(target / 100) + ((target / 10) % 10) + (target % 10)". Note that this formula assumes up to three digits ("target" up to 999); on "Insane" mode when "target" is "1000", "target / 100" is "10", so the expression adds "10 + 0 + 0 = 10" rather than the four decimal digits "1 + 0 + 0 + 0 = 1".


i. "Score & Speed Bonus:" After the loop, "difftime(endTime, startTime)" measures elapsed seconds. On a win:
ii. "timeBonus = (elapsed < 30) ? (int)(30 - elapsed) * 10 : 0"
iii. "score = ((maxAttempts - attemptsUsed + 1) * 100 * multiplier) + timeBonus"


iv. "Persistence ("HIGHSCOR.DAT"):" "getHighScore()" opens "HIGHSCOR.DAT" in ""rb"" mode and reads one "int" (returning "0" if the file does not exist yet). When "score > getHighScore()", "updateHighScore()" writes the new "int" in ""wb"" mode, overwriting any previous high score.

---

5. Turbo C Specifics & Edge Cases to Keep in Mind

i. "Header & Function Dependencies:" "conio.h" provides "clrscr()", "gotoxy()", "textcolor()", "textbackground()", "cprintf()", "putch()", and "getch()"; "dos.h" provides "sound()", "nosound()", and "delay()"; "time.h" provides "time()" and "difftime()".
ii. "Non-Standard "fflush(stdin)":" Flushing an input stream with "fflush(stdin)" is a Turbo C / Borland DOS extension rather than standard C, though it works in Turbo C's runtime for clearing leftover characters after "scanf".
iii. "Integer Overflow & High Score Behavior:" "updateHighScore()" overwrites the single stored high score whenever a new record is set. On 16-bit DOS "int" (max "32767"), scores in this game stay well below "32767" (maximum possible on Insane is roughly "8000 + 300 = 8300").