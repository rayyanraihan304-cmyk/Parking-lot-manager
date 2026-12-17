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




int main()
{
    printf("Hello world!\n");
    return 0;
}

//function definationss

void calculate_charges(int i)
{
    int totalmins;

    totalmins = minout[i] - minin[i];

    billedhours[i] = (int)ceil(totalmins / 60.0);

    charge[i] = billedhours[i] * RATE_PER_HOUR;
}