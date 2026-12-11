#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "customer.h"
#include <conio.h>

int registerCustomer(struct Customer *details, int *customers)
{
    int n, i, j, comp, digit, result, length, valid=1;
    char cha;
    if (*customers >= 100)
    {
        printf("\n max. limit reached.....");
        return -1;
    }
    else
    {
        do
        {
            printf("\n How many customers you want to register :");
            result = scanf("%d", &n);
            if (result != 1)
            {
                printf("\nInvalid Input... Try Again...");
                while ((cha = getchar()) != '\n' && cha != EOF)
                    ;
            }
            else
            {
                if (n <= 0)
                {
                    printf("\n Invalid number...");
                    return -1;
                }
                else
                {
                    if ((*customers + n) > 100)
                    {
                        printf("\n max. limit exceed......");
                        return -1;
                    }
                    else
                    {
                        for (i = *customers; i < *customers + n; i++)
                        {
                            details[i].customer_id = 1001 + i;
                            details[i].payment_status = 0;
                            printf("\n Enter Customer's Name :");
                            scanf("%19s", details[i].name);
                            do
                            {
                                printf("\n Enter age :");
                                result = scanf("%d", &details[i].age);
                                if (result != 1)
                                {
                                    printf("\nInvalid Input... Try Again...");
                                    while ((cha = getchar()) != '\n' && cha != EOF)
                                        ;
                                }
                                else if (details[i].age < 18 || details[i].age > 100)
                                {
                                    printf("\n Invalid Age... Age must be 18-100...");
                                }
                            } while (result != 1 || details[i].age < 18 || details[i].age > 100);
                            printf("\n Enter Customer's Address :");
                            scanf("%49s", details[i].address);
                            while ((cha = getchar()) != '\n' && cha != EOF)
                                ;

                            do
                            {
                                comp = 1;

                                printf("\n Enter meter number :");
                                fgets(details[i].meter_no, sizeof(details[i].meter_no), stdin);
                                digit = 1;
                                length = strlen(details[i].meter_no);
                                if (details[i].meter_no[length - 1] != '\n')
                                {
                                    printf("\nMeter Number is more than 14 numbers... Try Again...");
                                    while ((cha = getchar()) != '\n' && cha != EOF);
                                    valid=0;
                                }

                                else
                                {
                                    if (details[i].meter_no[length - 1] == '\n')
                                    {
                                        valid=1;
                                        details[i].meter_no[length - 1] = '\0';
                                        length--;
                                        
                                    }
                                    for (j = 0; j < length; j++)
                                    {
                                        if (isdigit(details[i].meter_no[j]) == 0)
                                        {
                                            digit = 0;
                                            break;
                                        }
                                    }

                                    for (j = 0; j < i; j++)
                                    {
                                        if (strcmp(details[i].meter_no, details[j].meter_no) == 0)
                                        {
                                            comp = 0;
                                            printf("\n Meter number already exists! Try another.");
                                            break;
                                        }
                                    }
                                }

                            } while (comp == 0 || digit == 0 || valid==0);
                            do
                            {
                                printf("\n Enter contact number :");
                                scanf("%10s", details[i].contact);
                                while ((cha = getchar()) != '\n' && cha != EOF);
                                digit = 1;

                                for (j = 0; j < strlen(details[i].contact); j++)
                                {
                                    if (isdigit(details[i].contact[j]) == 0)
                                    {
                                        digit = 0;
                                        break;
                                    }
                                }
                            } while (strlen(details[i].contact) != 10 || digit == 0);
                            details[i].previous_reading = 0;
                            details[i].current_reading = 0;
                            details[i].unit_consumed = 0;
                            details[i].bill = 0;
                            details[i].payment_status = 0;
                        }
                        *customers = *customers + n;
                        return 0;
                    }
                }
            }
        } while (result != 1);
    }
    return -1;
}

