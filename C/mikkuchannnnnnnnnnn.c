
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

struct Movie
{
    int id;
    char name[50];
    int price;
};

struct Booking
{
    int bookingID;
    char customerName[50];
    int movieIndex;
    int quantity;
    char seats[10][5];
    int totalAmount;
    int active;
};

struct Movie movies[4] =
{
    {1, "Avengers: Doomsday", 500},
    {2, "Interstellar", 400},
    {3, "Breaking Bad", 350},
    {4, "Chokher Bali", 250}
};

struct Booking booking;

int bookedSeats[4][5][11] = {0};

void displayMovies();
void displaySeats(int movieIndex);
int selectSeats(int movieIndex);
void showBooking();
void cancelBooking();

int main()
{
    int choice, id, i;
    int movieIndex = -1;

    booking.active = 0;

    // Step 1: Movie Selection

    printf("\n====================================\n");
    printf("       MOVIE TICKET BOOKING\n");
    printf("====================================\n");

    displayMovies();

    printf("\nSelect Movie ID: ");
    scanf("%d", &id);

    for(i = 0; i < 4; i++)
    {
        if(movies[i].id == id)
        {
            movieIndex = i;
            break;
        }
    }

    if(movieIndex == -1)
    {
        printf("\nInvalid Movie ID!\n");
        return 0;
    }

    booking.movieIndex = movieIndex;

    printf("\nSelected Movie: %s\n", movies[movieIndex].name);
    printf("Ticket Price: %d BDT\n", movies[movieIndex].price);


    // Step 2: Seat Selection

    if(selectSeats(movieIndex) == 0)
    {
        printf("\nBooking process cancelled.\n");
        return 0;
    }


    // Step 3: Customer Information

    printf("\n========== CUSTOMER INFORMATION ==========\n");

    printf("Enter Customer Name: ");
    scanf(" %49[^\n]", booking.customerName);


    // Step 4: Calculate Total Price

    booking.totalAmount =
        movies[movieIndex].price * booking.quantity;

    booking.bookingID = 1001;
    booking.active = 1;

    for(i = 0; i < booking.quantity; i++)
    {
        int row = booking.seats[i][0] - 'A';
        int col = atoi(booking.seats[i] + 1);

        bookedSeats[movieIndex][row][col] = 1;
    }


    // Step 5: Show Booking Information Automatically

    showBooking();


    // After Booking Options

    while(1)
    {
        printf("\n1. View Booking Information\n");
        printf("2. Cancel Booking\n");
        printf("3. Exit\n");

        printf("\nEnter choice: ");
        scanf("%d", &choice);

        if(choice == 1)
        {
            showBooking();
        }
        else if(choice == 2)
        {
            cancelBooking();
            break;
        }
        else if(choice == 3)
        {
            printf("\nThank you for booking!\n");
            printf("Enjoy Your Movie!\n");
            break;
        }
        else
        {
            printf("\nInvalid choice!\n");
        }
    }

    return 0;
}


// Display Movies

void displayMovies()
{
    int i;

    printf("\n========== AVAILABLE MOVIES ==========\n");

    for(i = 0; i < 4; i++)
    {
        printf("%d. %-20s %d BDT\n",
               movies[i].id,
               movies[i].name,
               movies[i].price);
    }
}


// Display Seats

void displaySeats(int movieIndex)
{
    int i, j;

    printf("\n                 SCREEN\n\n");

    for(i = 0; i < 5; i++)
    {
        for(j = 1; j <= 10; j++)
        {
            if(bookedSeats[movieIndex][i][j] == 1)
                printf("[ X ] ");
            else
                printf("[%c%d] ", 'A' + i, j);
        }

        printf("\n");
    }

    printf("\nX = Already Booked\n");
}


// Select All Seats at Once

