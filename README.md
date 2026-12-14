# Contact Management System

A C++ desktop GUI application for managing contacts using a Singly Linked List and Hash Tables.

## Features
- Add new contacts.
- Search contacts by ID.
- Search contacts by phone number.
- Update existing contacts.
- Delete contacts.
- Display all contacts in a list.
- Prevent duplicate contact IDs and phone numbers.
- Clear input fields.

## User Interface
The application provides a Windows graphical user interface built using the Win32 API.

## Data Structures
- **Singly Linked List:** Stores and manages contact records.
- **Hash Tables:** Provide fast searching by contact ID and phone number.
- **Separate Chaining:** Handles hash collisions.

## Technologies
- C++
- Windows API (Win32)
- Code::Blocks IDE

## How to Run
1. Open `ContactManagementGUI.cbp` using Code::Blocks.
2. Build the project.
3. Run the application.

## Note
Contacts are stored in memory while the application is running. They are not permanently saved after closing the application.