void searchCustomer(struct Customer *details, int customers)
{
    int id, i, found = 0;
    printf("\n Enter Customer Id :");
    scanf("%d", &id);
    for (i = 0; i < customers; i++)
    {
        if (details[i].customer_id == id)
        {
            found = 1;
            printf("\n Details are as follow :");
            printf("\nCustomer ID : %d", details[i].customer_id);
            printf("\nname : %s", details[i].name);
            printf("\nage : %d", details[i].age);
            printf("\naddress : %s", details[i].address);
            printf("\nmeter no. : %s", details[i].meter_no);
            printf("\ncontact : %s", details[i].contact);
            if (details[i].payment_status == 0)
            {
                printf("\nPayment status : unpaid");
            }
            else if (details[i].payment_status == 1)
            {
                printf("\nPayment status : paid");
            }
            else
            {
                printf("\nPayment status : unknown");
            }
        }
    }
    if (found == 0)
    {
        printf("\n Customer ID does not exist....");
    }
}

int updateCustomer(struct Customer *details, int customers)
{
    int id, i, found = 0, choice, j, digit;
    printf("\n Enter Customer Id :");
    scanf("%d", &id);
    for (i = 0; i < customers; i++)
    {
        if (details[i].customer_id == id)
        {
            found = 1;
            printf("\n What do you want to update ? \n1. Name \n2. Age \n3. Address \n4. contact \n Enter your choice : ");
            int result = scanf("%d", &choice);
            switch (choice)
            {
            case 1:
                printf("\n Enter Customer's Name :");
                scanf("%19s", details[i].name);
                break;
            case 2:
                printf("\n Enter age :");
                scanf("%d", &details[i].age);
                while (details[i].age < 18 || details[i].age > 100)
                {
                    printf("\n Invalid Age.. Try Again....");
                    printf("\n Enter age :");
                    scanf("%d", &details[i].age);
                }
                break;
            case 3:
                printf("\n Enter Customer's Address :");
                scanf("%49s", details[i].address);
                break;
            case 4:
                do
                {
                    printf("\n Enter contact number :");
                    scanf("%10s", details[i].contact);
                    digit = 1;

                    for (j = 0; j < strlen(details[i].contact); j++)
                    {
                        if (isdigit(details[i].contact[j]) == 0)
                        {
                            digit = 0;
                            break;
                        }
                    }
                } while (strlen(details[i].contact) != 10 || digit == 0);
                break;
            default:
                printf("\n Invalid Choice.....");
                return -1;
            }
        }
    }
    if (found == 0)
    {
        printf("\n Customer ID does not exist....");
        return -1;
    }
    return 0;
}

int saveCustomers(struct Customer *details, int customers)
{
    FILE *fp;
    size_t written;

    fp = fopen("customers.dat", "wb");

    if (fp == NULL)
    {
        printf("\n Error opening customer file!");
        return -1;
    }

    written = fwrite(details, sizeof(struct Customer), customers, fp);

    if (written != (size_t)customers)
    {
        printf("\n Error saving customer records!");
        fclose(fp);
        return -1;
    }

    if (fclose(fp) != 0)
    {
        printf("\n Error closing customer file!");
        return -1;
    }

    printf("\n Customer records saved successfully!");
    return 0;
}

int loadCustomers(struct Customer *details)
{
    FILE *fp;
    int customers;

    fp = fopen("customers.dat", "rb");

    if (fp == NULL)
    {
        return 0;
    }

    customers = fread(details, sizeof(struct Customer), 100, fp);

    fclose(fp);

    printf("\n%d customers loaded successfully!", customers);

    return customers;
}

int markPayment(struct Customer *details, int customers)
{
    int id, i, found = 0, status;
    printf("\n Enter Customer Id :");
    scanf("%d", &id);
    for (i = 0; i < customers; i++)
    {
        if (details[i].customer_id == id)
        {
            found = 1;
            do
            {
                printf("\nPlease mark the payment status(1 for paid and 0 for unpaid) :");
                scanf("%d", &status);
                if (status == 0)
                {
                    details[i].payment_status = 0;
                    printf("\nMarked as Unpaid......");
                }
                else if (status == 1)
                {
                    details[i].payment_status = 1;
                    printf("\nMarked as paid......");
                }
                else
                {
                    printf("\nInavalid Input... Try Again...");
                }
            } while (status != 0 && status != 1);
            return 0;
        }
    }
    if (found == 0)
    {
        printf("\n Customer not found.....");
        return -1;
    }
    return -1;
}