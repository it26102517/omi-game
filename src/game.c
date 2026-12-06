#include <stdlib.h>
#include "game.h"

int valid_move(const Player *p, int index, int led)
{
    if (index < 0 || index >= p->card_count) return 0;
    if (led == -1 || (int)p->cards[index].suit == led) return 1;
    for (int i = 0; i < p->card_count; i++)
        if ((int)p->cards[i].suit == led) return 0;
    return 1;
}

/* The current winning card is always either led suit or trump. */
int beats(Card a, Card b, Suit trump)
{
    if (a.suit == b.suit) return a.rank > b.rank;
    return a.suit == trump;
}

Suit computer_trump(const Player *p)
{
    int strength[4] = {0};
    int best = 0;
    for (int i = 0; i < p->card_count; i++)
        strength[p->cards[i].suit] += p->cards[i].rank;
    for (int i = 1; i < 4; i++)
        if (strength[i] > strength[best]) best = i;
    return (Suit)best;
}

/* Save strong cards when a teammate is winning; otherwise try to win cheaply. */
int choose_move(const Player *p, int led, Suit trump, int player, int winner, Card best)
{
    int low = -1, win = -1, high = -1;
    for (int i = 0; i < p->card_count; i++) {
        if (!valid_move(p, i, led)) continue;
        Card c = p->cards[i];
        int cost = c.rank + (c.suit == trump ? 20 : 0);
        if (low == -1 || cost <(int)p->cards[low].rank + (p->cards[low].suit == trump ? 20 : 0)) low = i;
        if (high == -1 || c.rank > p->cards[high].rank) high = i;
        if (winner != -1 && beats(c, best, trump) &&
            (win == -1 || cost <(int)p->cards[win].rank + (p->cards[win].suit == trump ? 20 : 0))) win = i;
    }
    if (winner == -1) return high;
    if (winner % 2 == player % 2) return low;
    return win == -1 ? low : win;
}

static void save_partner(const Player *p)
{
    FILE *f = fopen("partner.txt", "w");
    if (!f) { perror("partner.txt"); exit(EXIT_FAILURE); }
    for (int i = 0; i < p->card_count; i++)
        fprintf(f, "%d %d\n", p->cards[i].rank, p->cards[i].suit);
    if (fclose(f) != 0) { perror("partner.txt"); exit(EXIT_FAILURE); }
}

static void load_partner(Player *p)
{
    FILE *f = fopen("partner.txt", "r");
    int rank, suit;
    if (!f) { perror("partner.txt"); exit(EXIT_FAILURE); }
    p->card_count = 0;
    while (fscanf(f, "%d %d", &rank, &suit) == 2) {
        if (p->card_count >= HAND_SIZE || rank < 7 || rank > 14 || suit < 0 || suit > 3) {
            fclose(f); exit(EXIT_FAILURE);
        }
        p->cards[p->card_count++] = (Card){(Rank)rank, (Suit)suit};
    }
    fclose(f);
}

static int partner_move(Player *p, int led, Suit trump, int winner, Card best)
{
    load_partner(p);
    return choose_move(p, led, trump, 2, winner, best);
}

static int opponent_move(const Player *p, int led, Suit trump, int player, int winner, Card best)
{
    return choose_move(p, led, trump, player, winner, best);
}

static Card remove_card(Player *p, int index)
{
    Card c = p->cards[index];
    for (int i = index; i < p->card_count - 1; i++) p->cards[i] = p->cards[i+1];
    p->card_count--;
    return c;
}

void update_score(int score[], int tricks[], int selector, int *special)
{
    if (tricks[0] == tricks[1]) { *special = 1; return; }
    int team = tricks[0] > tricks[1] ? 0 : 1;
    score[team] += (*special || team != selector % 2) ? 2 : 1;
    *special = 0;
}

void play_match(FILE *log)
{
    int score[2] = {0}, special = 0, selector = 0, deal = 0;
    while (score[0] < 10 && score[1] < 10) {
        Card deck[DECK_SIZE];
        Player players[PLAYER_COUNT];
        int tricks[2] = {0}, leader = selector;
        initialize_deck(deck);
        shuffle_deck(deck);
        deal_first_four_cards(deck, players);
        printf("\n===== Deal %d =====\n", ++deal);
        fprintf(log, "Deal %d begins; first four cards distributed\n", deal);
        if (selector == 0) display_player_hand(&players[0], 1);
        Suit trump = selector == 0 ? select_trump() : computer_trump(&players[selector]);
        printf("Player %d selected %s as trump.\n", selector+1, suits[trump]);
        fprintf(log, "Player %d selected trump: %s\n", selector+1, suits[trump]);
        deal_remaining_cards(deck, players);
        save_partner(&players[2]);
        fprintf(log, "Remaining cards distributed\n");
        for (int t = 0; t < HAND_SIZE; t++) {
            int led = -1, winner = -1;
            Card best = {RANK_7, CLUBS};
            printf("\nTrick %d | Trump: %s\n", t+1, suits[trump]);
            fprintf(log, "Trick %d\n", t+1);
            for (int turn = 0; turn < PLAYER_COUNT; turn++) {
                int p = (leader + turn) % PLAYER_COUNT, index;
                if (p == 0) {
                    display_player_hand(&players[p], 1);
                    if (led != -1) printf("Follow %s if possible.\n", suits[led]);
                    do {
                        index = read_choice(1, players[p].card_count)-1;
                        if (valid_move(&players[p], index, led)) break;
                        puts("You must follow the led suit.");
                    } while (1);
                } else if (p == 2) index = partner_move(&players[p], led, trump, winner, best);
                else index = opponent_move(&players[p], led, trump, p, winner, best);
                Card c = remove_card(&players[p], index);
                if (p == 2) save_partner(&players[p]);
                printf("Player %d played ", p+1); display_card(c); puts("");
                fprintf(log, "Player %d played %s of %s\n", p+1, ranks[c.rank], suits[c.suit]);
                if (turn == 0) led = c.suit;
                if (turn == 0 || beats(c, best, trump)) { best = c; winner = p; }
            }
            leader = winner;
            tricks[winner % 2]++;
            printf("Player %d wins the trick.\n", winner+1);
            fprintf(log, "Player %d wins trick\n", winner+1);
        }
        update_score(score, tricks, selector, &special);
        printf("Tricks: %d-%d | Score: %d-%d\n", tricks[0], tricks[1], score[0], score[1]);
        fprintf(log, "Deal outcome: %s; tricks %d-%d; score %d-%d; special next deal %d\n", tricks[0]==tricks[1]?"Draw":tricks[0]>tricks[1]?"Team 1 wins":"Team 2 wins", tricks[0], tricks[1], score[0], score[1], special);
        fflush(log);
        selector = (selector+1)%PLAYER_COUNT;
    }
    printf("Team %d wins the match!\n", score[0]>=10?1:2);
    fprintf(log, "Team %d wins the match!\n", score[0]>=10?1:2);
}
