#include <stdio.h>
#include <stdlib.h>
#include "customer.h"
#include "bill.h"

int main()
{
    struct Customer details[100];
    int customers = 0, choice, result;
    char cha;

    customers = loadCustomers(details);

    do
    {
        printf("\n\n========== SMART ELECTRICITY BILLING SYSTEM ==========");
        printf("\n1. Register Customer");
        printf("\n2. Search Customer");
        printf("\n3. Update Customer");
        printf("\n4. Enter Meter Reading And Generate Bill");
        printf("\n5. View Bill");
        printf("\n6. Mark Payment");
        printf("\n7. Exit");
        printf("\nEnter your choice: ");

        result = scanf("%d", &choice);
        if (result != 1)
        {
            printf("\nInvalid input. Please enter a number.");
            while ((cha = getchar()) != '\n' && cha != EOF);
            choice = 0;
        }

        switch (choice)
        {
        case 1:
            if (registerCustomer(details, &customers) == 0)
                saveCustomers(details, customers);
            printf("\nTotal registered customers: %d", customers);
            break;

        case 2:
            searchCustomer(details, customers);
            break;

        case 3:
            if (updateCustomer(details, customers) == 0)
                saveCustomers(details, customers);
            break;

        case 4:
            if (enterMeterReading(details, customers) == 0)
                saveCustomers(details, customers);
            break;

        case 5:
            viewBill(details, customers);
            break;

        case 6:
            if (markPayment(details, customers) == 0)
                saveCustomers(details, customers);
            break;

        case 7:
            saveCustomers(details, customers);
            printf("\nExiting program...");
            return 0;

        default:
            printf("\nInvalid choice. Try again.");
        }

        printf("\nWant to continue (y/n): ");
        scanf(" %c", &cha);
        while ((result = getchar()) != '\n' && result != EOF);

    } while (cha == 'y' || cha == 'Y');

    saveCustomers(details, customers);
    return 0;
}
