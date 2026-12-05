#ifndef CARD_H

#define CARD_H

#define DECK_SIZE 32
#define PLAYER_COUNT 4
#define HAND_SIZE 8

typedef enum {
 RANK_7 = 7, RANK_8, RANK_9, RANK_10, RANK_R, RANK_Q, RANK_K, RANK_A
} RANK;

typedef enum {
 CLUBS, DIAMONDS, HEARTS, SPADES
} suit;

typedef struct {
    Card cards[HAND_SIZE];
    int card_count;
} Player;

typedef struct {
    card cards[HAND_SIZE];
    int card_count;
} player;


void initialize_deck(Card deck[]);
void shuffie_deck(Card deck[]);
void deal_cards(const Card deck[], player players[]);
void display_card(Card card);
void display_player_hand(const Player *player, int player_number);

#endif

 

