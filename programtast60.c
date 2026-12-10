
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#define sen printf("=============================================\n");
#define ROWS 5
#define COLS 10

//test 
void displayMenu();
void displaySeatMap(int seats[ROWS][COLS]);
void bookSeat(int seats[ROWS][COLS]);
void cancelBooking(int seats[ROWS][COLS]);
void showAvailableSeats(int seats[ROWS][COLS]);
void showBookedSeats(int seats[ROWS][COLS]);
int getInteger(char message[], int min, int max);
void pauseScreen();

int main()
{
    int seats[ROWS][COLS] = {0};
    int choice;

    do
    {
        displayMenu();
        choice = getInteger("Select Menu : ", 1, 6);

        switch (choice)
        {
            case 1:
                displaySeatMap(seats);
                pauseScreen();
                break;

            case 2:
                bookSeat(seats);
                pauseScreen();
                break;

            case 3:
                cancelBooking(seats);
                pauseScreen();
                break;

            case 4:
                showAvailableSeats(seats);
                pauseScreen();
                break;

            case 5:
                showBookedSeats(seats);
                pauseScreen();
                break;

            case 6:
                printf("\nThank you for using the system.\n");
                break;

            case -1:
                printf("\nInvalid input.\n");
                break;
        }

    } while (choice != 6 && choice != -1);

    return 0;
}


void displayMenu()
{
    sen
    printf("         cinema Seat Booking System\n");
    sen
    printf("1. Display Seat Map\n");
    printf("2. Book Seat\n");
    printf("3. Cancel Booking\n");
    printf("4. Show Available Seats\n");
    printf("5. Show Booked Seats\n");
    printf("6. Exit\n");
    sen
}


void displaySeatMap(int seats[ROWS][COLS])
{
    int i, j;

    printf("\n========== Seat Map ==========\n");

    printf("      ");

    for (j = 0; j < COLS; j++)
    {
        printf("%4d", j + 1);
    }

    printf("\n");

    for (i = 0; i < ROWS; i++)
    {
        printf("R%-3d  ", i + 1);

        for (j = 0; j < COLS; j++)
        {
            if (seats[i][j] == 0)
                printf("%4c", 'O');
            else
                printf("%4c", 'X');
        }

        printf("\n");
    }
}


void bookSeat(int seats[ROWS][COLS])
{
    int row, seat;

    displaySeatMap(seats);

    row = getInteger("\nEnter Row (1-5): ", 1, ROWS);

    if (row == -1)
        return;

    seat = getInteger("Enter Seat (1-10): ", 1, COLS);

    if (seat == -1)
        return;

    if (seats[row - 1][seat - 1] == 1)
    {
        printf("\nWarning! This seat is already booked.\n");
    }
    else
    {
        seats[row - 1][seat - 1] = 1;
        printf("\nBooking successful.\n");
    }
}


void cancelBooking(int seats[ROWS][COLS])
{
    int row, seat;

    displaySeatMap(seats);

    row = getInteger("\nEnter Row (1-5): ", 1, ROWS);

    if (row == -1)
        return;

    seat = getInteger("Enter Seat (1-10): ", 1, COLS);

    if (seat == -1)
        return;

    if (seats[row - 1][seat - 1] == 0)
    {
        printf("\nWarning! This seat is not booked yet.\n");
    }
    else
    {
        seats[row - 1][seat - 1] = 0;
        printf("\nCancel booking successful.\n");
    }
}


void showAvailableSeats(int seats[ROWS][COLS])
{
    int i, j;
    int count = 0;

    for (i = 0; i < ROWS; i++)
    {
        for (j = 0; j < COLS; j++)
        {
            if (seats[i][j] == 0)
            {
                count++;
            }
        }
    }

    printf("\nAvailable Seats : %d\n", count);
}


void showBookedSeats(int seats[ROWS][COLS])
{
    int i, j;
    int count = 0;

    for (i = 0; i < ROWS; i++)
    {
        for (j = 0; j < COLS; j++)
        {
            if (seats[i][j] == 1)
            {
                count++;
            }
        }
    }

    printf("\nBooked Seats : %d\n", count);
}


int getInteger(char message[], int min, int max)
{
    char buffer[100];
    char *end;
    long value;

    while (1)
    {
        printf("%s", message);

        if (fgets(buffer, sizeof(buffer), stdin) == NULL)
            return -1;

        value = strtol(buffer, &end, 10);

        while (isspace((unsigned char)*end))
        {
            end++;
        }

        if (end == buffer || *end != '\0')
        {
            printf("\nInvalid input! Please enter numbers only.\n");
        }
        else if (value < min || value > max)
        {
            printf("\nInvalid number! Please enter %d-%d.\n",
                   min, max);
        }
        else
        {
            return (int)value;
        }
    }
}


void pauseScreen()
{
    printf("\nPress Enter to continue...");
    getchar();
    getchar();
}
