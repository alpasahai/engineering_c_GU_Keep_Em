#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "cards.h" //Including the cards.h file
#include "cards.c" //Including the cards.c file
#include "cards.cpp"
#include "intro_functions.cpp" //Including the intro functions file
#include "game_functions.cpp" //Including the game functions file
#include "end_functions.cpp" //Including the end functions file

//Constants
#define ACTIVE 1
#define FOLDED 0
#define OUT -1

//Array to store the status of each player
int statuses[8];

//Main Function
int main()
{
    //Declaring the variables and initialising the players
    int num_players; //Storing the number of players
    char name_players[8][50]; //Storing the name of the players - depends on # of players
    int credits[8]; //Storing the credits of the players - storing credits up to 8 players
    
    int total_credits = 0; //Storing the total credits of the players

    char player_cards[8][2][3]; //Storing the cards of the players - storing cards up to 8 players
    //Notes - 3D array - 8 is # of players, 2 is # of cards, 3 is the length of the card string

    srand(time(NULL)); // Seed the random number generator

    //Initialising for the status of the players
    for(int i = 0; i < num_players; i++)
    {
        statuses[i] = ACTIVE; //Setting the status of the players to active
    }

//--------------------------------------------------------------------------------------------------//

    //INTRODUCTION TO THE GAME - getting the amount of players, their names and credits
    player_introduction(num_players, name_players, credits);

    printf("Welcome all players! - Let's begin GU Keep 'em!\n");
    //The Game Loop - GU Keep'em 
    while (num_players > 1) //Ensuring there's more than 1 player
    {
        //Dealing two cards to each player
        print_with_dots("Cards are being dealt\n", 3, 500);

        //Deal two random cards to each player
        for (int i = 0; i < num_players; i++) 
        {
            if (statuses[i] == ACTIVE)
            {
                dealing_random_cards(player_cards[i], 2);
                printf("%s's cards: %s %s\n", name_players[i], player_cards[i][0], player_cards[i][1]);
            }
        }

        //First round of predictions - be sure that total credits per player is shown after they make a prediction
        printf("\nFirst prediction round...\n");
        predictions(num_players, name_players, credits, statuses, total_credits);
        
        //Dealing three common cards
        char common_cards[5][3];
        dealing_random_cards(common_cards, 3);
        printf("\nCommon cards: %s %s %s\n", common_cards[0], common_cards[1], common_cards[2]);

        //Second round of predictions
        printf("\nSecond prediction round...\n");
        predictions(num_players, name_players, credits, statuses, total_credits);
        
        //Dealing one more common card
        dealing_random_cards(&common_cards[3], 1);
        printf("\nCommon cards: %s %s %s %s\n", common_cards[0], common_cards[1], common_cards[2], common_cards[3]);
    
        //Third round of predictions
        printf("\nThird prediction round...\n");
        predictions(num_players, name_players, credits, statuses, total_credits);

        //Dealing the final common card
        dealing_random_cards(&common_cards[3], 1);
        printf("\nCommon cards: %s %s %s %s\n", common_cards[0], common_cards[1], common_cards[2], common_cards[3]);
    
        //Final round of predictions
        printf("\nFinal prediction round...\n");
        predictions(num_players, name_players, credits, statuses, total_credits);

        //Players and their credits
        display_players_credits(num_players, name_players, credits, statuses, total_credits);
        
        //Determining a winner and if all players have folded, end the game
        //Deducting the credits from the players who have and displaying the credits of the players who have folded
        determine_winner(num_players, name_players, credits, statuses, total_credits);

        //If players would like to quit the game - exit the game loop, if they say no, restart the game loop
        quit_game(num_players, name_players, credits, statuses, total_credits);
        end_game(num_players, statuses);
    }

    return 0;
}