#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LINE 256

const char *GUEST_FILE = "guests.txt";

void addGuest();
void viewGuests();
void viewGuestBillingStatus();
void displayAdminMenu();
void displayGuestMenu();
void bookRoom();
void checkOut();
void modifyGuestInfo();
int isRoomOccupied(int roomNumber);
void getCurrentDate(char *date);
void viewReceipt();
int getNextGuestID();

const char *rooms[] = {
    "101","Single Room","3000.0",
    "102","Double Room","5000.0",
    "103","Suite","8000.0",
    "104","Deluxe Suite","10000.0",
    "105","Family Room","12000.0",
    "106","Presidential Suite","18000.0"
};


int main()
{
    int choice;
    while (1)
    {
        printf("\nWelcome to Enrise Hotels\n");
        printf("1. Admin\n");
        printf("2. Guest\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            displayAdminMenu();
            break;
        case 2:
            displayGuestMenu();
            break;
        case 3:
            printf("Exiting\n");
            exit(0);
        default:
            printf("Invalid choice. Please try again.\n");
        }
    }
    return 0;
}

void addGuest()
{
    FILE *file = fopen(GUEST_FILE, "a");
    if (file==NULL)
    {
        printf("Unable to open guests.txt\n");
        return;
    }

    int id = getNextGuestID();
    char name[50];
    int roomNumber, stayDuration;
    float billAmount;
    char bookingDate[11];

    printf("Enter guest name: ");
    scanf("%s",name);
    printf("Enter room number: ");
    scanf("%d",&roomNumber);
    printf("Enter stay duration (days): ");
    scanf("%d",&stayDuration);
    printf("Enter bill amount: ");
    scanf("%f",&billAmount);
    getCurrentDate(bookingDate);

    fprintf(file, "%d %s %d %d %.2f %.2f %s\n", id, name, roomNumber, stayDuration, billAmount, 0.0, bookingDate);
    fclose(file);
    printf("Guest added successfully.\n");
}

void viewGuests()
{
    FILE *file = fopen(GUEST_FILE, "r");
    if (file==NULL)
    {
        printf("No guest records found.\n");
        return;
    }

    char line[MAX_LINE];
    while (fgets(line, sizeof(line), file))
    {
        printf("%s", line);
    }
    fclose(file);
}

void viewGuestBillingStatus()
{
    int id;
    printf("Enter guest ID: ");
    scanf("%d", &id);

    FILE *file = fopen(GUEST_FILE, "r");
    if (file==NULL)
    {
        printf("Unable to open file.\n");
        return;
    }

    char line[MAX_LINE];
    int found = 0;
    while (fgets(line, sizeof(line), file))
    {
        int gid;
        sscanf(line, "%d", &gid);
        if (gid == id)
        {
            printf("%s", line);
            found = 1;
            break;
        }
    }
    fclose(file);

    if (found==0)
    {
        printf("Guest ID not found.\n");
    }
}

void displayAdminMenu()
{
    int choice;
    while (1)
    {
        printf("\nAdmin Menu\n");
        printf("1. View All Guests\n");
        printf("2. Add Guest\n");
        printf("3. View Guest Billing Status\n");
        printf("4. Exit to Main Menu\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            viewGuests();
            break;
        case 2:
            addGuest();
            break;
        case 3:
            viewGuestBillingStatus();
            break;
        case 4:
            return;
        default:
            printf("Invalid choice. Please try again.\n");
        }
    }
}

void displayGuestMenu()
{
    int choice;
    while (1)
    {
        printf("\nGuest Menu\n");
        printf("1. Book Room\n");
        printf("2. Check Out\n");
        printf("3. Modify Guest Information\n");
        printf("4. View Receipt\n");
        printf("5. Exit to Main Menu\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            bookRoom();
            break;
        case 2:
            checkOut();
            break;
        case 3:
            modifyGuestInfo();
            break;
        case 4:
            viewReceipt();
            break;
        case 5:
            return;
        default:
            printf("Invalid choice. Please try again.\n");
        }
    }
}

int getNextGuestID()
{
    FILE *file = fopen(GUEST_FILE, "r");
    if (file==NULL)
        return 1;

    int lastID = 0;
    char line[MAX_LINE];
    while (fgets(line, sizeof(line), file))
    {
        int id;
        sscanf(line, "%d", &id);
        if (id > lastID)
            lastID = id;
    }
    fclose(file);
    return lastID + 1;
}

void getCurrentDate(char *date)
{
    time_t t = time(NULL);
    struct tm tm = *localtime(&t);
    sprintf(date, "%04d-%02d-%02d", tm.tm_year + 1900, tm.tm_mon + 1, tm.tm_mday);
}

void bookRoom()
{
    FILE *file = fopen(GUEST_FILE, "a");
    if (file==NULL)
    {
        printf("Unable to open file.\n");
        return;
    }

    int id = getNextGuestID();
    char name[50], bookingDate[11];
    int stayDuration, roomChoice, roomNumber;
    float rent, billAmount;

    printf("Enter your name: ");
    scanf("%s", name);

    printf("Available rooms:\n");
    for (int i = 0; i < 6; i++)
    {
        int index = i * 3;
        printf("%d. %s - TK%s per night\n", i + 1, rooms[index], rooms[index+2]);
    }

    printf("Enter the room type number: ");
    scanf("%d", &roomChoice);

    if (roomChoice < 1 || roomChoice > 6)
    {
        printf("Invalid room type selected.\n");
        return;
    }

    int index = (roomChoice -1) * 3;
    roomNumber = atoi(rooms[index]);
    rent = atof(rooms[index + 2]);

    if (isRoomOccupied(roomNumber))
    {
        printf("Selected room is already occupied. Please choose another room.\n");
        return;
    }

    printf("Enter stay duration (days): ");
    scanf("%d", &stayDuration);
    billAmount = rent * stayDuration;
    getCurrentDate(bookingDate);

    fprintf(file, "%d %s %d %d %.2f %.2f %s\n", id, name, roomNumber, stayDuration, billAmount, rent, bookingDate);
    fclose(file);
    printf("Room booked successfully. Your guest ID is %d.\n", id);
}

