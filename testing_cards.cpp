#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "cards.cpp"

int main() 
{
    Hand *deck = create_deck(1, 1); // 1 pack, shuffled
    char hand_str[256] = "";
    print_hand(hand_str, deck);
    printf("Shuffled deck: %s\n", hand_str);

    sort_hand(deck);
    hand_str[0] = '\0';
    print_hand(hand_str, deck);
    printf("Sorted deck: %s\n", hand_str);

    free_hand(deck, 1);
    return 0;
}