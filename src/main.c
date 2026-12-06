#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "card.h"

int main(void)
{
	card deck[DECK_SIZE];
	player players[PLAYER_COUNT];

	srand((unsigned int)time(NULL));

	printf("===== OMI CARD GAME =====\n");

	initialize_deck(deck);

	printf("\n32 card created successfully!\n");

	shuffle_deck(deck);

	printf("Deck shuffled successfully!\n");

	deal_cards(deck, players);

	printf("Cards distributed successfully!\n");


	for (int i = 0; i < PLAYER_COUNT; i++) {
	    display_player_hand(&players[i], i + 1)
	}

	return 0;

  }
