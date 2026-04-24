#include <stdio.h>
#include <string.h>

#define Records "records.txt"

struct Customer{
    char name[50];
    char phoneNo[15];
    float usage;
    float totalBill;
};
struct Customer
    customers[100];
int customerCount=0;


void savef() {
    FILE *fp = fopen(Records, "w");
    if (fp == NULL) {
        printf("Error saving data!\n");
        return;
    }
    for (int i = 0; i < customerCount; i++) {
        fprintf(fp, "%s|%s|%.2f|%.2f\n", customers[i].name, customers[i].phoneNo, customers[i].usage, customers[i].totalBill);
    }
    fclose(fp);
}

void loadf() {
    FILE *fp = fopen(Records, "r");
    if (fp == NULL) return; 

    for (int i = 0; i < 100; i++) {
        int result = fscanf(fp, " %[^|]|%[^|]|%f|%f\n", 
                            customers[customerCount].name,customers[customerCount].phoneNo,&customers[customerCount].usage,&customers[customerCount].totalBill);
        if (result != 4) {
            break; 
        }
        customerCount++;
    }
    fclose(fp);
}

void addRecord(){
    if (customerCount<100){
        printf("\nEnter name: ");
        scanf(" %[^\n]s", customers[customerCount].name);
        printf("Enter phone number: ");
        scanf("%s", customers[customerCount].phoneNo);
        printf("Enter usage (in minutes): ");
        if(scanf("%f", &customers[customerCount].usage)!=1){
            printf("Invalid Input\n");
            return;
        }
        customers[customerCount].totalBill= customers[customerCount].usage * 0.1;
        customerCount++;
        savef();
        printf("\nRecord added successfully!\n");
    }
    else {
        printf("\nMaximum number of records reached!\n");
    }
}

void viewRecords(){
    if(customerCount==0){
        printf("\nNo Records found!");
        return;
    }
    printf("\nName\tPhone Number\tUsage(min)\tTotal Bill($)\n");
    for (int i = 0; i < customerCount; i++) {
        printf("%s\t%s\t%.2f\t\t%.2f\n", customers[i].name,customers[i].phoneNo, customers[i].usage,customers[i].totalBill);
    }
}

int modifyRecord(char phoneNo[])
{
    for (int i = 0; i < customerCount; i++) {
        if (strcmp(customers[i].phoneNo, phoneNo) == 0) {
            printf("\nEnter new usage (in minutes) for %s: ",customers[i].name);
            scanf("%f", &customers[i].usage);
            if (scanf("%f", &customers[i].usage) != 1) {
                printf("Invalid input!\n");
                return 0;
            }
            customers[i].totalBill= customers[i].usage * 0.1;
            printf("\nRecord modified successfully!\n");
            return 1;
        }
    }
    printf("\nRecord not found!\n");
    return 0;
}

void viewPayment(char phoneNo[])
{
    for (int i = 0; i < customerCount; i++) {
        if (strcmp(customers[i].phoneNo, phoneNo)== 0) {
            printf("%s\t%s\t%.2f\t\t%.2f\n", customers[i].name,customers[i].phoneNo,customers[i].usage, customers[i].totalBill);
            return;
        }
    }
    printf("\nRecord not found!\n");
}

void deleteRecord(char phoneNo[])
{
    for (int i = 0; i < customerCount; i++) {
        if (strcmp(customers[i].phoneNo, phoneNo)== 0) {
            for (int j = i; j < customerCount - 1; j++) {
                customers[j] = customers[j + 1];
            }
            customerCount--;
            printf("\nRecord deleted successfully!\n");
            return;
        }
    }
    printf("\nRecord not found!\n");
}

void displayMenu(){
    printf("\n1. Add New Record\n");
    printf("2. View List of Records\n");
    printf("3. Modify Record\n");
    printf("4. View Payment\n");
    printf("5. Delete Record\n");
    printf("6. Exit\n");
}

int main(){
    int choice;
    char phoneNo[15];
    int x= 0;
    
    loadf(); 
    
    do {
        displayMenu();
        printf("Enter your choice %d: ", x + 1);
        if (scanf("%d", &choice) != 1) {
            printf("Invalid choice! Please enter a number.\n");
            x++;
            continue; 
        }

        switch (choice) {
        case 1:
            addRecord();
            break;
        case 2:
            viewRecords();
            break;
        case 3:
            printf("\nEnter phone number to modify record: ");
            scanf("%s", phoneNo);
            modifyRecord(phoneNo);
            break;
        case 4:
            printf("\nEnter phone number to view payment: ");
            scanf("%s", phoneNo);
            viewPayment(phoneNo);
            break;
        case 5:
            printf("\nEnter phone number to delete record: ");
            scanf("%s", phoneNo);
            deleteRecord(phoneNo);
            break;
        case 6:
            return 0;
        default:
            printf("\nInvalid choice! Please try again.\n");
        }
        x++;   
    } while (x < 100);
    printf("\nMaximum attempts reached.\n");
    return 0;
}