#ifndef GAME_H
#define GAME_H
#include <stdio.h>
#include "card.h"
int valid_move(const Player *p, int index, int led);
int beats(Card a, Card b, Suit trump);
int choose_move(const Player *p, int led, Suit trump, int player, int winner, Card best);
Suit computer_trump(const Player *p);
void update_score(int score[], int tricks[], int selector, int *special);
void play_match(FILE *log);
#endif
