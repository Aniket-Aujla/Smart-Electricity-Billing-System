#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "customer.h"
#include <conio.h>

/* Reads one line. Returns 0 if it was too long for the buffer. */
int readLine(char *buf, int size)
{
    int c, fits = 1;
    size_t len;
    if (fgets(buf, size, stdin) == NULL)
    {
        exit(0); /* input closed */
    }
    len = strlen(buf);
    if (len > 0 && buf[len - 1] == '\n')
    {
        buf[len - 1] = '\0';
    }
    else
    {
        while ((c = getchar()) != '\n' && c != EOF)
        {
            fits = 0;
        }
    }
    return fits;
}

/* Keeps asking until a whole number from min to max is typed. */
int readInt(const char *prompt, int min, int max)
{
    char line[32], extra;
    int value;
    while (1)
    {
        printf("%s", prompt);
        if (readLine(line, sizeof(line)) && sscanf(line, "%d %c", &value, &extra) == 1 && value >= min && value <= max)
        {
            return value;
        }
        printf("\n Invalid input. Enter a number from %d to %d.", min, max);
    }
}

static void readText(const char *prompt, char *buf, int size)
{
    while (1)
    {
        printf("%s", prompt);
        if (readLine(buf, size) && buf[0] != '\0')
        {
            return;
        }
        printf("\n Enter 1 to %d characters.", size - 1);
    }
}

static int allDigits(const char *s)
{
    if (*s == '\0')
    {
        return 0;
    }
    for (; *s != '\0'; s++)
    {
        if (!isdigit((unsigned char)*s))
        {
            return 0;
        }
    }
    return 1;
}

static void readContact(char *contact)
{
    char line[32];
    while (1)
    {
        printf("\n Enter contact number :");
        if (readLine(line, sizeof(line)) && strlen(line) == 10 && allDigits(line))
        {
            strcpy(contact, line);
            return;
        }
        printf("\n Contact number must be exactly 10 digits.");
    }
}

static void readMeter(struct Customer *details, int i)
{
    char line[32];
    int j;
    while (1)
    {
        printf("\n Enter meter number :");
        if (!readLine(line, sizeof(line)) || strlen(line) >= sizeof(details[i].meter_no) || !allDigits(line))
        {
            printf("\n Meter number must be 1 to %d digits.", (int)sizeof(details[i].meter_no) - 1);
            continue;
        }
        for (j = 0; j < i; j++)
        {
            if (strcmp(line, details[j].meter_no) == 0)
            {
                break;
            }
        }
        if (j < i)
        {
            printf("\n Meter number already exists! Try another.");
            continue;
        }
        strcpy(details[i].meter_no, line);
        return;
    }
}

int registerCustomer(struct Customer *details, int *customers)
{
    int n, i;
    if (*customers >= 100)
    {
        printf("\n max. limit reached.....");
        return -1;
    }
    n = readInt("\n How many customers you want to register :", 1, 100 - *customers);
    for (i = *customers; i < *customers + n; i++)
    {
        details[i].customer_id = 1001 + i;
        readText("\n Enter Customer's Name :", details[i].name, sizeof(details[i].name));
        details[i].age = readInt("\n Enter age :", 18, 100);
        readText("\n Enter Customer's Address :", details[i].address, sizeof(details[i].address));
        readMeter(details, i);
        readContact(details[i].contact);
        details[i].previous_reading = 0;
        details[i].current_reading = 0;
        details[i].unit_consumed = 0;
        details[i].bill = 0;
        details[i].payment_status = 0;
    }
    *customers = *customers + n;
    return 0;
}

void searchCustomer(struct Customer *details, int customers)
{
    int id, i, found = 0;
    id = readInt("\n Enter Customer Id :", 1, 1000000);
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
    int id, i, found = 0, choice;
    id = readInt("\n Enter Customer Id :", 1, 1000000);
    for (i = 0; i < customers; i++)
    {
        if (details[i].customer_id == id)
        {
            found = 1;
            choice = readInt("\n What do you want to update ? \n1. Name \n2. Age \n3. Address \n4. contact \n Enter your choice : ", 1, 4);
            switch (choice)
            {
            case 1:
                readText("\n Enter Customer's Name :", details[i].name, sizeof(details[i].name));
                break;
            case 2:
                details[i].age = readInt("\n Enter age :", 18, 100);
                break;
            case 3:
                readText("\n Enter Customer's Address :", details[i].address, sizeof(details[i].address));
                break;
            case 4:
                readContact(details[i].contact);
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
    id = readInt("\n Enter Customer Id :", 1, 1000000);
    for (i = 0; i < customers; i++)
    {
        if (details[i].customer_id == id)
        {
            found = 1;
            status = readInt("\nPlease mark the payment status(1 for paid and 0 for unpaid) :", 0, 1);
            details[i].payment_status = status;
            printf(status == 1 ? "\nMarked as paid......" : "\nMarked as Unpaid......");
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