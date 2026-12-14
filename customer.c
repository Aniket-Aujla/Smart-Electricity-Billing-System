#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "customer.h"

int registerCustomer(struct Customer *details, int *customers)
{
    int n, i, j, result, valid;
    char cha;

    if (*customers >= 100)
    {
        printf("\nMaximum customer limit reached.");
        return -1;
    }

    printf("\nHow many customers do you want to register: ");
    result = scanf("%d", &n);

    while (result != 1)
    {
        printf("\nInvalid input. Enter a number: ");
        while ((cha = getchar()) != '\n' && cha != EOF)
            ;
        result = scanf("%d", &n);
    }

    if (n <= 0 || (*customers + n) > 100)
    {
        printf("\nInvalid number of customers or maximum limit exceeded.");
        while ((cha = getchar()) != '\n' && cha != EOF)
            ;
        return -1;
    }

    for (i = *customers; i < *customers + n; i++)
    {
        details[i].customer_id = 1001 + i;
        printf("\nCustomer ID: %d", details[i].customer_id);

        printf("\nEnter customer's name (no spaces): ");
        scanf("%19s", details[i].name);

        do
        {
            printf("Enter age (18-100): ");
            result = scanf("%d", &details[i].age);
            if (result != 1)
            {
                printf("Invalid input. Enter a number.\n");
                while ((cha = getchar()) != '\n' && cha != EOF)
                    ;
            }
            else if (details[i].age < 18 || details[i].age > 100)
            {
                printf("Age must be between 18 and 100.\n");
            }
        } while (result != 1 || details[i].age < 18 || details[i].age > 100);

        printf("Enter address (no spaces): ");
        scanf("%49s", details[i].address);
        while ((cha = getchar()) != '\n' && cha != EOF)
            ;

        do
        {
            valid = 1;
            printf("Enter meter number (digits only, max 14 digits): ");
            if (fgets(details[i].meter_no, sizeof(details[i].meter_no), stdin) == NULL)
                return -1;

            j = (int)strlen(details[i].meter_no);
            if (j > 0 && details[i].meter_no[j - 1] == '\n')
                details[i].meter_no[j - 1] = '\0';
            else
            {
                printf("Meter number is too long. Try again.\n");
                while ((cha = getchar()) != '\n' && cha != EOF)
                    ;
                valid = 0;
            }

            j = 0;
            if (details[i].meter_no[0] == '\0')
                valid = 0;

            while (details[i].meter_no[j] != '\0')
            {
                if (!isdigit((unsigned char)details[i].meter_no[j]))
                    valid = 0;
                j++;
            }

            for (j = 0; j < i; j++)
            {
                if (strcmp(details[i].meter_no, details[j].meter_no) == 0)
                {
                    printf("Meter number already exists. Try another.\n");
                    valid = 0;
                }
            }

            if (!valid)
                printf("Invalid meter number. Use digits only.\n");

        } while (!valid);

        do
        {
            valid = 1;
            printf("Enter 10-digit contact number: ");
            scanf("%10s", details[i].contact);
            while ((cha = getchar()) != '\n' && cha != EOF)
                ;

            if (strlen(details[i].contact) != 10)
                valid = 0;

            for (j = 0; details[i].contact[j] != '\0'; j++)
            {
                if (!isdigit((unsigned char)details[i].contact[j]))
                    valid = 0;
            }

            if (!valid)
                printf("Contact must contain exactly 10 digits.\n");

        } while (!valid);

        details[i].previous_reading = 0;
        details[i].current_reading = 0;
        details[i].unit_consumed = 0;
        details[i].current_bill = 0;
        details[i].previous_due = 0;
        details[i].bill = 0;
        details[i].payment_status = 1;
    }

    *customers = *customers + n;
    printf("\nCustomer registration completed.");
    return 0;
}

void searchCustomer(struct Customer *details, int customers)
{
    int id, i, found = 0;

    printf("\nEnter Customer ID: ");
    if (scanf("%d", &id) != 1)
    {
        printf("Invalid ID.\n");
        while (getchar() != '\n')
            ;
        return;
    }

    for (i = 0; i < customers; i++)
    {
        if (details[i].customer_id == id)
        {
            found = 1;
            printf("\nCustomer ID : %d", details[i].customer_id);
            printf("\nName        : %s", details[i].name);
            printf("\nAge         : %d", details[i].age);
            printf("\nAddress     : %s", details[i].address);
            printf("\nMeter No.   : %s", details[i].meter_no);
            printf("\nContact     : %s", details[i].contact);
            printf("\nPayment     : %s", details[i].payment_status == 1 ? "Paid" : "Unpaid");
            break;
        }
    }

    if (!found)
        printf("\nCustomer ID does not exist.");
}

