#include <stdio.h>
#include <string.h>
#include <math.h>

#define MAX 100
#define RATE_PER_HOUR 30

//global varaibles
int slotno[MAX];
char plate[MAX][16];
int vehicletype[MAX];
int minin[MAX];
int minout[MAX];
int billedhours[MAX];
double charge[MAX];

int n = 0;


//prototypes
void header_p(void);
void menu_p(void);
void todays_earnings(void);
void add_record(void);
void search_by_id(int key, int *pos, int *found);
void search_by_name(char key[], int start, int *pos, int *found);

void update_record(void);
void delete_record(void);
void list_records(void);
void display_record(int i);
void report(void);

void calculate_charges(int i);

void save_to_file(void);
void load_from_file(void);




int main(void)
{
    int choice, key, pos, found;
    int start, matches,len;
    char name[16];

    header_p();

    load_from_file();

    printf("\nLoaded %d record(s).\n", n);

    do
    {
        menu_p();

        printf("\nEnter your choice (1-9): ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            add_record();
            break;

        case 2:
            printf("Enter slot number: ");
            scanf("%d", &key);

            search_by_id(key, &pos, &found);

            if (found)
                display_record(pos);
            else
                printf("Record not found!\n");

            break;
//rayan,dont fix it~ovi
        case 3:
    printf("Enter part of plate number: ");

    getchar();
    fgets(name, sizeof(name), stdin);

    len = strlen(name);

    if (len > 0 && name[len - 1] == '\n')
    {
        name[len - 1] = '\0';
    }

    if (strlen(name) == 0)
    {
        printf("Search text cannot be empty!\n");
        break;
    }

    start = 0;
    matches = 0;

    while (start < n)
    {
        search_by_name(name, start, &pos, &found);

        if (!found)
            break;

        display_record(pos);

        matches++;
        start = pos + 1;
    }

    if (matches == 0)
        printf("No matching records found!\n");

    break;

        case 4:
            update_record();
            break;

        case 5:
            delete_record();
            break;

        case 6:
            list_records();
            break;

        case 7:
            report();
            break;

        case 8:
            todays_earnings();
            break;

        case 9:
            save_to_file();
            printf("Exiting Parking Lot Manager. \n Goodbye!:D\n");
            break;

        default:
            printf("Invalid menu choice!\n Please pick between 1 and 9\n");
        }

    }
    while (choice != 9);

    return 0;
}

//function definationss

void header_p(void)
{
    printf("\n\t\t\t==================================\n");
    printf("\t\t\t       PARKING LOT MANAGER\n");
    printf("\t\t\t==================================\n");
}

void menu_p(void)
{
    printf("\nMAIN MENU\n\n");

    printf("1. Add Vehicle\n");
    printf("2. Search by Slot Number\n");
    printf("3. Search by Part of Plate\n");
    printf("4. Update Record\n");
    printf("5. Delete Record\n");
    printf("6. List All Records\n");
    printf("7. Parking Report\n");
    printf("8. Today's Earnings\n");
    printf("9. Exit\n");
}

void add_record(void)
{
    int pos, found,len;

    if (n >= MAX)
    {
        printf("Parking record limit reached!\n");
        return;
    }

    printf("Enter Slot Number: ");
    scanf("%d", &slotno[n]);

    while (slotno[n] <= 0)
    {
        printf("Enter a positive slot number: ");
        scanf("%d", &slotno[n]);
    }

    search_by_id(slotno[n], &pos, &found);

    if (found)
    {
        printf("This slot number already exists!\n");
        return;
    }


  printf("Enter Vehicle Plate (DHAKA XYZ 1234): ");

getchar();
fgets(plate[n], sizeof(plate[n]), stdin);

len = strlen(plate[n]);

if (len > 0 && plate[n][len - 1] == '\n')
{
    plate[n][len - 1] = '\0';
}

if (strlen(plate[n]) == 0)
{
    printf("Plate number cannot be empty!Try to add a record again\n");
    return;
}

    printf("Enter Vehicle Type (1 for car, 2 for bike): ");
    scanf("%d", &vehicletype[n]);

    while (vehicletype[n] != 1 && vehicletype[n] != 2)
    {
        printf("Enter 1 for car or 2 for bike: ");
        scanf("%d", &vehicletype[n]);
    }

    printf("Enter Entry Minute: ");
    scanf("%d", &minin[n]);

    while (minin[n] < 0)
    {
        printf("Enter a non-negative minute: ");
        scanf("%d", &minin[n]);
    }

    printf("Enter Exit Minute: ");
    scanf("%d", &minout[n]);

    while (minout[n] < minin[n])
    {
        printf("Exit minute cannot be less than entry minute.Try again: ");
        scanf("%d", &minout[n]);
    }

    calculate_charges(n);

    n++;

    printf("Vehicle record added successfully!\n");
}

