    #ifndef CUSTOMER_H
    #define CUSTOMER_H

    struct Customer
    {
        int customer_id;
        char name[20];
        int age;
        char address[50], meter_no[15], contact[11];
        float previous_reading;
        float current_reading;
        float unit_consumed;
        float bill;
        int payment_status;
    };

    int registerCustomer(struct Customer *details, int *customers);
    void searchCustomer(struct Customer *details, int customers);
    int updateCustomer(struct Customer *details, int customers);
    int saveCustomers(struct Customer *details, int customers);
    int loadCustomers(struct Customer *details);
    int markPayment(struct Customer *details, int customers);

    #endif