# Smart Electricity Billing System

My first C programming project: a menu-driven electricity billing system.

## Features
- Register new customers
- Search customer records
- Update customer details
- Enter meter readings
- Generate electricity bills using slab rates
- View customer bills
- Track payment status
- Save and load customer records using file handling

## Technologies Used
- C Programming
- Structures
- Functions
- Arrays
- File Handling
- Standard C Libraries

## Billing Slabs
- 0–100 units: ₹3 per unit
- 101–200 units: ₹5 per additional unit
- Above 200 units: ₹7 per additional unit

## How to Use

Windows only: the program uses `conio.h`.

1. Clone or download this repository to your computer.
2. Open the project folder in VS Code.
3. Make sure GCC is installed and available in your terminal.
4. Compile the source files using:

   ```bash
   gcc main.c customer.c bill.c -o SMART_METER
   ```

5. Run the compiled program:

   ```bash
   .\SMART_METER.exe
   ```

6. Use the menu to register customers, manage records, enter meter readings, generate bills, and track payments.

### Data Storage
Customer records are stored locally in `customers.dat` using C file handling. The program automatically loads saved records when started and saves changes after successful operations.


## About
This project was developed as a learning project to practice C programming and build a real-world application.
