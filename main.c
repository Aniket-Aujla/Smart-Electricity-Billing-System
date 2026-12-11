#include <stdio.h>
#include <stdlib.h>
#include "customer.h"
#include "bill.h"
#include <conio.h>

int main()
{
    struct Customer details[100];
    int customers = 0, choice,result=0;
    char cha;

    customers = loadCustomers(details);
    do
    {
        do
        {
            printf("\n1. Register Customer"
                   "\n2. Search Customer"
                   "\n3. Update Customer"
                   "\n4. Enter Meter Reading And Generate Bill"
                   "\n5. View Bill"
                   "\n6. Mark Payment"
                   "\n7. Exit"
                   "\nEnter your choice: ");
            result = scanf("%d", &choice);
            if(result==0)
            {
                printf("\nInvalid Input... Try Again...");
                while ((cha = getchar()) != '\n' && cha != EOF);
            }    

        }while(result==0);
        switch(choice)
        {
        case 1:
            if (registerCustomer(details, &customers) == 0)
            {
                saveCustomers(details, customers);
            }
            printf("\nTotal registered customers: %d", customers);
            break;
        case 2:
            searchCustomer(details, customers);
            break;

        case 3:
            if (updateCustomer(details, customers) == 0)
            {
                saveCustomers(details, customers);
            }
            break;
        case 4:
            if (enterMeterReading(details, customers) == 0)
            {
                saveCustomers(details, customers);
            }
            break;
        case 5:
            viewBill(details, customers);
            break;
        case 6:
            if (markPayment(details, customers) == 0)
            {
                saveCustomers(details, customers);
            }
            break;
        case 7:
            exit(0);
        default:
            printf("\n Invalid choice.... Try again....");
        }
        printf("\nWant to continue (y/n).... :");
        cha = getch();
    } while (cha == 'y' || cha == 'Y');
    return 0;
}