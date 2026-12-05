#include <stdio.h>
#include <string.h>

int id;
#ifdef _WIN32
#include <windows.h>
#endif
/*
======================================================================
Functions
======================================================================
*/

//Displays the initial Message
void displayMenu()
{
    #ifdef _WIN32
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;

    if (GetConsoleMode(hConsole, &mode)) {
        SetConsoleMode(hConsole, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
    }
    #endif

    printf("\033[91m"); // changes color to red.

    printf("\n");

    printf("Oh no... Your important files are encrypted.\n");
    printf("\n\n\n");
    printf("If you see this message, then you have been hacked and your files encrypted.");
    printf("You might be searching for a way to recover your files... There isn't, don't waste your time.\n");
    printf("Waiting for a solution also wouldn't work... As if you wait long enough, your key is wiped from our servers.\nMeaning you won't be able to ever recover your data.\n");
    printf("Don't be a hero.\n");
    printf("The only way to decrypt them is to follow these instructions:\n");
    printf("\n\n\n");
    printf("1) \t Send $1000 worth of Ethereum to the following address:\n \n\t\t0x742d35Cc6634C0532925a3b844Bc454e4438f44e\n\n");
    printf("2) \t Input the transaction ID below. \n");
    printf("\n");
    printf("If you have already transferred the money, please enter the transaction ID:\t");
    scanf("%d", &id);
}




int main()
{
    displayMenu();

    return 0;
}