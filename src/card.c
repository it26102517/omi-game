#include <stdio.h>
#include <stdlib.h>
#include "card.h"

/* rank names indexed by Rank enum (7..14) */
const char *ranks[] = {
    [RANK_7] = "7",
    [RANK_8] = "8",
    [RANK_9] = "9",
    [RANK_10] = "10",
    [RANK_J] = "J",
    [RANK_Q] = "Q",
    [RANK_K] = "K",
    [RANK_A] = "A"
};

/* suit names matching Suit enum order */
const char *suits[] = {
    "Clubs",
    "Diamonds",
    "Hearts",
    "Spades"
};

/* fill deck with all 32 cards */
void initialize_deck(Card deck[])
{
    int index = 0;

    for (int suit = CLUBS; suit <= SPADES; suit++) {
        for (int rank = RANK_7; rank <= RANK_A; rank++) {

            deck[index].rank = (Rank)rank;
            deck[index].suit = (Suit)suit;

            index++;
        }
    }
}

/* fisher-yates shuffle */
void shuffle_deck(Card deck[])
{
    for (int i = DECK_SIZE - 1; i > 0; i--) {

        int j = rand() % (i + 1);

        Card temp = deck[i];

        deck[i] = deck[j];
        deck[j] = temp;
    }
}

/* Deal first 4 cards to each player */
void deal_first_four_cards(const Card deck[], Player players[])
{
    int index = 0;

    for (int p = 0; p < PLAYER_COUNT; p++) {

        players[p].card_count = 0;

        for (int c = 0; c < 4; c++) {

            players[p].cards[c] = deck[index];

            index++;

            players[p].card_count++;
        }
    }
}
Suit select_trump(void)
{
    int choice;

    printf("\n===== SELECT TRUMP SUIT =====\n");
    printf("1. Clubs\n");
    printf("2. Diamonds\n");
    printf("3. Hearts\n");
    printf("4. Spades\n");

    choice = read_choice(1, 4);

    return (Suit)(choice - 1);
}

/* print one card */
void display_card(Card card)
{
    printf("%s of %s",
           ranks[card.rank],
           suits[card.suit]);
}

/* print all cards in a player's hand */
void display_player_hand(const Player *player, int player_number)
{
    printf("\nPlayer %d:\n", player_number);

    for (int i = 0; i < player->card_count; i++) {

        printf("%d. ", i + 1);

        display_card(player->cards[i]);

        printf("\n");
    }
}

int read_choice(int min, int max)
{
    char line[128], extra;
    int choice;
    while (1) {
        printf("Enter choice (%d-%d): ", min, max);
        if (!fgets(line, sizeof line, stdin)) exit(EXIT_FAILURE);
        if (sscanf(line, "%d %c", &choice, &extra) == 1 && choice >= min && choice <= max) return choice;
        puts("Invalid choice.");
    }
}

void deal_remaining_cards(const Card deck[], Player players[])
{
    int index = 16;
    for (int p = 0; p < PLAYER_COUNT; p++)
        for (int c = 4; c < HAND_SIZE; c++) {
            players[p].cards[c] = deck[index++];
            players[p].card_count++;
        }
}
