#include <iostream>
#include <fstream>
#include <vector>
#include <string>
using namespace std;

class Book {
public:
    int bookID;
    string title;
    string author;
    bool issued;

    void inputBook() {
        cout << "Enter Book ID: ";
        cin >> bookID;
        cin.ignore();

        cout << "Enter Book Title: ";
        getline(cin, title);

        cout << "Enter Author Name: ";
        getline(cin, author);

        issued = false;
    }

    void displayBook() {
        cout << "\nBook ID   : " << bookID;
        cout << "\nTitle     : " << title;
        cout << "\nAuthor    : " << author;
        cout << "\nStatus    : " << (issued ? "Issued" : "Available") << endl;
        cout << "-----------------------------\n";
    }
};

class Member {
public:
    int memberID;
    string name;

    void inputMember() {
        cout << "Enter Member ID: ";
        cin >> memberID;
        cin.ignore();

        cout << "Enter Member Name: ";
        getline(cin, name);
    }

    void displayMember() {
        cout << "\nMember ID : " << memberID;
        cout << "\nName      : " << name << endl;
        cout << "-----------------------------\n";
    }
};

vector<Book> books;
vector<Member> members;

// ---------------- FILE HANDLING ----------------

void saveBooks() {
    ofstream fout("books.txt");
    for (auto &b : books) {
        fout << b.bookID << endl;
        fout << b.title << endl;
        fout << b.author << endl;
        fout << b.issued << endl;
    }
    fout.close();
}

void loadBooks() {
    ifstream fin("books.txt");
    if (!fin) return;

    Book b;
    while (fin >> b.bookID) {
        fin.ignore();
        getline(fin, b.title);
        getline(fin, b.author);
        fin >> b.issued;
        fin.ignore();
        books.push_back(b);
    }
    fin.close();
}

void saveMembers() {
    ofstream fout("members.txt");
    for (auto &m : members) {
        fout << m.memberID << endl;
        fout << m.name << endl;
    }
    fout.close();
}

void loadMembers() {
    ifstream fin("members.txt");
    if (!fin) return;

    Member m;
    while (fin >> m.memberID) {
        fin.ignore();
        getline(fin, m.name);
        members.push_back(m);
    }
    fin.close();
}

// ---------------- BOOK FUNCTIONS ----------------

void addBook() {
    Book b;
    b.inputBook();
    books.push_back(b);
    saveBooks();
    cout << "Book added successfully!\n";
}

void displayBooks() {
    if (books.empty()) {
        cout << "No books found!\n";
        return;
    }

    cout << "\n===== BOOK LIST =====\n";
    for (auto &b : books) {
        b.displayBook();
    }
}

void searchByTitle() {
    string searchTitle;
    cin.ignore();
    cout << "Enter book title to search: ";
    getline(cin, searchTitle);

    bool found = false;
    for (auto &b : books) {
        if (b.title == searchTitle) {
            b.displayBook();
            found = true;
        }
    }

    if (!found)
        cout << "Book not found!\n";
}

void searchByAuthor() {
    string searchAuthor;
    cin.ignore();
    cout << "Enter author name to search: ";
    getline(cin, searchAuthor);

    bool found = false;
    for (auto &b : books) {
        if (b.author == searchAuthor) {
            b.displayBook();
            found = true;
        }
    }

    if (!found)
        cout << "Book not found!\n";
}

void issueBook() {
    int id;
    cout << "Enter Book ID to issue: ";
    cin >> id;

    for (auto &b : books) {
        if (b.bookID == id) {
            if (b.issued) {
                cout << "Book is already issued!\n";
            } else {
                b.issued = true;
                saveBooks();
                cout << "Book issued successfully!\n";
            }
            return;
        }
    }

    cout << "Book not found!\n";
}

void returnBook() {
    int id;
    cout << "Enter Book ID to return: ";
    cin >> id;

    for (auto &b : books) {
        if (b.bookID == id) {
            if (!b.issued) {
                cout << "Book was not issued!\n";
            } else {
                b.issued = false;
                saveBooks();
                cout << "Book returned successfully!\n";
            }
            return;
        }
    }

    cout << "Book not found!\n";
}

// ---------------- MEMBER FUNCTIONS ----------------

void addMember() {
    Member m;
    m.inputMember();
    members.push_back(m);
    saveMembers();
    cout << "Member added successfully!\n";
}

void displayMembers() {
    if (members.empty()) {
        cout << "No members found!\n";
        return;
    }

    cout << "\n===== MEMBER LIST =====\n";
    for (auto &m : members) {
        m.displayMember();
    }
}

// ---------------- MAIN MENU ----------------

int main() {
    loadBooks();
    loadMembers();

    int choice;

    do {
        cout << "\n========== LIBRARY MANAGEMENT SYSTEM ==========\n";
        cout << "1. Add Book\n";
        cout << "2. Display All Books\n";
        cout << "3. Search Book by Title\n";
        cout << "4. Search Book by Author\n";
        cout << "5. Issue Book\n";
        cout << "6. Return Book\n";
        cout << "7. Add Member\n";
        cout << "8. Display Members\n";
        cout << "9. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                addBook();
                break;
            case 2:
                displayBooks();
                break;
            case 3:
                searchByTitle();
                break;
            case 4:
                searchByAuthor();
                break;
            case 5:
                issueBook();
                break;
            case 6:
                returnBook();
                break;
            case 7:
                addMember();
                break;
            case 8:
                displayMembers();
                break;
            case 9:
                cout << "Exiting program...\n";
                break;
            default:
                cout << "Invalid choice! Try again.\n";
        }

    } while (choice != 9);

    return 0;
}