//output using pointer function

void search_by_id(int key, int *pos, int *found)
{
    int i;

    *pos = -1;
    *found = 0;

    for (i = 0; i < n; i++)
    {
        if (slotno[i] == key)
        {
            *pos = i;
            *found = 1;
            return;
        }
    }
}


void search_by_name(char key[], int start, int *pos, int *found)
{
    int i;

    *pos = -1;
    *found = 0;
//explain the start
    for (i = start; i < n; i++)
    {

//understand the strstr
        if (strstr(plate[i], key) != NULL)
        {
            *pos = i;
            *found = 1;
            return;
        }
    }
}

void update_record(void)
{
    int key, pos, found;
    int newslot, otherpos, otherfound,len;

    printf("Enter slot number to update: ");
    scanf("%d", &key);

    search_by_id(key, &pos, &found);

    if (!found)
    {
        printf("Record not found!\n");
        return;
    }

    printf("Enter new slot number: ");
    scanf("%d", &newslot);

    while (newslot <= 0)
    {
        printf("Enter a positive slot number: ");
        scanf("%d", &newslot);
    }

    search_by_id(newslot, &otherpos, &otherfound);

    if (otherfound && otherpos != pos)
    {
        printf("That slot number is already in use!\n");
        return;
    }


printf("Enter new plate number: ");

getchar();
fgets(plate[pos], sizeof(plate[pos]), stdin);

len = strlen(plate[pos]);

if (len > 0 && plate[pos][len - 1] == '\n')
{
    plate[pos][len - 1] = '\0';
}

if (strlen(plate[pos]) == 0)
{
    printf("Plate number cannot be empty!\n");
    return;
}
    printf("Enter vehicle type (1 car, 2 bike): ");
    scanf("%d", &vehicletype[pos]);

    while (vehicletype[pos] != 1 && vehicletype[pos] != 2)
    {
        printf("Enter 1 or 2: ");
        scanf("%d", &vehicletype[pos]);
    }

    printf("Enter new entry minute: ");
    scanf("%d", &minin[pos]);

    printf("Enter new exit minute: ");
    scanf("%d", &minout[pos]);

    while (minin[pos] < 0 || minout[pos] < minin[pos])
    {
        printf("Invalid minutes. Enter entry and exit again: ");
        scanf("%d%d", &minin[pos], &minout[pos]);
    }
slotno[pos] = newslot;

    calculate_charges(pos);

    printf("Record updated successfully!\n");
}


void delete_record(void)
{
    int key, pos, found, i;

    printf("Enter slot number to delete: ");
    scanf("%d", &key);

    search_by_id(key, &pos, &found);

    if (!found)
    {
        printf("Record not found!\n");
        return;
    }

    for (i = pos; i < n - 1; i++)
    {
        slotno[i] = slotno[i + 1];
        strcpy(plate[i], plate[i + 1]);
        vehicletype[i] = vehicletype[i + 1];
        minin[i] = minin[i + 1];
        minout[i] = minout[i + 1];
        billedhours[i] = billedhours[i + 1];
        charge[i] = charge[i + 1];
    }

    n--;

    printf("Record deleted successfully!\n");
}

void list_records(void)
{
    int i;

    if (n == 0)
    {
        printf("No records available!\n");
        return;
    }

    for (i = 0; i < n; i++)
    {
        display_record(i);
    }
}

