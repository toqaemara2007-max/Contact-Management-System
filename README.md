# Contact Management System
A C++ console application for managing contacts using a singly linked list and hash tables.

## Features
- Add contacts
- Search by ID or phone number
- Update a contact by ID
- Delete a contact by ID
- Display all contacts
- Reject duplicate IDs and phone numbers

## Data structures
- Singly Linked List: stores contacts and supports traversal, insertion, and deletion.
- Hash Table with separate chaining: provides lookup by ID and phone number.

## Build
Compile `main.cpp` with a C++11-or-newer compiler, for example:
`g++ -std=c++11 -Wall -Wextra -pedantic main.cpp -o ContactManagementSystem`

Run:
- Windows: `ContactManagementSystem.exe`
- Linux/macOS: `./ContactManagementSystem`

## Notes
This version keeps contacts in memory while the program is running. Data is not saved after the application closes.
