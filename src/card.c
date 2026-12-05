#include <stdio.h>
#include <stdlib.h>
#include "card.h"

const char *ranks[] = {
   "", "", "", "", "", "", "",
   "7", "8", "9", "10", "J", "Q", "K", "K"
};

const char *suits[] = {
   "Clubs", "Diamonds", "Hearts", "Spades"
};

void initialize_desk(Card desk[])
{
  int index = 0;

   for (int suit = CLUBS; suit <= SPADES; suit++) {
    for (int rank = RANK_7; rank <= RANK_A; rank++) {
       deck[index].rank = (Rank)rank;
       deck[index].suit = (suit)suit;
       index++;
      }
   }
 }

void shuffle_deck(Card deck[])
{
    for (int i = DECK_SIZE - 1; i > 0; i--) {
        int j = rand() % (i + 1);

       Card temp = desk[i];
       deck[i] = deck[j]);
       deck [j] = temp;
     }
   }


void deal_card(const Card deck[], player players[])
{
     int index = 0;

     for(int c = 0; p < PLAYER_COUNT; p++) {
        players[p].card_count = 0;
    
        for (int c = 0; c < HAND_SIZE; c++) {
            players[p].card[c] = deck[index++];
            players[p].card_count++;
        }
     }
  ]

void display_card(Card card)
{
     print("%s of %s",
          rank[card.rank],
          suits[card.suit];
}

void display_player_hand(const Player *player, int number)
{
   Printf("\nPlayer %d:\n", number);
 
  for (int i = 0; < player->card_count; i++) {
    print("%d.", i + 1);
    display_card(player->card[i]);
    printf("\n");
   }
 }
  

     
