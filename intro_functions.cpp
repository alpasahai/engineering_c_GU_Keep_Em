#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "cards.h" //Including the cards.h file
#include "cards.c" //Including the cards.c file
#include "cards.cpp"

//Function for delaying with dots - ensuring that there's a delay between the game
void print_with_dots(const char *message, int dot_count, int delay_message) 
{
    
    printf("%s", message);
    fflush(stdout); // Ensure the message is printed immediately
    for (int i = 0; i < dot_count; i++) {
        printf(".");
        fflush(stdout); // Print each dot immediately
        struct timespec ts = {0, delay_message * 1000000}; // Convert ms to nanoseconds
        nanosleep(&ts, NULL); // Pause for the specified time
    }
    printf("\n");
}

//Function for generating random cards
void generate_random_cards(char *card) //We use pointers so that we can modify the cards space in the memory - its constantly switching the players set of cards that they have
{
    const char *ranks[] = {"2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K", "A"};
    const char *suits[] = {"H", "D", "C", "S"};
    sprintf(card, "%s%s", ranks[rand() % 13], suits[rand() % 4]); //Generate a random card
}

//Function to deal random cards to players
void dealing_random_cards(char cards[][3], int num_cards) //num_cards is the # of cards dealt
{
    for(int i = 0; i < num_cards; i++) //Looping through the cards
    {
        generate_random_cards(cards[i]); //Storing the random cards in the array
    }
}

//Function for the number of players, their names and credits
void player_introduction(int num_players, char name_players[][50], int credits[]) 
{
    //Initialising the players and geting names and credits assigned
    printf("Welcome to GU Keep'em! - Baby Mode (she's a start up)\n");
    print_with_dots("Let's begin", 3, 500); // Print "Let's begin..." with a delay

    printf("How many players are there? (2-8): ");
    scanf("%d", &num_players); //Storing the number of players

    //Checking the number of players falls within range using while loop
    while (num_players < 2 || num_players > 8)
    {
        printf("Sorry, the number of players must be between 2 and 8.\n");
        printf("Please enter a valid number of players: ");
        scanf("%d", &num_players); //Storing the number of players
    }
    printf("Sweet! We have %d players! \n", num_players);

    printf("Let's get some names!\n");
    //Looping through the players to get their names
    for (int i = 0; i < num_players; i++)
    {
        printf("What is the name of the player %d?: ", i+1);
        scanf("%s", name_players[i]); //Storing the name of the players
        printf("Welcome %s!\n", name_players[i]);

        //Assigning credits to the players
        credits[i] = 100; //Assigning 100 credits to each player
        printf("You have %d credits\n", credits[i]);
    }
}