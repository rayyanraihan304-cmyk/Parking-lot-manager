#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100
#define MAX_SLOTS 20
#define CAR_RATE 30
#define BIKE_RATE 15
#define OVERNIGHT_CAP 200
#define FILE_NAME "records.dat"

struct Date {
    int day, month, year;
};

struct Record {
    int slotno;
    char plate[16];
    int vehicletype;
    int minin;
    int minout;
    int billedhours;
    double charge;
    int parked;
    struct Date date;
};

struct Record records[MAX];
int n = 0;

void header_p(void);
void menu_p(void);
int read_int(const char *prompt, int low, int high);
void read_plate(char plate[], int size);
struct Date input_date(void);
struct Record calculate_charges(struct Record r);
int binary_search(int key, int low, int high);
void search_by_id(int key, int *pos, int *found);
int find_parked(int slot);
int first_free_slot(int start);
void search_by_name(char key[], int start, int *pos, int *found);
void insert_sorted(struct Record r);
void remove_at(int pos);
void park_vehicle(void);
void release_vehicle(void);
void show_free_slots(void);
void search_plate(void);
void todays_earnings(void);
void save_and_load(void);
void search_slot(void);
void update_record(void);
void delete_record(void);
void list_records(void);
void display_record(struct Record r);
void report(void);
void save_to_file(void);
void load_from_file(void);

int main(void)
{
    int choice;

    header_p();
    load_from_file();

    do
    {
        menu_p();
        choice = read_int("\nEnter your choice (1-12): ", 1, 12);

        switch (choice)
        {
        case 1: park_vehicle(); break;
        case 2: release_vehicle(); break;
        case 3: show_free_slots(); break;
        case 4: search_plate(); break;
        case 5: todays_earnings(); break;
        case 6: save_and_load(); break;
        case 7: search_slot(); break;
        case 8: update_record(); break;
        case 9: delete_record(); break;
        case 10: list_records(); break;
        case 11: report(); break;
        case 12:
            save_to_file();
            printf("Exiting Parking Lot Manager.\nGoodbye! :D\n");
            break;
        }
    } while (choice != 12);

    return 0;
}

void header_p(void)
{
    printf("\n\t\t\t==================================\n");
    printf("\t\t\t       PARKING LOT MANAGER\n");
    printf("\t\t\t==================================\n");
}

void menu_p(void)
{
    printf("\nMAIN MENU\n\n");
    printf("1. Park a Vehicle\n");
    printf("2. Release and Charge\n");
    printf("3. Show Free Slots\n");
    printf("4. Search by Plate\n");
    printf("5. Day's Earnings\n");
    printf("6. Save and Load\n");
    printf("7. Search by Slot Number\n");
    printf("8. Update Record\n");
    printf("9. Delete Record\n");
    printf("10. List All Records\n");
    printf("11. Parking Report\n");
    printf("12. Exit\n");
}

int read_int(const char *prompt, int low, int high)
{
    int value, result, c;

    while (1)
    {
        printf("%s", prompt);
        result = scanf("%d", &value);

        if (result == EOF)
            exit(0);

        if (result == 1 && value >= low && value <= high)
            return value;

        while ((c = getchar()) != '\n' && c != EOF)
            ;
        printf("Invalid input, try again.\n");
    }
}

void read_plate(char plate[], int size)
{
    int c, len;

    do
    {
        printf("Enter Vehicle Plate (DHAKA XYZ 1234): ");
        scanf(" ");

        if (fgets(plate, size, stdin) == NULL)
            exit(0);

        len = strlen(plate);

        if (len > 0 && plate[len - 1] == '\n')
            plate[len - 1] = '\0';
        else
            while ((c = getchar()) != '\n' && c != EOF)
                ;
    } while (plate[0] == '\0');
}

struct Date input_date(void)
{
    struct Date d;

    d.day = read_int("Day (1-31): ", 1, 31);
    d.month = read_int("Month (1-12): ", 1, 12);
    d.year = read_int("Year (2000-2100): ", 2000, 2100);

    return d;
}

struct Record calculate_charges(struct Record r)
{
    int rate = (r.vehicletype == 1) ? CAR_RATE : BIKE_RATE;

    r.billedhours = (r.minout - r.minin + 59) / 60;
    r.charge = r.billedhours * rate;

    if (r.charge > OVERNIGHT_CAP)
        r.charge = OVERNIGHT_CAP;

    return r;
}

int binary_search(int key, int low, int high)
{
    int mid;

    if (low > high)
        return -1;

    mid = low + (high - low) / 2;

    if (records[mid].slotno == key)
        return mid;

    if (key < records[mid].slotno)
        return binary_search(key, low, mid - 1);

    return binary_search(key, mid + 1, high);
}

