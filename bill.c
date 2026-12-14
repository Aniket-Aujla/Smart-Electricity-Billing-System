
#include <stdio.h>
#include "customer.h"
#include "bill.h"

int enterMeterReading(struct Customer *details, int customers)
{
    int id, i, result;
    char ch;
    float due, current_bill;

    printf("\nEnter Customer ID: ");
    if (scanf("%d", &id) != 1)
    {
        printf("Invalid ID.\n");
        while (getchar() != '\n');
        return -1;
    }

    for (i = 0; i < customers; i++)
    {
        if (details[i].customer_id == id)
        {
            do
            {
                printf("Enter current meter reading: ");
                result = scanf("%f", &details[i].current_reading);

                if (result != 1)
                {
                    printf("Invalid reading. Enter a number.\n");
                    while (getchar() != '\n');
                    details[i].current_reading = -1;
                }
                else if (details[i].current_reading < 0)
                    printf("Reading cannot be negative.\n");
                else if (details[i].current_reading < details[i].previous_reading)
                {
                    printf("\nCurrent reading is less than previous reading.");
                    printf("\nReset previous reading to zero? (y/n): ");
                    scanf(" %c", &ch);

                    if (ch == 'y' || ch == 'Y')
                        details[i].previous_reading = 0;
                    else
                        printf("\nTry again.");
                }
            } while (details[i].current_reading < 0 ||
                     details[i].current_reading < details[i].previous_reading);

            /* Store previous unpaid bill */
            due = details[i].payment_status == 0 ? details[i].bill : 0;

            /* Calculate units consumed */
            details[i].unit_consumed = details[i].current_reading -
                                       details[i].previous_reading;

            /* Calculate current month's bill */
            if (details[i].unit_consumed <= 100)
                current_bill = details[i].unit_consumed * 3;
            else if (details[i].unit_consumed <= 200)
                current_bill = 300 + ((details[i].unit_consumed - 100) * 5);
            else
                current_bill = 800 + ((details[i].unit_consumed - 200) * 7);

            /* Store current and previous bills separately */
            details[i].current_bill = current_bill;
            details[i].previous_due = due;

            /* Calculate total amount due */
            details[i].bill = current_bill + due;

            if (due > 0)
                printf("\nPrevious unpaid amount added: Rs. %.2f", due);

            printf("\nUnits consumed: %.2f", details[i].unit_consumed);
            printf("\nCurrent month's bill: Rs. %.2f", details[i].current_bill);
            printf("\nPrevious unpaid bill: Rs. %.2f", details[i].previous_due);
            printf("\nTotal amount due: Rs. %.2f", details[i].bill);

            details[i].payment_status = 0;
            details[i].previous_reading = details[i].current_reading;

            return 0;
        }
    }

    printf("\nCustomer not found.");
    return -1;
}

void viewBill(struct Customer *details, int customers)
{
    int id, i;

    printf("\nEnter Customer ID: ");
    if (scanf("%d", &id) != 1)
    {
        printf("\nInvalid ID.");
        while (getchar() != '\n');
        return;
    }

    for (i = 0; i < customers; i++)
    {
        if (details[i].customer_id == id)
        {
            printf("\n========== ELECTRICITY BILL ==========");

            printf("\nCustomer ID       : %d", details[i].customer_id);
            printf("\nCustomer Name     : %s", details[i].name);
            printf("\nMeter Number      : %s", details[i].meter_no);

            printf("\nPrevious Reading  : %.2f",
                   details[i].current_reading - details[i].unit_consumed);
            printf("\nCurrent Reading   : %.2f", details[i].current_reading);
            printf("\nUnits Consumed    : %.2f", details[i].unit_consumed);

            printf("\nCurrent Bill      : Rs. %.2f", details[i].current_bill);
            printf("\nPrevious Due      : Rs. %.2f", details[i].previous_due);
            printf("\nTotal Amount Due  : Rs. %.2f", details[i].bill);

            if (details[i].payment_status == 1)
                printf("\nPayment Status    : Paid");
            else
                printf("\nPayment Status    : Unpaid");

            printf("\n======================================");
            return;
        }
    }

    printf("\nCustomer not found.");
}
