# Smart Electricity Billing System

A console-based Electricity Billing System developed in **C** using structures, functions, file handling, and modular programming.

The project helps manage electricity customers, calculate bills according to predefined unit slabs, and track payment status.

## Features

- Customer Registration
- Unique Customer ID Generation
- Customer Search
- Customer Details Management
- Electricity Bill Generation
- Slab-Based Bill Calculation
- Payment Status Management
- File Handling for Data Storage
- Modular Programming Using Header and Source Files
- Automatic Compilation and Execution Using `run.exe`

## Electricity Bill Calculation

The bill is calculated according to the following slabs:

| Units Consumed | Rate |
|---|---|
| 0–100 Units | ₹3 per unit |
| 101–200 Units | ₹5 per additional unit |
| Above 200 Units | ₹7 per additional unit |

### Example

For 250 units:

- First 100 units = ₹300
- Next 100 units = ₹500
- Remaining 50 units = ₹350

**Total Bill = ₹1,150**

## Technologies Used

- C Programming Language
- GCC Compiler
- File Handling
- Structures
- Functions
- Windows Command Prompt

## Project Structure

```text
Smart-Electricity-Billing-System/
│
├── main.c
├── customer.c
├── customer.h
├── bill.c
├── bill.h
├── run.c
├── run.exe
├── .gitignore
└── README.md
```

## How to Run

### Method 1: Automatic Compilation

1. Download or clone the repository.
2. Ensure GCC is installed and accessible through PATH.
3. Double-click `run.exe`.
4. The launcher automatically compiles the project and executes the program.

### Method 2: Manual Compilation

Open a terminal in the project directory and execute:

```bash
gcc main.c customer.c bill.c -o SMART_METER
```

Run the program:

```bash
SMART_METER.exe
```

## Requirements

- Windows OS
- GCC Compiler (MinGW or compatible)
- Basic knowledge of C programming

## Purpose

This project was developed as a **BCA programming mini-project** to demonstrate practical implementation of C programming concepts, including structures, functions, modular programming, and file handling.

## Author

Aniket

## License

This project is open-source and available for educational purposes.