int updateCustomer(struct Customer *details, int customers)
{
    int id, i, choice, result, valid, j;
    char cha;

    printf("\nEnter Customer ID: ");
    if (scanf("%d", &id) != 1)
    {
        printf("Invalid ID.\n");
        while ((cha = getchar()) != '\n' && cha != EOF)
            ;
        return -1;
    }

    for (i = 0; i < customers; i++)
    {
        if (details[i].customer_id == id)
        {
            printf("\nWhat do you want to update?\n1. Name\n2. Age\n3. Address\n4. Contact\nEnter choice: ");
            result = scanf("%d", &choice);

            if (result != 1)
            {
                printf("Invalid choice.\n");
                while ((cha = getchar()) != '\n' && cha != EOF)
                    ;
                return -1;
            }

            switch (choice)
            {
            case 1:
                printf("Enter new name (no spaces): ");
                scanf("%19s", details[i].name);
                break;

            case 2:
                do
                {
                    printf("Enter new age (18-100): ");
                    result = scanf("%d", &details[i].age);
                    if (result != 1)
                    {
                        printf("Enter a number.\n");
                        while ((cha = getchar()) != '\n' && cha != EOF)
                            ;
                    }
                    else if (details[i].age < 18 || details[i].age > 100)
                        printf("Age must be between 18 and 100.\n");
                } while (result != 1 || details[i].age < 18 || details[i].age > 100);
                break;

            case 3:
                printf("Enter new address (no spaces): ");
                scanf("%49s", details[i].address);
                break;

            case 4:
                do
                {
                    valid = 1;
                    printf("Enter new 10-digit contact number: ");
                    scanf("%10s", details[i].contact);
                    while ((cha = getchar()) != '\n' && cha != EOF)
                        ;

                    if (strlen(details[i].contact) != 10)
                        valid = 0;

                    for (j = 0; details[i].contact[j] != '\0'; j++)
                    {
                        if (!isdigit((unsigned char)details[i].contact[j]))
                            valid = 0;
                    }

                    if (!valid)
                        printf("Contact must contain exactly 10 digits.\n");
                } while (!valid);
                break;

            default:
                printf("Invalid choice.");
                return -1;
            }

            printf("\nCustomer details updated.");
            return 0;
        }
    }

    printf("\nCustomer ID does not exist.");
    return -1;
}

int saveCustomers(struct Customer *details, int customers)
{
    FILE *fp;
    size_t written;

    fp = fopen("customers.dat", "wb");
    if (fp == NULL)
    {
        printf("\nError opening customer file.");
        return -1;
    }

    written = fwrite(details, sizeof(struct Customer), customers, fp);
    fclose(fp);

    if (written != (size_t)customers)
    {
        printf("\nError saving customer records.");
        return -1;
    }

    printf("\nCustomer records saved successfully.");
    return 0;
}

int loadCustomers(struct Customer *details)
{
    FILE *fp;
    int customers;

    fp = fopen("customers.dat", "rb");
    if (fp == NULL)
        return 0;

    customers = (int)fread(details, sizeof(struct Customer), 100, fp);
    fclose(fp);

    if (customers > 100)
        customers = 100;

    printf("\n%d customer(s) loaded.", customers);
    return customers;
}

int markPayment(struct Customer *details, int customers)
{
    int id, i, status, result;
    char cha;

    printf("\nEnter Customer ID: ");
    if (scanf("%d", &id) != 1)
    {
        printf("Invalid ID.\n");
        while ((cha = getchar()) != '\n' && cha != EOF);
        return -1;
    }

    for (i = 0; i < customers; i++)
    {
        if (details[i].customer_id == id)
        {
            if (details[i].bill <= 0)
            {
                printf("\nNo pending bill for this customer.");
                return -1;
            }

            do
            {
                printf("\nTotal Amount Due: Rs. %.2f", details[i].bill);
                printf("\nEnter payment status (1 = Paid, 0 = Unpaid): ");

                result = scanf("%d", &status);

                if (result != 1)
                {
                    printf("Invalid input. Enter 0 or 1.\n");
                    while ((cha = getchar()) != '\n' && cha != EOF);
                    status = -1;
                }
                else if (status != 0 && status != 1)
                    printf("Please enter only 0 or 1.\n");

            } while (status != 0 && status != 1);

            details[i].payment_status = status;

            if (status == 1)
            {
                details[i].bill = 0;
                details[i].previous_due = 0;

                printf("\nPayment completed successfully.");
            }
            else
                printf("\nPayment status updated to Unpaid.");

            return 0;
        }
    }

    printf("\nCustomer not found.");
    return -1;
}