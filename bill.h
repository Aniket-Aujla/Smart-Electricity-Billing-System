#ifndef BILL_H
#define BILL_H

#include "customer.h"

int enterMeterReading(struct Customer *details, int customers);
void viewBill(struct Customer *details, int customers);

#endif
