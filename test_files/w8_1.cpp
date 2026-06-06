#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "cards.h" //Including the cards.h file
#include "cards.c" //Including the cards.c file

// Notes - What to do:
//  - start dealing with structures - get the cards.h and card.c files working - incorporate them into the game and see what you can do
//  - you can add structue for the players - to make life easier
//  - watch a linked list video
//  - try and make them functions - make it more readable and easier to understand
 
//Constants
#define ACTIVE 1
#define FOLDED 0
#define OUT -1

//Array to store the status of each player
int statuses[8];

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

//Function for removing the player from the game
void remove_player(char name_players[][50], int credits[], int *num_players, int index) 
{
    for (int j = index; j < *num_players - 1; j++) {
        strcpy(name_players[j], name_players[j + 1]);
        credits[j] = credits[j + 1];
        //Updating the status of the players
        statuses[j] = statuses[j + 1];
    }
    (*num_players)--;
}

//Creating the general interface of the game - GU Keep'em
int main()
{
    //Declaring the variables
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
//Introduction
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

//--------------------------------------------------------------------------------------------------//
    //The Fake Game Loop - GU Keep'em (FAKE VERSION)
    printf("Let's play GU Keep 'em! (FAKE VERSION)\n");

    while (num_players > 1) //Ensuring there's more than 1 player
    {
        //Because this is a fake game, we will just randomly 
        //select a winner and deduct credits from the losers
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

//--------------------------------------------------------------------------------------------------//
         // First prediction round
        printf("\nFirst prediction round...\n");
        for (int i = 0; i < num_players; i++) 
        {
            if (statuses[i] == ACTIVE) 
            {
                printf("%s, make your prediction (1: Fold, 2: Bet 10 credits): ", name_players[i]);
                int action;
                scanf("%d", &action);

                if (action == 1) 
                {
                    statuses[i] = FOLDED;
                    printf("%s has folded.\n", name_players[i]);
                } 
                else if (action == 2) 
                {
                    if (credits[i] >= 10) 
                    {
                        credits[i] -= 10;
                        total_credits += 10; //Adding the bet to the total credits
                        printf("%s has bet 10 credits. Remaining credits: %d\n", name_players[i], credits[i]);
                    } 
                    else 
                    {
                        printf("%s doesn't have enough credits to bet and is folding.\n", name_players[i]);
                        statuses[i] = FOLDED;
                    }
                }
                
                printf("Total credits from bets: %d\n", total_credits);
            }
        }

//--------------------------------------------------------------------------------------------------//
        // Deal three common cards
        char common_cards[5][3];
        dealing_random_cards(common_cards, 3);
        printf("\nCommon cards: %s %s %s\n", common_cards[0], common_cards[1], common_cards[2]);

//--------------------------------------------------------------------------------------------------//
        // Second prediction round
        printf("\nSecond prediction round...\n");

        //If all players have folded, end the game
        int all_folded = 1; // Assume all players have folded
        for (int i = 0; i < num_players; i++) 
        {
            if (statuses[i] == ACTIVE) 
            {
                all_folded = 0; // At least one player is still active
                break;
            }
        }
        if (all_folded) 
        {
            printf("All players have folded. Game over.\n");
            break; // Exit the game loop if all players have folded
        }

        for (int i = 0; i < num_players; i++) 
        {
            if (statuses[i] == ACTIVE) 
            {
                printf("%s, make your prediction (1: Fold, 2: Bet 20 credits): ", name_players[i]);
                int action;
                scanf("%d", &action);

                if (action == 1) 
                {
                    statuses[i] = FOLDED;
                    printf("%s has folded.\n", name_players[i]);
                } 
                else if (action == 2) 
                {
                    if (credits[i] >= 20) 
                    {
                        credits[i] -= 20;
                        total_credits += 20; //Adding the bet to the total credits
                        printf("%s has bet 20 credits. Remaining credits: %d\n", name_players[i], credits[i]);
                    } 
                    else 
                    {
                        printf("%s doesn't have enough credits to bet and is folding.\n", name_players[i]);
                        statuses[i] = FOLDED;
                    }
                }
            }
        }

//--------------------------------------------------------------------------------------------------// 
        //Display the players and their credits
        printf("Players and their credits:\n");
        for (int i = 0; i < num_players; i++)
        {
            printf("%s: %d credits\n", name_players[i], credits[i]);
        }
        ///print_with_dots("Let's see who wins this round", 3, 500);

        //Displaying the total credits from bets
        printf("Total credits from bets: %d\n", total_credits);

//--------------------------------------------------------------------------------------------------//
        //Dealing one more common card
        dealing_random_cards(&common_cards[3], 1);
        printf("\nCommon cards: %s %s %s %s\n", common_cards[0], common_cards[1], common_cards[2], common_cards[3]);
    
//--------------------------------------------------------------------------------------------------//
        // Third prediction round
        printf("\nThird prediction round...\n");

        //If all platers have folded, end the game
        int all_folded = 1; // Assume all players have folded
        for (int i = 0; i < num_players; i++) 
        {
            if (statuses[i] == ACTIVE) 
            {
                all_folded = 0; // At least one player is still active
                break;
            }
        }
        if (all_folded) 
        {
            printf("All players have folded. Game over.\n");
            break; // Exit the game loop if all players have folded
        }

        for (int i = 0; i < num_players; i++) 
        {
            if (statuses[i] == ACTIVE) 
            {
                printf("%s, make your prediction (1: Fold, 2: Bet 30 credits): ", name_players[i]);
                int action;
                scanf("%d", &action);

                if (action == 1) 
                {
                    statuses[i] = FOLDED;
                    printf("%s has folded.\n", name_players[i]);
                } 
                else if (action == 2) 
                {
                    if (credits[i] >= 30) 
                    {
                        credits[i] -= 30;
                        printf("%s has bet 30 credits. Remaining credits: %d\n", name_players[i], credits[i]);
                        total_credits += 30; //Adding the bet to the total credits
                    } 
                    else 
                    {
                        printf("%s doesn't have enough credits to bet and is folding.\n", name_players[i]);
                        statuses[i] = FOLDED;
                    }
                }
            }
        }

//--------------------------------------------------------------------------------------------------// 
        //Display the players and their credits
        printf("Players and their credits:\n");
        for (int i = 0; i < num_players; i++)
        {
            printf("%s: %d credits\n", name_players[i], credits[i]);
        }
        ///print_with_dots("Let's see who wins this round", 3, 500);

        //Displaying the total credits from bets
        printf("Total credits from bets: %d\n", total_credits);

//--------------------------------------------------------------------------------------------------//
        // Deal the final common card
        dealing_random_cards(&common_cards[4], 1); //Being sure to add the last card to the common cards array
        printf("\nCommon cards: %s %s %s %s %s\n", common_cards[0], common_cards[1], common_cards[2], common_cards[3], common_cards[4]);

//--------------------------------------------------------------------------------------------------//    
        // Final prediction round
        printf("\nFinal prediction round...\n");

        //If all platers have folded, end the game
        int all_folded = 1; // Assume all players have folded
        for (int i = 0; i < num_players; i++) 
        {
            if (statuses[i] == ACTIVE) 
            {
                all_folded = 0; // At least one player is still active
                break;
            }
        }
        if (all_folded) 
        {
            printf("All players have folded. Game over.\n");
            break; // Exit the game loop if all players have folded
        }

        for (int i = 0; i < num_players; i++) 
        {
            if (statuses[i] == ACTIVE) 
            {
                printf("%s, make your prediction (1: Fold, 2: Bet 40 credits): ", name_players[i]);
                int action;
                scanf("%d", &action);
                if (action == 1) 
                {
                    statuses[i] = FOLDED;
                    printf("%s has folded.\n", name_players[i]);
                } 
                else if (action == 2) 
                {
                    if (credits[i] >= 40)
                    {
                        credits[i] -= 40;
                        total_credits += 40; //Adding the bet to the total credits
                        printf("%s has bet 40 credits. Remaining credits: %d\n", name_players[i], credits[i]);
                    } 
                    else 
                    {
                        printf("%s doesn't have enough credits to bet and is folding.\n", name_players[i]);
                        statuses[i] = FOLDED;
                    }
                }
            }
        }

//--------------------------------------------------------------------------------------------------// 
        //Display the players and their credits
        printf("Players and their credits:\n");
        for (int i = 0; i < num_players; i++)
        {
            printf("%s: %d credits\n", name_players[i], credits[i]);
        }
        ///print_with_dots("Let's see who wins this round", 3, 500);

        //Displaying the total credits from bets
        printf("Total credits from bets: %d\n", total_credits);

//--------------------------------------------------------------------------------------------------// 
        //Determining winner
        int active_players = 0; // Count of active players
        int winner_index = -1; //Intialise the winner index to -1

        for (int i = 0; i < num_players; i++) 
        {
            if (statuses[i] == ACTIVE) 
            {
                active_players++;
                if (winner_index == -1)
                {
                    winner_index = i; //Set the first active player as the winner
                }
            }
        }

        //int winner_index = rand() % num_players; //Randomly select a winner
        //int winning_amount = rand() % 50 + 1; //Random winning amount

        if (active_players > 1)
        //Randomly select a winner if there more than 1
            do
            {
                winner_index = rand() % num_players; //Randomly select a winner
            } 
            while (statuses[winner_index] != ACTIVE); // Ensure the winner is an active 
            
        if (winner_index != -1) // Check if a winner was found
        {
            printf("\nThe winner is %s!\n", name_players[winner_index]);
            credits[winner_index] += total_credits; // Add winnings to the winner
            printf("%s now has %d credits.\n", name_players[winner_index], credits[winner_index]);
        }
        else 
        {
            printf("No active players left. Game over.\n");
            break; // Exit the game loop if no active players
        }
            
        // if (active_players > 1) 
        // {
        //     while (statuses[winner_index] != ACTIVE) 
        //     {
        //         winner_index = rand() % num_players; // Ensure the winner is an active player
        //     }
        //     printf("\nThe winner is %s!\n", name_players[winner_index]);
        //     credits[winner_index] += 100; // Add winnings to the winner
        
        //     printf("%s now has %d credits.\n", name_players[winner_index], credits[winner_index]);
        // }
        // if (active_players == 0)
        // {
        //     printf("No active players left. Game over.\n");
        //     break; // Exit the game loop if no active players
        // }

//--------------------------------------------------------------------------------------------------// 
        //Showing losing players and deducting credits
        // Deducting credits from losers
        for (int i = 0; i < num_players; i++)
        {
            if (i != winner_index && statuses[i] == ACTIVE) // Only deduct from active players who are not the winner
            {
                // int deduction = winning_amount / (num_players - 1); //Deducting the bet from the losers
                // credits[i] -= deduction;
                // printf("%s has lost %d credits!\n", name_players[i], deduction);
                // printf("%s has %d credits!\n", name_players[i], credits[i]); //Showing the remaining credits of the losers
                
                //Handling the players who have run out of credits
                if (credits[i] <= 0)
                {
                    printf("%s has run out of credits and is eliminated!\n", name_players[i]);
                    statuses[i] = OUT; // Marking as out
                    remove_player(name_players, credits, &num_players, i); // Remove the player
                    i--; // Adjust index after removal
                }
            }
        }

//--------------------------------------------------------------------------------------------------// 
        //If players would like to quit the game
        for (int i = 0; i < num_players; i++) 
        {
            char choice;
            printf("\nDoes %s want to continue? (y/n): ", name_players[i]);
            scanf(" %c", &choice);
        
            // Validate input
            while (choice != 'y' && choice != 'n') 
            {
                printf("Invalid choice. Please enter 'y' or 'n': ");
                scanf(" %c", &choice);
            }
        
            if (choice == 'n') 
            {
                printf("%s has chosen to quit. Bye-Bye!\n", name_players[i]);
        
                // Remove the player by shifting the arrays
                for (int j = i; j < num_players - 1; j++) 
                {
                    strcpy(name_players[j], name_players[j + 1]);
                    credits[j] = credits[j + 1];
                    statuses[j] = OUT; // Update status
                }
                num_players--;
                i--; // Adjust index after removal
            }
        }
    
    } //END OF WHILE LOOP - GAME LOOP

//--------------------------------------------------------------------------------------------------// 
    //Declaring the winner
    if (num_players == 1 && statuses[0] == ACTIVE) 
    {
        printf("\nGame over!\n"); 
        printf("Congratulations! The winner is %s!\n", name_players[0]);
        printf("You had %d credits left!\n", credits[0]);
    } 
    else if (num_players == 0|| statuses[0] == ACTIVE)
    {
        printf("\nGame over!\n"); 
        printf("All players have been eliminated.\n");
    } 

    //Ending the game
    printf("Thanks for playing GU Keep'em!\n");

    return 0;
}

// Notes: (THIS UPDATE IS FROM WE& STUFF AND A BIT OF W8 STUFF)
// fix redlacration - thinking of scope
// error of addition of credits - making sure that there isn't a random function thats overrunning it
// being sure that the deduction and addition is working 
// making sure to not use bet (uni regulations) - you need to use the word predictions.
// and you need to make sure that everything is in a function - make the functions on different files - to make it easier to read and understand