void display_record(int i)
{
    printf("\n--------------------------------------------------\n");

    printf("%-12s %-18s %-10s %-12s %-12s\n",
           "Slot No.", "Plate Number", "Type", "Min In", "Min Out");

    printf("%-12d %-18s %-10d %-12d %-12d\n",
           slotno[i], plate[i], vehicletype[i],
           minin[i], minout[i]);

    printf("Billed Hours: %d\n", billedhours[i]);
    printf("Charge: %.2f Taka\n", charge[i]);

    printf("--------------------------------------------------\n");
}



void calculate_charges(int i)
{
    int totalmins;

    totalmins = minout[i] - minin[i];

    billedhours[i] = (int)ceil(totalmins / 60.0);

    charge[i] = billedhours[i] * RATE_PER_HOUR;
}


void report(void)
{
    int counts[2][3] = {0};
    int i, category;

    for (i = 0; i < n; i++)
    {
        if (billedhours[i] <= 1)
            category = 0;
        else if (billedhours[i] <= 3)
            category = 1;
        else
            category = 2;

        counts[vehicletype[i] - 1][category]++;
    }

    printf("\n========== PARKING REPORT ==========\n");

    printf("%-12s %-12s %-12s %-12s\n",
           "Vehicle", "1 Hour", "2-3 Hours", "4+ Hours");

    printf("%-12s %-12d %-12d %-12d\n",
           "Cars", counts[0][0], counts[0][1], counts[0][2]);

    printf("%-12s %-12d %-12d %-12d\n",
           "Bikes", counts[1][0], counts[1][1], counts[1][2]);

    printf("====================================\n");
}

//file related stuffs

void save_to_file(void)
{
    FILE *fp;
    int i;

    fp = fopen("parking.txt", "w");

    if (fp == NULL)
    {
        printf("Cannot open file for saving! :(\n");
        return;
    }

    for (i = 0; i < n; i++)
    {
        fprintf(fp, "%d|%s|%d|%d|%d\n",
                slotno[i], plate[i], vehicletype[i],
                minin[i], minout[i]);
    }

    fclose(fp);

    printf("Data saved successfully!\n");
}

void todays_earnings(void)
{
    int i;
    double total = 0.0;

    for (i = 0; i < n; i++)
    {
        total += charge[i];
    }

    printf("\n========== TODAY'S EARNINGS ==========\n");
    printf("Vehicles Recorded : %d\n", n);
    printf("Total Earnings    : %.2f Taka\n", total);
    printf("======================================\n");
}


void load_from_file(void)
{
    FILE *fp;
    int tempid, temptype, tempin, tempout;
    int i, duplicate;
    int read_result, bad_lines = 0;
    char tempplate[16];
    char junk[100];

    fp = fopen("parking.txt", "r");

    if (fp == NULL)
    {
        printf("File pointer is NULL (no parking.txt found). Starting with 0 records.\n");
        n = 0;
        return;
    }

    n = 0;

    while (n < MAX)
    {
        read_result = fscanf(fp, "%d|%15[^|]|%d|%d|%d",
                             &tempid, tempplate, &temptype,
                             &tempin, &tempout);

        if (read_result != 5)
        {
            if (read_result == EOF)
                break; /* normal end of file */

            printf("Warning: Invalid/NULL/tampered data found in file! Skipping bad line.\n");
            bad_lines++;

            /* consume rest of the bad line so loop doesn't get stuck */
            if (fgets(junk, sizeof(junk), fp) == NULL)
                break;

            if (bad_lines >= 10)
            {
                printf("Too many corrupted lines. Stopping file load.\n");
                break;
            }
            continue;
        }

        duplicate = 0;

        for (i = 0; i < n; i++)
        {
            if (slotno[i] == tempid)
            {
                duplicate = 1;
                break;
            }
        }

        if (tempid > 0 &&
            (temptype == 1 || temptype == 2) &&
            tempin >= 0 && tempout >= tempin &&
            !duplicate)
        {
            slotno[n] = tempid;
            strcpy(plate[n], tempplate);
            vehicletype[n] = temptype;
            minin[n] = tempin;
            minout[n] = tempout;

            calculate_charges(n);
            n++;
        }
        else
        {
            printf("Warning: Invalid/NULL/duplicate record in file skipped.\n");
        }
    }

    fclose(fp);
}
