#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "game.h"
int main(void)
{
    srand((unsigned int)time(NULL));
    puts("===== OMI CARD GAME =====\nTeam 1: You and Player 3\nTeam 2: Players 2 and 4\n1. Start match\n2. Exit");
    if (read_choice(1, 2) == 2) return 0;
    FILE *log = fopen("game.log", "w");
    if (!log) { perror("game.log"); return 1; }
    play_match(log);
    fclose(log);
    return 0;
}
