#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef _WIN32
#include <windows.h>
#endif

//Cross-platform sleep
void sleep_ms(int milliseconds) {
#ifdef _WIN32
    Sleep(milliseconds);
#else
    usleep(milliseconds * 1000);
#endif
}

//Clearing the terminal screen
void clear_screen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

// Helper: get ASCII art for suit, 3 lines per suit
void get_suit_ascii(char suit, char art[3][12]) {
    switch (suit) {
        case 'S': // Spade
            strcpy(art[0], "    ^     "); // 11 chars
            strcpy(art[1], "   /_\\    ");
            strcpy(art[2], "  (_|_)   ");
            break;
        case 'H': // Heart
            strcpy(art[0], "  _   _   ");
            strcpy(art[1], " ( v v )  ");
            strcpy(art[2], "  \\___/   ");
            break;
        case 'D': // Diamond
            strcpy(art[0], "    ^     ");
            strcpy(art[1], "   / \\    ");
            strcpy(art[2], "    v     ");
            break;
        case 'C': // Club
            strcpy(art[0], "    _     ");
            strcpy(art[1], "  ( _ )   ");
            strcpy(art[2], "   /_\\    ");
            break;
        default:
            strcpy(art[0], "           ");
            strcpy(art[1], "           ");
            strcpy(art[2], "           ");
    }
}

//ANSI color codes for red text
#define RED   "\x1b[31m"
#define RESET "\x1b[0m"

//Function to print cards in a 9-line format with ASCII suit art
void print_cards(const char *ranks[], const char *suits[], int count) 
{
    char line1[512] = "", line2[512] = "", line3[512] = "", 
         line4[512] = "", line5[512] = "", line6[512] = "",
         line7[512] = "", line8[512] = "", line9[512] = "";

    for (int i = 0; i < count; i++) 
    {
        char temp[64];
        char suit_art[3][12];
        get_suit_ascii(suits[i][0], suit_art);

        snprintf(temp, sizeof(temp), "+-----------+ ");
        strcat(line1, temp);

        snprintf(temp, sizeof(temp), "|%-2s         | ", ranks[i]);
        strcat(line2, temp);

        snprintf(temp, sizeof(temp), "|           | ");
        strcat(line3, temp);

        //This is for printing the suits art and applying red color for hearts and diamonds
        if (suits[i][0] == 'H' || suits[i][0] == 'D') 
        {
            snprintf(temp, sizeof(temp), "|%s%-11s%s| ", RED, suit_art[0], RESET);
        } 
        else 
        {
            snprintf(temp, sizeof(temp), "|%-11s| ", suit_art[0]);
        }
        strcat(line4, temp);

        if (suits[i][0] == 'H' || suits[i][0] == 'D') 
        {
            snprintf(temp, sizeof(temp), "|%s%-11s%s| ", RED, suit_art[1], RESET);
        } 
        else 
        {
            snprintf(temp, sizeof(temp), "|%-11s| ", suit_art[1]);
        }
        strcat(line5, temp);

        if (suits[i][0] == 'H' || suits[i][0] == 'D') 
        {
            snprintf(temp, sizeof(temp), "|%s%-11s%s| ", RED, suit_art[2], RESET);
        } 
        else {
            snprintf(temp, sizeof(temp), "|%-11s| ", suit_art[2]);
        }
        strcat(line6, temp);

        snprintf(temp, sizeof(temp), "|           | ");
        strcat(line7, temp);

        snprintf(temp, sizeof(temp), "|         %-2s| ", ranks[i]);
        strcat(line8, temp);

        snprintf(temp, sizeof(temp), "+-----------+ ");
        strcat(line9, temp);
    }

    //Print the cards
    printf("%s\n%s\n%s\n%s\n%s\n%s\n%s\n%s\n%s\n",
           line1, line2, line3, line4, line5, line6, line7, line8, line9);
}

void print_card_backs(int count) 
{
    //Prepare the lines for the card backs
    char line1[512] = "", line2[512] = "", line3[512] = "",
         line4[512] = "", line5[512] = "", line6[512] = "",
         line7[512] = "", line8[512] = "", line9[512] = "";

    //Big ASCII art for each letter
    const char *letters[4][5] = {
        { // E
            "  EEEEE   ",
            "  E       ",
            "  EEEE    ",
            "  E       ",
            "  EEEEE   "
        },
        { // N
            "  N   N   ",
            "  NN  N   ",
            "  N N N   ",
            "  N  NN   ",
            "  N   N   "
        },
        { // G
            "  GGGGG   ",
            "  G       ",
            "  G  GG   ",
            "  G   G   ",
            "  GGGGG   "
        },
        { // C
            "  CCCCC   ",
            "  C       ",
            "  C       ",
            "  C       ",
            "  CCCCC   "
        }
    };

    //Building the lines for the card backs - snprintf is used to format the strings and strcat to concatenate them (concatenate means to join them together)
    for (int i = 0; i < count; i++) {
        char temp[64];
        snprintf(temp, sizeof(temp), "+-----------+ ");
        strcat(line1, temp);
        snprintf(temp, sizeof(temp), "|           | ");
        strcat(line2, temp);
        snprintf(temp, sizeof(temp), "|%s | ", letters[i][0]);
        strcat(line3, temp);
        snprintf(temp, sizeof(temp), "|%s | ", letters[i][1]);
        strcat(line4, temp);
        snprintf(temp, sizeof(temp), "|%s | ", letters[i][2]);
        strcat(line5, temp);
        snprintf(temp, sizeof(temp), "|%s | ", letters[i][3]);
        strcat(line6, temp);
        snprintf(temp, sizeof(temp), "|%s | ", letters[i][4]);
        strcat(line7, temp);
        snprintf(temp, sizeof(temp), "|           | ");
        strcat(line8, temp);
        snprintf(temp, sizeof(temp), "+-----------+ ");
        strcat(line9, temp);
    }
    //Print the card backs
    printf("%s\n%s\n%s\n%s\n%s\n%s\n%s\n%s\n%s\n",
           line1, line2, line3, line4, line5, line6, line7, line8, line9);
}

//Final function to animate the instructions
void instructions_animation() 
{
    clear_screen();
    sleep_ms(1000);

    const char *ranks[4] = {"A", "9", "K", "4"}; //The ranks of the cards to show
    const char *suits[4] = {"H", "S", "D", "C"}; //The suits of the cards to show

    for (int i = 1; i <= 4; i++) 
    {
        clear_screen();
        print_card_backs(i);      //Show backs first
        sleep_ms(800);            //Shorter pause for flip effect
        clear_screen();
        print_cards(ranks, suits, i); //Show fronts
        sleep_ms(1000);
    }
}

int main() {
    instructions_animation();
    return 0;
}