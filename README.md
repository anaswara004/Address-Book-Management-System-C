
# 📒 Address Book Management System in C

A menu-driven, console-based Address Book Management System developed using C programming. It allows users to manage contact information through a command-line interface using structures, modular programming, and file handling.

## ✨ Features

- **Create Contacts** – Add new contacts with details such as name, phone number, and email address.
- **Search Contacts** – Search for existing contacts using available contact information.
- **Edit Contacts** – Update the details of existing contacts.
- **Delete Contacts** – Remove unwanted contacts from the address book.
- **List Contacts** – Display saved contacts.
- **File Handling** – Store contact information in files for persistent data storage.
- **Input Validation** – Perform basic validation of user inputs to maintain accurate contact information.

## 🛠️ Technologies Used

- C Programming
- Structures
- Functions and Modular Programming
- Arrays and Strings
- File Handling
- Pointers
- Header Files
- Standard C Libraries

## 📂 Project Structure

```text
AddressBook-C/
│
├── main.c          # Main function and menu-driven interface
├── contact.c       # Contact management operations
├── contact.h       # Contact structures and function declarations
├── file.c          # File handling operations
├── file.h          # File handling function declarations
├── README.md       # Project documentation
└── .gitignore      # Files excluded from version control
```

## 🚀 Getting Started

### Prerequisites

Before running this project, make sure you have:

- GCC compiler
- Linux, Windows (with GCC/MinGW), or WSL
- Terminal or command-line interface

### Installation

Clone the repository:

```bash
git clone https://github.com/anaswara004/AddressBook-C.git
```

Navigate to the project directory:

```bash
cd AddressBook-C
```

### Compilation

Compile the source files using GCC:

```bash
gcc main.c contact.c file.c -o AddressBook
```

### Run the Program

On Linux or macOS:

```bash
./AddressBook
```

On Windows:

```bash
AddressBook.exe
```

## 📋 Program Interface

The Address Book provides a menu-driven interface through the terminal.

Example menu:

```text
========== ADDRESS BOOK ==========

1. Create Contact
2. Search Contact
3. Edit Contact
4. Delete Contact
5. List Contacts
6. Save Contacts
7. Exit

Enter your choice:
```



## 💾 Data Storage

The project uses file handling to store contact information.

Contact details can be saved to a file and retrieved when required, helping maintain contact records between program executions.

## 📚 Concepts Demonstrated

This project demonstrates the practical implementation of:

- **Structures** – Organizing contact information.
- **Functions** – Dividing the program into reusable modules.
- **Arrays and Strings** – Managing contact records and text data.
- **File Handling** – Reading and writing contact information.
- **Pointers** – Working with memory and data references.
- **Header Files** – Organizing declarations across multiple source files.
- **Modular Programming** – Maintaining a structured and readable codebase.

## 🎯 Project Objective

The main objective of this project is to strengthen C programming skills by developing a console-based contact management system that demonstrates data management, modular programming, and file operations.

## 👩‍💻 Author

**Anaswara Jathish**

GitHub: [anaswara004](https://github.com/anaswara004)
