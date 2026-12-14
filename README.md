# Address Book Management System

A menu-driven contact management application written in C.

## Features

- Add new contacts
- Search contacts by name, phone number, or email
- Edit existing contact details
- Delete contacts after confirmation
- Display contacts sorted by name, phone number, or email
- Save and load contact details using file handling

## Project Files

| File | Description |
|---|---|
| `main.c` | Main menu and program execution |
| `contact.c` | Contact creation, search, edit, delete, and listing operations |
| `contact.h` | Contact structures and function declarations |
| `file.c` | Saving and loading contact records |
| `file.h` | File-handling function declarations |

## Compile

Make sure GCC is installed, then run:

```bash
gcc main.c contact.c file.c -o address_book
```

## Run

On Linux:

```bash
./address_book
```

On Windows:

```bash
address_book.exe
```

## Data Storage

The program uses a local file named `contacts.txt` to store contact details. This file is generated or updated when the program saves contacts. It is excluded from this repository so personal contact information is not published.

## Language

C
