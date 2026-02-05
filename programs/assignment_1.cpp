#include <iostream>
using namespace std;

/* -------- Book Class -------- */
class Book {
public:
    int id;
    string title;
    bool borrowed;

    Book(int i, string t) {
        id = i;
        title = t;
        borrowed = false;
    }
};

/* -------- User Class -------- */
class User {
public:
    int id;
    string name;

    User(int i, string n) {
        id = i;
        name = n;
    }
};

/* -------- Library Class -------- */
class Library {
private:
    Book* books[10];   // fixed size for simplicity
    int count;

public:
    Library() {
        count = 0;
    }

    /* Add Book */
    void addBook(Book* b) {
        books[count] = b;
        count++;
        cout << "Book added.\n";
    }

    /* Remove Book by ID */
    void removeBook(int id) {
        for (int i = 0; i < count; i++) {
            if (books[i]->id == id) {
                books[i] = books[count - 1];
                count--;
                cout << "Book removed.\n";
                return;
            }
        }
        cout << "Book not found.\n";
    }

    /* Search Book by ID */
    void searchById(int id) {
        for (int i = 0; i < count; i++) {
            if (books[i]->id == id) {
                cout << "Found: " << books[i]->title << endl;
                return;
            }
        }
        cout << "Book not found.\n";
    }

    /* Search Book by Title */
    void searchByTitle(string title) {
        for (int i = 0; i < count; i++) {
            if (books[i]->title == title) {
                cout << "Found: ID " << books[i]->id << endl;
                return;
            }
        }
        cout << "Book not found.\n";
    }

    /* Borrow Book */
    void borrowBook(User u, int bookId) {
        for (int i = 0; i < count; i++) {
            if (books[i]->id == bookId && !books[i]->borrowed) {
                books[i]->borrowed = true;
                cout << u.name << " borrowed \"" << books[i]->title << "\"\n";
                return;
            }
        }
        cout << "Book unavailable.\n";
    }

    /* Return Book */
    void returnBook(User u, int bookId) {
        for (int i = 0; i < count; i++) {
            if (books[i]->id == bookId && books[i]->borrowed) {
                books[i]->borrowed = false;
                cout << u.name << " returned \"" << books[i]->title << "\"\n";
                return;
            }
        }
        cout << "Invalid return.\n";
    }

    /* Display All Books */
    void displayBooks() {
        for (int i = 0; i < count; i++) {
            cout << "ID: " << books[i]->id
                 << ", Title: " << books[i]->title
                 << ", Borrowed: "
                 << (books[i]->borrowed ? "Yes" : "No")
                 << endl;
        }
    }
};

/* -------- Main (Test Cases) -------- */
int main() {
    Library lib;

    User user1(1, "Alice");

    Book b1(1, "C++ Basics");
    Book b2(2, "OOP Concepts");
    Book b3(3, "Data Structures");

    lib.addBook(&b1);
    lib.addBook(&b2);
    lib.addBook(&b3);

    cout << "\nAll Books:\n";
    lib.displayBooks();

    cout << "\nSearch by ID:\n";
    lib.searchById(2);

    cout << "\nSearch by Title:\n";
    lib.searchByTitle("C++ Basics");

    cout << "\nBorrow Book:\n";
    lib.borrowBook(user1, 1);

    cout << "\nAfter Borrowing:\n";
    lib.displayBooks();

    cout << "\nReturn Book:\n";
    lib.returnBook(user1, 1);

    cout << "\nRemove Book:\n";
    lib.removeBook(3);

    cout << "\nFinal Library State:\n";
    lib.displayBooks();

    return 0;
}
