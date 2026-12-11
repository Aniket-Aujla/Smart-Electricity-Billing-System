#ifndef BILL_H
#define BILL_H

int enterMeterReading(struct Customer *details, int customers);
int bill(struct Customer *details, int customers);
void viewBill(struct Customer *details, int customers);

#endif