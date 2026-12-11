#include <stdio.h>
#include "customer.h"
#include<conio.h>

int enterMeterReading(struct Customer *details, int customers)
{
    int id, i, found = 0;
    char ch;
    printf("\n Enter Customer Id :");
    scanf("%d", &id);
    for (i = 0; i < customers; i++)
    {
        if (details[i].customer_id == id)
        {
            found = 1;
            do
            {
                printf("\n Enter Current Reading :");
                scanf("%f", &details[i].current_reading);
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
    printf("\n Enter Customer Id :");
    scanf("%d", &id);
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

                   "\nTotal Bill        : %f",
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
