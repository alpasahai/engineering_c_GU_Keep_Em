#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "cards.h" //Including the cards.h file
#include "cards.c" //Including the cards.c file
#include "cards.cpp"

//Constants
#define ACTIVE 1
#define FOLDED 0
#define OUT -1

//Notes:
//Remember to try and increase the amount of credits per prediction

//Function for predictions
void predictions(int num_players, char name_players[][50], int credits[], int statuses[], int total_credits)
{
    for (int i = 0; i < num_players; i++) 
    {
        if (statuses[i] == ACTIVE) 
        {
            printf("%s, make your prediction (1: Fold, 2: Predict 10 credits): ", name_players[i]);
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
                    total_credits += 10; //Adding the Predict to the total credits
                    printf("%s has predicted 10 credits. Remaining credits: %d\n", name_players[i], credits[i]);
                } 
                else 
                {
                    printf("%s doesn't have enough credits to predict and is folding.\n", name_players[i]);
                    statuses[i] = FOLDED;
                }
            }
                
            printf("Total credits from predictions: %d\n", total_credits);
        }
    }
}

//Function for displaying the players and credits at the end
void display_players_credits(int num_players, char name_players[][50], int credits[], int statuses[], int total_credits)
{
    for (int i = 0; i < num_players; i++)
        {
            printf("%s: %d credits\n", name_players[i], credits[i]);
        }

        //Displaying the total credits from bets
        printf("Total credits from bets: %d\n", total_credits);
}

//Function for the quitting the game option for the player
void quit_game(int num_players, char name_players[][50], int credits[], int statuses[], int total_credits)
{
    for (int i = 0; i < num_players; i++) 
    {
        char choice;
        printf("\nDoes %s want to continue? (y/n): ", name_players[i]);
        scanf(" %c", &choice);
        
        //Validate input
        while (choice != 'y' && choice != 'n') 
        {
            printf("Invalid choice. Please enter 'y' or 'n': ");
            scanf(" %c", &choice);
        }
        
        if (choice == 'n') 
        {
            printf("%s has chosen to quit. Bye-Bye!\n", name_players[i]);
        
            //Remove the player by shifting the arrays
            for (int j = i; j < num_players - 1; j++) 
            {
                strcpy(name_players[j], name_players[j + 1]);
                credits[j] = credits[j + 1];
                statuses[j] = OUT; // Update status
            }
            num_players--;
            i--; //Adjust index after removal
        }
    }
}