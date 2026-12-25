# Library Management Mini System using Structures in C

## Project Description

The Library Management Mini System is a menu-driven C program that helps maintain basic library book and issue details while the program is running. It uses structures, arrays, functions, and decision-making statements.

## Features

1. Add a book with its ID, title, author, and number of copies.
2. Display all books and their available copies.
3. Search for a book using its ID.
4. Issue a book to a student when a copy is available.
5. Return a book using the student ID and book ID.
6. Display the books that are currently issued.
7. Exit the program.

## Concepts Used

- Structures (`struct Book` and `struct Issue`)
- Arrays of structures
- Functions
- `if` and `switch` statements
- `for` and `while` loops
- Input and output functions

## How to Compile and Run

### Using GCC on Windows

1. Open Command Prompt in the folder containing `library_management.c`.
2. Compile the program:

   ```bash
   gcc library_management.c -o library_management.exe
   ```

3. Run the program:

   ```bash
   library_management.exe
   ```

### Using GCC on Linux or macOS

1. Open a terminal in the folder containing `library_management.c`.
2. Compile the program:

   ```bash
   gcc library_management.c -o library_management
   ```

3. Run the program:

   ```bash
   ./library_management
   ```

## Important Note

This is a basic mini project. Book and issue details are stored in arrays while the program is running. The records are temporary and are lost when the program is closed. The program does not use file handling or a database.

## Team Members

| S. No. | Name | Register Number |
|---:|---|---|
| 1 | Monikha Shri K C | 7376261EC291 |
| 2 | Narmatha R | 7376261EC305 |
| 3 | Nathiya R | 7376261EC307 |
