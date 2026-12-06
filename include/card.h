#ifndef CARD_H
#define CARD_H

/* 32-card game setup */
#define DECK_SIZE 32
#define PLAYER_COUNT 4
#define HAND_SIZE 8

typedef enum {
    RANK_7 = 7, /* starts at 7 to match face value */
    RANK_8,
    RANK_9,
    RANK_10,
    RANK_J,
    RANK_Q,
    RANK_K,
    RANK_A
} Rank;

typedef enum {
    CLUBS,
    DIAMONDS,
    HEARTS,
    SPADES
} Suit;

Suit select_trump(void);

typedef struct {
    Rank rank;
    Suit suit;
} Card;

typedef struct {
    Card cards[HAND_SIZE];
    int card_count; /* current cards in hand */
} Player;

/* deck and dealing */
void initialize_deck(Card deck[]);
void shuffle_deck(Card deck[]);
void deal_first_four_cards(const Card deck[], Player players[]);

/* display */
void display_card(Card card);
void display_player_hand(const Player *player, int player_number);

extern const char *ranks[];
extern const char *suits[];
int read_choice(int min, int max);
void deal_remaining_cards(const Card deck[], Player players[]);

#endif
