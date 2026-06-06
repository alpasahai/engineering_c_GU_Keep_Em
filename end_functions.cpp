#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "cards.h" //Including the cards.h file
#include "cards.c" //Including the cards.c files
#include "cards.cpp"

//Constants
#define ACTIVE 1
#define FOLDED 0
#define OUT -1

//Notes
// > determine_winner
// > ending_game

//Function for determining the winner
void determine_winner(int num_players, char name_players[][50], int credits[], int statuses[], int total_credits)
{
    int winner_index = -1;
    int max_credits = -1;

    for (int i = 0; i < num_players; i++) 
    {
        if (statuses[i] == ACTIVE && credits[i] > max_credits) 
        {
            max_credits = credits[i];
            winner_index = i;
        }
    }

    //Determining the player based off the amount of credits
    if (num_players == 1 && statuses[0] == ACTIVE) 
    {
        printf("\nGame over!\n");
        printf("Congratulations! The winner is %s!\n", name_players[0]);
        printf("You had %d credits left!\n", credits[0]);
    } 
    else if (num_players > 1 && winner_index != -1) 
    {
        for (int i = 0; i < num_players; i++) 
        {
            if (i == winner_index) 
            {
                credits[i] += total_credits;
                printf("%s wins the pot of %d credits! Total credits: %d\n", name_players[i], total_credits, credits[i]);
            } 
            else if (statuses[i] == ACTIVE) 
            {
                credits[i] -= total_credits / (num_players - 1);
                printf("%s loses %d credits. Remaining credits: %d\n", name_players[i], total_credits / (num_players - 1), credits[i]);
            }
        }
        total_credits = 0;
    } 
    else
    {
        printf("\nGame over!\n");
        printf("All players have been eliminated.\n");
    }
}

//Function for the end game
void end_game(int num_players, int statuses[])
{
    //If there's no players left
    if (num_players == 0 && statuses[0] == FOLDED)
    {
        printf("GAME OVER - BYE BYE");
    }
}