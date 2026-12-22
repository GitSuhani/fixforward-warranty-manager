#include <stdio.h>
#include <string.h>
#include <time.h>
#define MAX 100
struct Appliance {
    int id;
    char name[60];
    char brand[40];
    int day, month, year;
    int warrantyMonths;
    char lastService[100];
    double repairCost;
};
struct Appliance items[MAX];
int count = 0;
void readText(char text[], int size) {
    fgets(text, size, stdin);
    text[strcspn(text, "\n")] = '\0';
}
int readNumber() {
    char input[100];
    int number;

    while (1) {
        fgets(input, sizeof(input), stdin);

        if (sscanf(input, "%d", &number) == 1)
            return number;

        printf("Enter a valid number: ");
    }
}
double readAmount() {
    char input[100];
    double amount;

    while (1) {
        fgets(input, sizeof(input), stdin);

        if (sscanf(input, "%lf", &amount) == 1 &&
            amount >= 0)
            return amount;

        printf("Enter a valid amount: ");
    }
}
void saveData() {
    FILE *fp = fopen("appliances.dat", "wb");

    if (fp == NULL) {
        printf("Unable to save data.\n");
        return;
    }

    fwrite(items, sizeof(struct Appliance), count, fp);
    fclose(fp);
}
void loadData() {
    FILE *fp = fopen("appliances.dat", "rb");

    if (fp == NULL)
        return;

    count = fread(items, sizeof(struct Appliance), MAX, fp);
    fclose(fp);
}
int findItem(int id) {
    for (int i = 0; i < count; i++) {
        if (items[i].id == id)
            return i;
    }

    return -1;
}
void expiryDate(struct Appliance a,
                int *d, int *m, int *y) {

    int total = a.year * 12 + a.month - 1
                + a.warrantyMonths;

    *y = total / 12;
    *m = total % 12 + 1;
    *d = a.day;
}
int dateValue(int d, int m, int y) {
    return y * 10000 + m * 100 + d;
}
void addAppliance() {
    if (count >= MAX) {
        printf("Storage is full!\n");
        return;
    }

    struct Appliance a;

    int maxId = 0;

    for (int i = 0; i < count; i++) {
        if (items[i].id > maxId)
            maxId = items[i].id;
    }

    a.id = maxId + 1;

    printf("\nEnter appliance name: ");
    readText(a.name, sizeof(a.name));

    printf("Enter brand: ");
    readText(a.brand, sizeof(a.brand));

    printf("Enter purchase day: ");
    a.day = readNumber();

    printf("Enter purchase month: ");
    a.month = readNumber();

    printf("Enter purchase year: ");
    a.year = readNumber();

    if (a.day < 1 || a.day > 31 ||
        a.month < 1 || a.month > 12 ||
        a.year < 1900 || a.year > 9999) {
        printf("Invalid date entered!\n");
        return;
    }

    printf("Enter warranty duration in months: ");
    a.warrantyMonths = readNumber();

    if (a.warrantyMonths < 0) {
        printf("Invalid warranty duration!\n");
        return;
    }

    strcpy(a.lastService, "Not recorded");
    a.repairCost = 0;

    items[count] = a;
    count++;

    saveData();

    printf("\nAppliance registered successfully!\n");
    printf("Your Appliance ID: %d\n", a.id);
}
void viewAppliances() {
    if (count == 0) {
        printf("\nNo appliances registered.\n");
        return;
    }

    for (int i = 0; i < count; i++) {
        printf("\nID: %d", items[i].id);
        printf("\nName: %s", items[i].name);
        printf("\nBrand: %s", items[i].brand);

        printf("\nPurchase Date: %02d-%02d-%d",
               items[i].day,
               items[i].month,
               items[i].year);

        printf("\nWarranty: %d months",
               items[i].warrantyMonths);

        printf("\nLast Service: %s",
               items[i].lastService);

        printf("\nTotal Repair Cost: Rs. %.2f\n",
               items[i].repairCost);
    }
}
void searchAppliance() {
    int id;

    printf("\nEnter Appliance ID: ");
    id = readNumber();

    int index = findItem(id);

    if (index == -1) {
        printf("Appliance not found!\n");
        return;
    }

    printf("\nAppliance Found!");
    printf("\nName: %s", items[index].name);
    printf("\nBrand: %s", items[index].brand);
    printf("\nRepair Cost: Rs. %.2f\n",
           items[index].repairCost);
}
void checkWarranty() {
    time_t now = time(NULL);
    struct tm *today = localtime(&now);

    int currentDate = dateValue(
        today->tm_mday,
        today->tm_mon + 1,
        today->tm_year + 1900
    );

    for (int i = 0; i < count; i++) {
        int d, m, y;

        expiryDate(items[i], &d, &m, &y);

        int expiry = dateValue(d, m, y);

        printf("\n%s (ID: %d)",
               items[i].name, items[i].id);

        printf("\nWarranty expires: %02d-%02d-%d",
               d, m, y);

        if (currentDate <= expiry)
            printf("\nStatus: WARRANTY ACTIVE\n");
        else
            printf("\nStatus: WARRANTY EXPIRED\n");
    }
}
void addMaintenance() {
    int id;

    printf("\nEnter Appliance ID: ");
    id = readNumber();

    int index = findItem(id);

    if (index == -1) {
        printf("Appliance not found!\n");
        return;
    }

    printf("Enter service description: ");
    readText(items[index].lastService,
             sizeof(items[index].lastService));

    printf("Enter repair expense: Rs. ");
    double expense = readAmount();

    items[index].repairCost += expense;

    saveData();

    printf("\nMaintenance record updated!\n");
    printf("Total repair cost: Rs. %.2f\n",
           items[index].repairCost);
}
int main() {
    int choice;

    loadData();

    do {
        printf("\n================================\n");
        printf("          FIXFORWARD\n");
        printf(" SMART WARRANTY MANAGER\n");
        printf("================================\n");

        printf("1. Add New Appliance\n");
        printf("2. View All Appliances\n");
        printf("3. Search Appliance\n");
        printf("4. Check Warranty Status\n");
        printf("5. Add Maintenance Record\n");
        printf("6. Exit\n");

        printf("\nEnter your choice: ");
        choice = readNumber();

        switch (choice) {
            case 1:
                addAppliance();
                break;

            case 2:
                viewAppliances();
                break;

            case 3:
                searchAppliance();
                break;

            case 4:
                checkWarranty();
                break;

            case 5:
                addMaintenance();
                break;

            case 6:
                printf("\nThank you for using FixForward!\n");
                break;

            default:
                printf("\nInvalid choice! Try again.\n");
        }

    } while (choice != 6);

    return 0;
}