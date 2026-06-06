#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

//Notes - What I'm doing is I'm updating the code to make it more concise and adding more functions 
//that make it easier to understand and follow the flow of the game.

//Weighting of the cards - if they have the same cards how will that determine the winner? 


//Defining constants
#define max_players 8
#define max_balances 8


//Function for inputs
void introduction (int num_players, char name_players[max_players][50], int balances[max_players])
{
    //Initialising the players and getting names and credits assigned
    printf("Welcome to GU Keep'em! - Baby Mode (she's a start up)\n");
    printf("Let's begin\n");

    printf("How many players are there? (2-8): ");
    scanf("%d", &num_players); //Storing the number of players

    //Checking the number of players falls within range using while loop
    while (num_players < 2 || num_players > max_players)
    {
        printf("Sorry, the number of players must be between 2 and %d.\n", max_players);
        printf("Please enter a valid number of players: ");
        scanf("%d", &num_players); //Storing the number of players
    }
    printf("Sweet! We have %d players! \n", num_players);

    printf("Let's get some names!\n");
    //Looping through the players to get their names
    for (int i = 0; i < num_players; i++)
    {
        printf("What is the name of player %d?: ", i+1);
        scanf("%s", name_players[i]); //Storing the name of the players
        printf("Welcome %s!\n", name_players[i]);

        //Assigning credits to the players
        balances[i] = 100; //Assigning 100 credits to each player
        printf("You have %d credits\n", balances[i]);
    }

    //Leftover Psedocode
    //Current balances of players
    //Current bets of players
    //Status of the players
    //Dealer position
    //Return the best for this round
}

int betting_over(int num_players, int current_bets[]
                ,int balances[], int statuses[])
{
    int max_bet = 0;
    
    //find the current maximum bet
    for (int i = 0; i < num_players; i++)
    {
        if(statuses[i] == 1 && current_bets[i] > max_bet)
        {
            max_bet = current_bets[i];
        }
    }

    // Check if all active players have met, the maximum bet or are out of money
    for (int i = 0; i < num_players; i++) {
        if (statuses[i] == 1 && balances[i] > 0 && current_bets[i] < max_bet) {
            return 0; // Betting is not over
        }
    }

    // If only one player is active, the round is over
    int active_players = 0;
    for (int i = 0; i < num_players; i++) {
        if (statuses[i] == 1) {
            active_players++;
        }
    }
    if (active_players <= 1) {
        return 1; // Betting is over
    }

    return 1; // Betting is over

    //Leftover Psedocode
    //check that all players have met the maximum bet (or run out of money)
    //check that all players have had the chance to act (if not folded)
    //if all players have had the chance to act and none are under the max bet (or out of money)
        //this round is over
    //if only one player can possibly bet more
        //this round is over
    //otherwise the round continues
}


