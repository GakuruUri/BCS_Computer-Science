# BCS_Computer-Science
Repository for all BCS Comp Sci related subjects

# Online Library Management System (C++)

## Course
BSD 122 – Object-Oriented Programming I

## Assignment Description
This project implements a simple Online Library Management System using Object-Oriented Programming (OOP) principles in C++. The system demonstrates how real-world entities can be modeled as classes and how they interact with each other.

---

## System Design

The system is composed of three main classes:

### 1. Book Class
Represents a book in the library.
- Attributes:
  - `id` – unique identifier for the book
  - `title` – name of the book
  - `borrowed` – indicates whether the book is borrowed
- Responsibility:
  - Store book details and borrowing status

### 2. User Class
Represents a library user.
- Attributes:
  - `id` – user identifier
  - `name` – user name
- Responsibility:
  - Represent a person who can borrow books

### 3. Library Class
Manages all library operations.
- Responsibilities:
  - Store books
  - Add books to the library
  - Display all books
  - Borrow books
  - Return books

---

## OOP Concepts Applied

- **Encapsulation**  
  Data and behavior are grouped inside classes.

- **Abstraction**  
  Complex library operations are simplified through class methods.

- **Object Interaction**  
  The `Library` class interacts with `Book` and `User` objects.

---

## Test Cases Implemented

The `main()` function acts as a test suite:
1. Adding books to the library (positive case)
2. Displaying all books
3. Borrowing an available book (positive case)
4. Borrowing an already borrowed book (negative case)
5. Returning a borrowed book (positive case)
6. Returning a non-borrowed book (negative case)

---

