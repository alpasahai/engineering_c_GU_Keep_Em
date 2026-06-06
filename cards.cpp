#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// An appropriate data structure for cards and hands (or decks) of cards should be developed.
// This will require functions to do the following:
// o Create an empty hand
// o Create a card
// o Add a card to a hand
// o Remove a card from a hand
// o Get a card from a hand (without removing it)
// o Print a card to the screen or string (AH for ace of hearts, KS for King of spades, for
// example). Note that there are Unicode characters for the suits that might make your
// game more attractive.
// o Manage memory appropriately (destroy memory no longer used, etc)
// o Shuffle cards in a hand
// o Sort cards in a hand into order

// • Use these structures to create a deck of cards each hand (and shuffle it), then deal out the
// cards to the players and to the common pool

#define SHUFFLE_COUNT 1000        //how many times cards are swapped around in a shuffle

//enumeration for suits
enum Suit { HEART, DIAMOND, SPADE, CLUB } ;

//data type to store a card. Contains the suit and value of the card, with 1 being Ace, 2-10 being the numbered cards, and 11 for Jack, 12 for Queen, 13 for King
typedef struct card 
{
    enum Suit suit ;    // suit of the card
    int value ;         // value from 1 (Ace) to 10, then 11, 12, 13 for Jack Queen, King respectively
} Card ;

//a single node in the linked list for a hand/deck
typedef struct node 
{
    Card *card ;
    struct node *next ;
} Node ;

//Linked list representing a hand (or deck) of cards. Contains size and link to first node of the list
typedef struct hand 
{
    int size ;          // how many cards are in this hand
    Node *first ;       // pointer to first card in the hand

} Hand ;

Hand *create_hand ( void )
{

    Hand *hand = malloc( sizeof ( Hand )) ;
    hand->size = 0 ;
    hand->first = NULL ;
    return hand;
}

void add_card ( Hand *h, Card *c )
{
    Node *new_node = malloc(sizeof(Node));
    new_node->card = c; //Set the card in the new node
    new_node->next = NULL; //Set the next node to NULL
    
    if (h->first == NULL)
    {
        h->first = new_node; //Adding as the first card
    }
    else
    {
        Node *current = h->first;
        while (current-> next != NULL)
        {
            current = current->next;
        }
        current->next = new_node;
    }
    h->size++; //Increment the size of the hand
}

Hand *create_deck ( int num_packs, int shuffled )
{

    Hand *result = create_hand() ; //Creating an empty hand
    for (int pack = 0; pack < num_packs; pack++)
    {
        for (int suit = HEART; suit <= CLUB; suit++)
        {
            for (int value = 1; value <= 13; value++)
            {
                Card *c = malloc (sizeof(Card)); //Creating a new card
                c->suit = suit; //Setting the suit of the card  
                c ->value = value; //Setting the value of the card
                add_card ( result, c ); //Adding the card to the hand
            }
        }
    }
    
    if (shuffled)
    {
        shuffle ( result ); //Shuffling the deck if required
    }

    return result ;
}

//this for getting the top of  the deck
Card *get_top ( Hand *h )
{
    if (h->size == 0) return NULL;

    Node *top_node = h->first; //Get the first node in the hand
    Card *top_card = top_node->card; //Get the card from the first node

    h->first = top_node->next; //Move the first node to the next node
    free(top_node);
    h->size--; //Decrement the size of the hand

    return top_card; ;
}

//this for getting a card
Card *get_card ( Hand *h, int pos )
{

    if (pos < 0 || pos >= h->size) return NULL; //Check if the position is valid

    Node *current = h->first;
    for (int i = 0; i < pos; i++)
    {
        current = current ->next; //Move to the next node
    }

    return current->card; //Return the card at the specified position
}

//this is for shuffling the cards
void shuffle ( Hand *h )
{
    if (h->size < 2) return; //If cards are less than 2, no need to shuffle

    for (int i = 0; i < SHUFFLE_COUNT; i++)
    {
        int index_1 = rand() % h->size; //Get a random index
        int index_2 = rand() % h->size; //Get another random index

        if (index_1 != index_2 ) //If indexes are not the same
        {
            Card *card_1 = get_card(h, index_1);
            Card *card_2 = get_card(h, index_2); //Get the cards at the specified indexes

            //Swapping the cards
            Card temp = *card_1;
            *card_1 = *card_2;
            *card_2 = temp;
        }
    }
}

//this is for printing a particular card
void print_card ( char *str, Card *c )
{
    const char *suits[] = {"♥", "♦", "♠", "♣"}; //Array of suits
    const char *values[] = {"A", "2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K"}; //Array of values

    sprintf(str, "%s%s", values[c->value - 1], suits[c->suit]);

}

//this for printing the hand
void print_hand ( char *str, Hand *h )
{
    Node *current = h->first; //Get the first node
    
    while (current != NULL)
    {
        char card_str[10];
        print_card(card_str, current->card); //Print the card
        strcat(str, card_str);

        if (current->next != NULL) strcat(str, " ");
        current = current->next;
    }
}

//sorting the hand
void sort_hand ( Hand *h ) //REQUIRES EDITING AND MESSING AROUND WITH (Currently using bubble sort)
{
    if (h->size < 2) return; // No need to sort if there are fewer than 2 cards

    int swapped;
    Node *current;
    Node *last = NULL; // Tracks the last sorted node

    do 
    {
        swapped = 0;
        current = h->first;

        while (current->next != last) 
        {
            Card *card_1 = current->card;
            Card *card_2 = current->next->card;

            // Compare cards by value, then by suit if values are the same
            if (card_1->value > card_2->value || 
                (card_1->value == card_2->value && card_1->suit > card_2->suit)) 
                {
                // Swap the cards
                Card temp = *card_1;
                *card_1 = *card_2;
                *card_2 = temp;

                swapped = 1; // Mark that a swap occurred
                }

            current = current->next; // Move to the next node
        }

        last = current; // Update the last sorted node
    } 
    while (swapped);
}

//clearing/freeing the hand
void free_hand ( Hand *h, int delCards )
{
    Node *current = h->first;

    while (current != NULL)
    {
        Node *next = current->next;
        if (delCards) free(current->card); //Free the card if required
        free(current); //Free the node

        current = next; //Move to the next node
    }
    free(h); //Free the hand structure
}

void card_val_string ( char s[], int val ) //Converting card values into strings
{
    const char *values[] = {"A", "2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K"}; //Array of values
    strcpy(s, values[val - 1]); //Copy the value to the string

}