void prediction_round (int num_players, char name_players[max_players][50], int balances[max_players]
                      , int current_bets[max_balances], int statuses[max_players]
                      , int dealer)
{
    //zero all current bets
    for (int i = 0; i < num_players; i++)
    {
        current_bets[i] = 0;
    }
    //player is the dealer
    int current_player  = dealer;

    //go to next player
       //add 1 ot current player (take remainder of num_players)
       //check if this player is active, if not, skip to next line

    //while prediction continues
    while (!betting_over(num_players, current_bets, balances, statuses))
    {
        //Move to the next player
        current_player = (current_player + 1) % num_players;

        //Skipping the inactive players
        if (statuses[current_player] != 1)
        {
            continue;
        }

        //Showing hand and current predictions
        printf("Alrightie! %s, it's your turn!\n", name_players[current_player]);
        printf("%scurrent balance: %d\n", name_players[current_player], balances[current_player]);
        printf("Current bets:\n");
        //Printing the current bets for each plater
        for (int i = 0; i < num_players; i++)
        {
            if (statuses[i] == 1)
            {
                printf("%s: %d\n", name_players[i], current_bets[i]);
            }
        }

        //Asking the player their action
        printf("What would you like to do? (1: Fold, 2: Check/Call, 3: Raise): ");
        int action; //Storing the action of the player
        scanf("%d", &action); //Storing the action of the player

        //Applying the player's action - using a switch case
        switch (action)
        {
            case 1: //Fold
                printf("%s has folded their cards. \n", name_players[current_player]);
                statuses[current_player] = 0; //Marking as folded
                break;

            case 2: // Check/Call
                if(current_bets[current_player] < current_bets[(dealer + 1) % num_players])
                {
                    int call_amount = current_bets[(dealer + 1)% num_players] - current_bets[current_player];

                    if (balances[current_player] >= call_amount)
                    {
                        current_bets[current_player] += call_amount;
                        balances[current_player] += call_amount;
                        printf("%s has called with %d credits.\n", name_players[current_player], call_amount);
                    }
                    else
                    {
                        printf("%s doesn't have enough credits to call and is folding.\n", name_players[current_player]);
                        statuses[current_player] = 0; //Marking as folded
                    }
                }
                break;
            
            case 3: //Raise
                printf("How much would you like to raise? ");
                int raise_amount; //Storing the raise amount
                scanf("%d", &raise_amount); //Storing the raise amount

                if (balances[current_player] >= raise_amount)
                {
                    current_bets[current_player] += raise_amount;
                    balances[current_player] -= raise_amount;
                    printf("%s has raised by %d credits.\n", name_players[current_player], raise_amount);
                }
                else
                {
                    printf("You don't have enough credits to raise. Please choose another action.\n");
                }
                break;
            
            default:
                printf("Hey! You can't do that. Please choose a valid choice.\n");
                break;

        }
    }

    //Summarising the round
    printf("Prediction round is over. Current bets:\n");
    for (int i = 0; i < num_players; i++)
    {
        if (statuses[i] == 1)
        {
            printf("%s: %d credits\n", name_players[i], current_bets[i]);
        }
    }

    //Leftover Psedocode
        //go to next player
        //show their hand and current predictions of all players
        //ask them what they want to do (assumming they haven't folded and still have credits)
        //check that it's valid
    
    //while prediction continues (call function to see if the betting round is over)

        //go to next player (maybe write function)
        //if they have no money, do nothing (out mark them as having acted)

        //show their hand and current predictions of all players
        //ask them what they want to do (assumming they haven't folded and still have credits)
            //FOLD (Give Up)
            //check or call
            //raise (add more moeny to max bet)
        //check that it's valid
        //apply those actions
            //not too complex, but could be a few lines of code here...
    
    //summarise the round
    //send back the predcitions of this round to the calling function
}

void play_hand (int num_players, char name_players[][50], int balances[], int statuses[])
{
    int current_bets[max_players] = {0};
    int dealer = 0; // Start with the first player as the dealer

    // Deal two cards to each player
    printf("Dealing two cards to each player...\n");
    for (int i = 0; i < num_players; i++) {
        if (statuses[i] == 1) {
            printf("%s receives their cards.\n", name_players[i]);
        }
    }

    //First prediction round
    prediction_round(num_players, name_players, balances, current_bets, statuses, dealer);

    // Deal 3 cards to the common pool
    printf("Dealing 3 cards to the common pool...\n");

    // Second prediction round
    prediction_round(num_players, name_players, balances, current_bets, statuses, dealer);

    // Deal 1 card to the common pool
    printf("Dealing 1 more card to the common pool...\n");

    // Third prediction round
    prediction_round(num_players, name_players, balances, current_bets, statuses, dealer);

    // Deal the final card to the common pool
    printf("Dealing the final card to the common pool...\n");

    // Final prediction round
    prediction_round(num_players, name_players, balances, current_bets, statuses, dealer);

    // Determine the winner (random for now)
    int winner = rand() % num_players;
    while (statuses[winner] != 1) { // Ensure the winner is an active player
        winner = rand() % num_players;
    }
    printf("The winner is %s!\n", name_players[winner]);

    // Distribute credits
    int pot = 0;
    for (int i = 0; i < num_players; i++) {
        pot += current_bets[i];
        current_bets[i] = 0; // Reset bets
    }
    balances[winner] += pot;
    printf("%s wins the pot of %d credits!\n", name_players[winner], pot);


    //Leftover Psedocode
    //Declaring the variables
    //Creating a deck of cards and shuffling it
    //Dealing two cards to each player
    //Round of 'Predictions'
    //Deal 3 cards to the common pool
    //strcpy (pool, "AH, JC, 3D");
    //Round of Predictions
    //Deal 1 card to the common pool
    //Another round of predictions
    //Last card to the common pool
    //Another round of predictions
    //Determine who the winner(s)
    //Distrubute the credits appropriately and update the balance
}

//Calling function
int main()
{
    //Seedinng a randome number generator - to get different results each time
    srand(time(NULL));

    //Declaring the variables
    int num_players;
    char name_players[max_players][50];
    int balances[max_players];
    int statuses[max_players];

    //Initialising the players
    introduction(num_players, name_players, balances);
    for (int i = 0; i < num_players; i++)
    {
        statuses[i] = 1; //Ensures that all players are active
    }

    //Play a hand
    play_hand(num_players, name_players, balances, statuses);

    return 0;
}
