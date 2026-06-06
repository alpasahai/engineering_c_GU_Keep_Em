#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

//Notes: The randomising for this game is random but it remains the same every time you run the game.
//This is because the random number generator is seeded with the same value each time.
//To get different results each time, you can seed the random number generator with the current time using srand(time(NULL)); at the start of your program.

//Function for delaying with dots - ensuring that there's a delay between the game
void print_with_dots(const char *message, int dot_count, int delay_message) {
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
void remove_player(char name_players[][50], int credits[], int *num_players, int index) {
    for (int j = index; j < *num_players - 1; j++) {
        strcpy(name_players[j], name_players[j + 1]);
        credits[j] = credits[j + 1];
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

    char player_cards[8][2][3]; //Storing the cards of the players - storing cards up to 8 players
    //Notes - 3D array - 8 is # of players, 2 is # of cards, 3 is the length of the card string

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
            dealing_random_cards(player_cards[i], 2);
            printf("%s's cards: %s %s\n", name_players[i], player_cards[i][0], player_cards[i][1]);
        }
        
        //Display the players and their credits
        printf("Players and their credits:\n");
        for (int i = 0; i < num_players; i++)
        {
            printf("%s: %d credits\n", name_players[i], credits[i]);
        }
        print_with_dots("Let's see who wins this round", 3, 500);

        int winner_index = rand() % num_players; //Randomly select a winner
        int winning_amount = rand() % 50 + 1; //Random winning amount

        //Declaring winner
        printf("The winner of this round is: %s\n", name_players[winner_index]);
        printf("You have won %d credits!\n\n", winning_amount);
        credits[winner_index] += winning_amount; //Adding credits to the winner
        //You have this many credits left
        printf("%s now has %d credits left!\n", name_players[winner_index], credits[winner_index]); //Showing the remaining credits of the winner

        //Showing losing players and deducting credits
        // Deducting credits from losers
        for (int i = 0; i < num_players; i++)
        {
            if (i != winner_index)
            {
                int deduction = winning_amount / (num_players - 1);
                credits[i] -= deduction;
                printf("%s has lost %d credits!\n", name_players[i], deduction);
                printf("%s has %d credits!\n", name_players[i], credits[i]); //Showing the remaining credits of the losers
                if (credits[i] <= 0)
                {
                    printf("%s has run out of credits and is eliminated!\n", name_players[i]);
                    remove_player(name_players, credits, &num_players, i); // Remove the player
                    i--; // Adjust index after removal
                }
            }
        }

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
            }
            num_players--;
            i--; // Adjust index after removal
        }
    }
    }

    //If players would like to quit the game
    for (int i = 0; i < num_players; i++) 
    {
        char choice;
        printf("Does %s want to continue? (y/n): ", name_players[i]);
        scanf(" %c", &choice);
    
        // Validate input
        while (choice != 'y' && choice != 'n') 
        {
            printf("Invalid choice. Please enter 'y' or 'n': ");
            scanf(" %c", &choice);
        }
    
        if (choice == 'n') 
        {
            printf("%s has chosen to quit. This also means you've lost. Bye-Bye!\n", name_players[i]);
    
            // Remove the player by shifting the arrays
            for (int j = i; j < num_players - 1; j++) 
            {
                strcpy(name_players[j], name_players[j + 1]);
                credits[j] = credits[j + 1];
            }
            num_players--;
            i--; // Adjust index after removal
        }
    }

    //Declaring the winner
    printf("\nGame over!\n"); 
    printf("Congratulations! The winner is %s!\n", name_players[0]);
    printf("You had %d credits left!\n", credits[0]);

    //Ending the game
    printf("Thanks for playing GU Keep'em!\n");

    return 0;

}