int isRoomOccupied(int roomNumber)
{
    FILE *file = fopen(GUEST_FILE, "r");
    if (file==NULL)
        return 0;

    char line[MAX_LINE];
    int rn;
    while (fgets(line, sizeof(line), file))
    {
        sscanf(line, "%*d %*s %d", &rn);
        if (rn == roomNumber)
        {
            fclose(file);
            return 1;
        }
    }
    fclose(file);
    return 0;
}

void checkOut()
{
    int id;
    printf("Enter your guest ID: ");
    scanf("%d", &id);

    FILE *file = fopen(GUEST_FILE, "r");
    FILE *temp = fopen("temp.txt", "w");
    if (file==NULL || temp==NULL)
    {
        printf("File error.\n");
        return;
    }

    char line[MAX_LINE];
    int gid, found = 0;
    while (fgets(line, sizeof(line), file))
    {
        sscanf(line, "%d", &gid);
        if (gid == id)
        {
            printf("Billing Info: %s", line);
            int pay;
            printf("Do you want to pay the bill? (1 for Yes / 0 for No): ");
            scanf("%d", &pay);
            if (pay == 1)
            {
                printf("Payment successful. Checked out.\n");
            }
            else
            {
                fprintf(temp, "%s", line);
            }
            found = 1;
        }
        else
        {
            fprintf(temp, "%s", line);
        }
    }

    fclose(file);
    fclose(temp);

    remove(GUEST_FILE);
    rename("temp.txt", GUEST_FILE);

    if (found==0)
    {
        printf("Guest ID not found.\n");
    }
}

void modifyGuestInfo()
{
    int id;
    printf("Enter your guest ID: ");
    scanf("%d", &id);

    FILE *file = fopen(GUEST_FILE, "r");
    FILE *temp = fopen("temp.txt", "w");
    if (file==NULL || temp==NULL)
    {
        printf("File error.\n");
        return;
    }

    char line[MAX_LINE], name[50], bookingDate[11];
    int gid, roomNumber, stayDuration, found = 0;
    float billAmount, rent;

    while (fgets(line, sizeof(line), file))
    {
        sscanf(line, "%d %s %d %d %f %f %s", &gid, name, &roomNumber, &stayDuration, &billAmount, &rent, bookingDate);
        if (gid == id)
        {
            printf("Enter new name: ");
            scanf("%s", name);
            printf("Enter new room number: ");
            scanf("%d", &roomNumber);
            printf("Enter new stay duration (days): ");
            scanf("%d", &stayDuration);
            billAmount = rent * stayDuration;
            fprintf(temp, "%d %s %d %d %.2f %.2f %s\n", gid, name, roomNumber, stayDuration, billAmount, rent, bookingDate);
            found = 1;
        }
        else
        {
            fprintf(temp, "%s", line);
        }
    }

    fclose(file);
    fclose(temp);

    remove(GUEST_FILE);
    rename("temp.txt", GUEST_FILE);

    if (found)
    {
        printf("Guest info updated.\n");
    }
    else
    {
        printf("Guest ID not found.\n");
    }
}

void viewReceipt()
{
    int id;
    printf("Enter your guest ID: ");
    scanf("%d", &id);

    FILE *file = fopen(GUEST_FILE, "r");
    if (file==NULL)
    {
        printf("Unable to open file.\n");
        return;
    }

    char line[MAX_LINE], name[50], bookingDate[11], checkOutDate[11];
    int gid, roomNumber, stayDuration;
    float billAmount, rent;
    int found = 0;

    while (fgets(line, sizeof(line), file))
    {
        sscanf(line, "%d %s %d %d %f %f %s", &gid, name, &roomNumber, &stayDuration, &billAmount, &rent, bookingDate);
        if (gid == id)
        {
            found = 1;
            getCurrentDate(checkOutDate);
            printf("\nReceipt\n");
            printf("Guest ID: %d\nName: %s\nRoom Number: %d\nStay Duration: %d days\nRoom Rent: Tk%.2f\nTotal Bill: Tk%.2f\nBooking Date: %s\nCheck-out Date: %s\n", gid, name, roomNumber, stayDuration, rent, billAmount, bookingDate, checkOutDate);

            char filename[30];
            sprintf(filename, "receipt%d.txt", id);
            FILE *receipt = fopen(filename, "w");
            if (receipt)
            {
                fprintf(receipt, "Receipt\n");
                fprintf(receipt, "Guest ID: %d\nName: %s\nRoom Number: %d\nStay Duration: %d days\nRoom Rent: Tk%.2f\nTotal Bill: Tk%.2f\nBooking Date: %s\nCheck-out Date: %s\n", gid, name, roomNumber, stayDuration, rent, billAmount, bookingDate, checkOutDate);
                fclose(receipt);
                printf("Receipt saved to %s\n", filename);
            }
            break;
        }
    }
    fclose(file);
    if (found==0)
        printf("Guest ID not found.\n");
}