int selectSeats(int movieIndex)
{
    int i, j, row, col;
    int valid;
    char seatLine[100];
    char *token;

    displaySeats(movieIndex);

    printf("\nEnter number of seats (1-10): ");
    scanf("%d", &booking.quantity);

    if(booking.quantity < 1 || booking.quantity > 10)
    {
        printf("\nInvalid number of seats!\n");
        return 0;
    }

    getchar();

    while(1)
    {
        printf("\nEnter all seat numbers together (Example: A1 A2): ");
        fgets(seatLine, sizeof(seatLine), stdin);

        token = strtok(seatLine, " \n\t");

        i = 0;
        valid = 1;

        while(token != NULL)
        {
            if(i >= booking.quantity)
            {
                valid = 0;
                break;
            }

            for(j = 0; token[j] != '\0'; j++)
            {
                token[j] = toupper(token[j]);
            }

            if(strlen(token) < 2 || strlen(token) > 3)
            {
                valid = 0;
                break;
            }

            if(token[0] < 'A' || token[0] > 'E')
            {
                valid = 0;
                break;
            }

            if(token[1] < '0' || token[1] > '9')
            {
                valid = 0;
                break;
            }

            if(strlen(token) == 3 && token[2] != '0')
            {
                valid = 0;
                break;
            }

            row = token[0] - 'A';
            col = atoi(token + 1);

            if(col < 1 || col > 10)
            {
                valid = 0;
                break;
            }

            if(bookedSeats[movieIndex][row][col] == 1)
            {
                printf("\nSeat %s is already booked!\n", token);
                valid = 0;
                break;
            }

            for(j = 0; j < i; j++)
            {
                if(strcmp(booking.seats[j], token) == 0)
                {
                    printf("\nDuplicate seat: %s\n", token);
                    valid = 0;
                    break;
                }
            }

            if(valid == 0)
                break;

            strcpy(booking.seats[i], token);
            i++;

            token = strtok(NULL, " \n\t");
        }

        if(valid == 1 && i == booking.quantity)
            break;

        printf("\nInvalid seat selection! Please enter all seats again.\n");
    }

    printf("\n========== SEATS SELECTED ==========\n");

    for(i = 0; i < booking.quantity; i++)
    {
        printf("%s ", booking.seats[i]);
    }

    printf("\nTicket Price: %d BDT", movies[movieIndex].price);

    printf("\nTotal Price: %d BDT\n",
           movies[movieIndex].price * booking.quantity);

    return 1;
}


// Show Booking Information

void showBooking()
{
    int i;

    if(booking.active == 0)
    {
        printf("\nNo booking information found!\n");
        return;
    }

    printf("\n====================================\n");
    printf("         BOOKING CONFIRMED!\n");
    printf("====================================\n");

    printf("\nBooking ID    : %d\n", booking.bookingID);
    printf("Customer Name : %s\n", booking.customerName);

    printf("Movie Name    : %s\n",
           movies[booking.movieIndex].name);

    printf("Ticket Price  : %d BDT\n",
           movies[booking.movieIndex].price);

    printf("Quantity      : %d\n", booking.quantity);

    printf("Selected Seats: ");

    for(i = 0; i < booking.quantity; i++)
    {
        printf("%s ", booking.seats[i]);
    }

    printf("\n------------------------------------\n");

    printf("Total Amount  : %d BDT\n", booking.totalAmount);

    printf("------------------------------------\n");

    printf("\nThank you for booking!\n");
    printf("Enjoy Your Movie!\n");
}


// Cancel Booking

void cancelBooking()
{
    int i, row, col;

    if(booking.active == 0)
    {
        printf("\nNo booking to cancel!\n");
        return;
    }

    for(i = 0; i < booking.quantity; i++)
    {
        row = booking.seats[i][0] - 'A';
        col = atoi(booking.seats[i] + 1);

        bookedSeats[booking.movieIndex][row][col] = 0;
    }

    booking.active = 0;

    printf("\nBooking cancelled successfully!\n");
}
