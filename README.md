# Telephone Directory in C

A simple menu-driven telephone directory program written in C.

This project was built to practice working with structures, file handling, and basic record management in C. The program stores contact information in a binary file and allows users to manage contacts through a terminal-based interface.

## Features

- Add new contacts
- View all stored contacts
- Search contacts by name
- Update existing contact information
- Delete contacts
- Prevent duplicate contact names

## Data Stored

Each contact record contains:

- Name
- Phone Number
- Address

All records are stored in a binary file called `contacts.dat`.

## Program Preview

<img width="470" height="222" alt="image" src="https://github.com/user-attachments/assets/1486de4b-76ba-42d8-85c3-ecdfd8fd85bf" />

## Concepts Used

- C structures
- File handling (`fopen`, `fread`, `fwrite`)
- Input validation
- Case-insensitive string comparison
- Menu-driven program design

## How to Run

**_Compile the program:_**   gcc directory.c -o directory

_**Run the program:**_       ./directory