void search_by_id(int key, int *pos, int *found)
{
    int i = binary_search(key, 0, n - 1);

    *pos = -1;
    *found = 0;

    if (i == -1)
        return;

    while (i > 0 && records[i - 1].slotno == key)
        i--;

    while (i < n && records[i].slotno == key)
    {
        *pos = i;
        *found = 1;

        if (records[i].parked)
            return;

        i++;
    }
}

int find_parked(int slot)
{
    int pos, found;

    search_by_id(slot, &pos, &found);

    if (found && records[pos].parked)
        return pos;

    return -1;
}

int first_free_slot(int start)
{
    if (start > MAX_SLOTS)
        return -1;

    if (find_parked(start) == -1)
        return start;

    return first_free_slot(start + 1);
}

void search_by_name(char key[], int start, int *pos, int *found)
{
    int i;

    *pos = -1;
    *found = 0;

    for (i = start; i < n; i++)
    {
        if (strstr(records[i].plate, key) != NULL)
        {
            *pos = i;
            *found = 1;
            return;
        }
    }
}

void insert_sorted(struct Record r)
{
    int i = n - 1;

    while (i >= 0 && records[i].slotno > r.slotno)
    {
        records[i + 1] = records[i];
        i--;
    }

    records[i + 1] = r;
    n++;
}

void remove_at(int pos)
{
    int i;

    for (i = pos; i < n - 1; i++)
        records[i] = records[i + 1];

    n--;
}

void park_vehicle(void)
{
    struct Record r = {0};

    if (n >= MAX)
    {
        printf("Parking record limit reached!\n");
        return;
    }

    if (first_free_slot(1) == -1)
    {
        printf("Parking lot is full!\n");
        return;
    }

    r.slotno = read_int("Enter Slot Number: ", 1, MAX_SLOTS);

    if (find_parked(r.slotno) != -1)
    {
        printf("This slot is occupied!\n");
        return;
    }

    read_plate(r.plate, sizeof(r.plate));
    r.vehicletype = read_int("Enter Vehicle Type (1 car, 2 bike): ", 1, 2);
    r.minin = read_int("Enter Entry Minute: ", 0, 1000000);
    r.parked = 1;

    insert_sorted(r);
    printf("Vehicle parked successfully!\n");
}

void release_vehicle(void)
{
    int slot, pos;

    slot = read_int("Enter Slot Number: ", 1, MAX_SLOTS);
    pos = find_parked(slot);

    if (pos == -1)
    {
        printf("No vehicle parked in this slot!\n");
        return;
    }

    records[pos].minout = read_int("Enter Exit Minute: ", records[pos].minin, 1000000);
    printf("Enter Release Date\n");
    records[pos].date = input_date();
    records[pos].parked = 0;
    records[pos] = calculate_charges(records[pos]);

    display_record(records[pos]);
}

void show_free_slots(void)
{
    int start, slot;

    start = read_int("Search from slot number: ", 1, MAX_SLOTS);
    slot = first_free_slot(start);

    if (slot == -1)
    {
        printf("No free slot from %d onwards!\n", start);
        return;
    }

    printf("First free slot: %d\nFree slots:", slot);

    while (slot != -1)
    {
        printf(" %d", slot);
        slot = first_free_slot(slot + 1);
    }

    printf("\n");
}

void search_plate(void)
{
    char name[16];
    int start = 0, matches = 0, pos, found;

    read_plate(name, sizeof(name));

    while (start < n)
    {
        search_by_name(name, start, &pos, &found);

        if (!found)
            break;

        display_record(records[pos]);
        matches++;
        start = pos + 1;
    }

    if (matches == 0)
        printf("No matching records found!\n");
}

void todays_earnings(void)
{
    struct Date today;
    int i, count = 0;
    double total = 0.0;

    printf("Enter the date\n");
    today = input_date();

    for (i = 0; i < n; i++)
    {
        if (!records[i].parked &&
            records[i].date.day == today.day &&
            records[i].date.month == today.month &&
            records[i].date.year == today.year)
        {
            total += records[i].charge;
            count++;
        }
    }

    printf("\n========== DAY'S EARNINGS ==========\n");
    printf("Vehicles Released : %d\n", count);
    printf("Total Earnings    : %.2f Taka\n", total);
    printf("====================================\n");
}

void save_and_load(void)
{
    if (read_int("1. Save\n2. Load\nEnter choice: ", 1, 2) == 1)
        save_to_file();
    else
        load_from_file();
}

