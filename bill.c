#include <stdio.h>
#include "customer.h"
#include<conio.h>

static float readReading(void)
{
    char line[32], extra;
    float value;
    while (1)
    {
        printf("\n Enter Current Reading :");
        if (readLine(line, sizeof(line)) && sscanf(line, "%f %c", &value, &extra) == 1 && value >= 0 && value <= 10000000)
        {
            return value;
        }
        printf("\n Invalid reading. Enter a number, 0 or more.");
    }
}

int enterMeterReading(struct Customer *details, int customers)
{
    int id, i, found = 0;
    char ch;
    float due;
    id = readInt("\n Enter Customer Id :", 1, 1000000);
    for (i = 0; i < customers; i++)
    {
        if (details[i].customer_id == id)
        {
            found = 1;
            do
            {
                details[i].current_reading = readReading();
                if (details[i].current_reading < details[i].previous_reading)
                {
                    printf("\n Current reading is less than previous reading"
                    "\n Do you want to reset previous reading ? (y/n) :");
                    ch=getch();
                    if(ch=='y' || ch=='Y')
                    {
                        details[i].previous_reading=0;

                    }
                    else
                    {
                        printf("\n Try Again...");
                    }
                }
            } while (details[i].current_reading < details[i].previous_reading);
            due = details[i].payment_status == 0 ? details[i].bill : 0;
            details[i].unit_consumed = details[i].current_reading - details[i].previous_reading;
            if (details[i].unit_consumed <= 100)
            {
                details[i].bill = details[i].unit_consumed * 3;
                printf("\n User Total Bill is : %f", details[i].bill);
            }
            else if (details[i].unit_consumed > 100 && details[i].unit_consumed <= 200)
            {
                details[i].bill = 300 + ((details[i].unit_consumed - 100) * 5);
                printf("\n User Total Bill is : %f", details[i].bill);
            }
            else
            {
                details[i].bill = 800 + ((details[i].unit_consumed - 200) * 7);
                printf("\n User Total Bill is : %f", details[i].bill);
            }
            if (due > 0)
            {
                details[i].bill += due;
                printf("\n Unpaid amount added : %f \n Amount due : %f", due, details[i].bill);
            }
            details[i].payment_status = 0;
            details[i].previous_reading=details[i].current_reading;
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



void viewBill(struct Customer *details, int customers)
{
    int id, i, found = 0;
    id = readInt("\n Enter Customer Id :", 1, 1000000);
    for (i = 0; i < customers; i++)
    {
        if (details[i].customer_id == id)
        {
            found = 1;
            printf("\n========== ELECTRICITY BILL ==========\n"

                   "\nCustomer ID       : %d"
                   "\nCustomer Name     : %s"
                   "\nMeter Number      : %s\n"

                   "\nPrevious Reading  : %f"
                   "\nCurrent Reading  : %f"
                   "\nUnits Consumed    : %f\n"

                   "\nAmount Due/Paid   : %f",
                   details[i].customer_id,
                   details[i].name,
                   details[i].meter_no,
                   details[i].current_reading-details[i].unit_consumed,
                   details[i].current_reading,
                   details[i].unit_consumed,
                   details[i].bill);
            if (details[i].payment_status == 1)
            {
                printf(
                    "\nPayment Status    : Paid\n"

                    "\n======================================");
            }
            else
            {
                printf(
                    "\nPayment Status    : Unpaid\n"

                    "\n======================================");
            }
        }
    }
    if (found == 0)
    {
        printf("\n Customer not found.....");
    }
}