void search_slot(void)
{
    int key, pos, found;

    key = read_int("Enter slot number: ", 1, MAX_SLOTS);
    search_by_id(key, &pos, &found);

    if (found)
        display_record(records[pos]);
    else
        printf("Record not found!\n");
}

void update_record(void)
{
    int key, newslot, pos, found;
    struct Record r;

    key = read_int("Enter slot number to update: ", 1, MAX_SLOTS);
    search_by_id(key, &pos, &found);

    if (!found)
    {
        printf("Record not found!\n");
        return;
    }

    r = records[pos];
    newslot = read_int("Enter new slot number: ", 1, MAX_SLOTS);

    if (r.parked && newslot != key && find_parked(newslot) != -1)
    {
        printf("That slot is occupied!\n");
        return;
    }

    r.slotno = newslot;
    read_plate(r.plate, sizeof(r.plate));
    r.vehicletype = read_int("Enter Vehicle Type (1 car, 2 bike): ", 1, 2);
    r.minin = read_int("Enter Entry Minute: ", 0, 1000000);

    if (!r.parked)
    {
        r.minout = read_int("Enter Exit Minute: ", r.minin, 1000000);
        printf("Enter Release Date\n");
        r.date = input_date();
        r = calculate_charges(r);
    }

    remove_at(pos);
    insert_sorted(r);
    printf("Record updated successfully!\n");
}

void delete_record(void)
{
    int key, pos, found;

    key = read_int("Enter slot number to delete: ", 1, MAX_SLOTS);
    search_by_id(key, &pos, &found);

    if (!found)
    {
        printf("Record not found!\n");
        return;
    }

    remove_at(pos);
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
        display_record(records[i]);
}

void display_record(struct Record r)
{
    printf("\n--------------------------------------------------\n");
    printf("Slot No.     : %d\n", r.slotno);
    printf("Plate Number : %s\n", r.plate);
    printf("Type         : %s\n", r.vehicletype == 1 ? "Car" : "Bike");
    printf("Minute In    : %d\n", r.minin);

    if (r.parked)
    {
        printf("Status       : Parked\n");
    }
    else
    {
        printf("Minute Out   : %d\n", r.minout);
        printf("Date         : %02d/%02d/%d\n", r.date.day, r.date.month, r.date.year);
        printf("Billed Hours : %d\n", r.billedhours);
        printf("Charge       : %.2f Taka\n", r.charge);
    }

    printf("--------------------------------------------------\n");
}

void report(void)
{
    int counts[2][3] = {0};
    int i, category;

    for (i = 0; i < n; i++)
    {
        if (records[i].parked)
            continue;

        if (records[i].billedhours <= 1)
            category = 0;
        else if (records[i].billedhours <= 3)
            category = 1;
        else
            category = 2;

        counts[records[i].vehicletype - 1][category]++;
    }

    printf("\n========== PARKING REPORT ==========\n");
    printf("%-12s %-12s %-12s %-12s\n", "Vehicle", "1 Hour", "2-3 Hours", "4+ Hours");
    printf("%-12s %-12d %-12d %-12d\n", "Cars", counts[0][0], counts[0][1], counts[0][2]);
    printf("%-12s %-12d %-12d %-12d\n", "Bikes", counts[1][0], counts[1][1], counts[1][2]);
    printf("====================================\n");
}

void save_to_file(void)
{
    FILE *fp = fopen(FILE_NAME, "wb");
    size_t written;

    if (fp == NULL)
    {
        printf("Cannot open file for saving! :(\n");
        return;
    }

    written = fwrite(records, sizeof(struct Record), n, fp);

    if (fclose(fp) != 0 || written != (size_t)n)
        printf("Error while saving!\n");
    else
        printf("Data saved successfully!\n");
}

void load_from_file(void)
{
    FILE *fp = fopen(FILE_NAME, "rb");
    struct Record r;

    if (fp == NULL)
    {
        printf("No saved file found.\n");
        return;
    }

    n = 0;

    while (n < MAX && fread(&r, sizeof(struct Record), 1, fp) == 1)
    {
        r.plate[sizeof(r.plate) - 1] = '\0';

        if (r.slotno >= 1 && r.slotno <= MAX_SLOTS &&
            (r.vehicletype == 1 || r.vehicletype == 2) &&
            r.minin >= 0 &&
            (r.parked == 1 || (r.parked == 0 && r.minout >= r.minin)) &&
            !(r.parked && find_parked(r.slotno) != -1))
            insert_sorted(r);
        else
            printf("Warning: invalid record skipped.\n");
    }

    fclose(fp);
    printf("Loaded %d record(s).\n", n);
}
