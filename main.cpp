#include <iostream>
#include <fstream>
using namespace std;

// Maximum number of books the system can hold
const int MAX_BOOKS = 100;

// Structure to store book information
struct Book {
    int id;
    char title[50];
    char author[50];
    int quantity;
    bool isFavorite; // To mark favorite books
};

// Function declarations
void loadFromFile(Book* books, int& count);
void saveToFile(Book* books, int count);
void addBook(Book* books, int& count);
void displayBooks(Book* books, int count);
void menu(const string& userName); // Display main menu

// Placeholders for new features
void searchBook(Book* books, int count);
void updateBook(Book* books, int count);
void deleteBook(Book* books, int& count);
void toggleFavorite(Book* books, int count);
void displayFavoriteBooks(Book* books, int count);


int main() {
    Book books[MAX_BOOKS]; // Array to store book records
    int bookCount = 0;  // Current number of books
    
    string userName;
    
    ifstream fin("user.txt");
    if(fin) {
        getline(fin, userName);
        cout << "Welcome back, " << userName << "!\n";
    } else {
        cout << "Welcome to the JIT Library Management System!\n";
        cout << "Please enter your name: ";
        getline(cin, userName);
        cout << "Hello, " << userName << "! This is the JIT Library Management System.\n\n";
        ofstream fout("user.txt");
        fout << userName;
        fout.close();
    }

    // Load existing data from file at startup
    loadFromFile(books, bookCount);

    int choice;
    do {
        menu(userName); // Display menu
        cin >> choice;

        switch(choice) {
            case 1:
                addBook(books, bookCount);
                break;
            case 2:
                displayBooks(books, bookCount);
                break;
            case 3:
                searchBook(books, bookCount); // Placeholder
                break;
            case 4:
                updateBook(books, bookCount); // Placeholder
                break;
            case 5:
                deleteBook(books, bookCount); // Placeholder
                break;
            case 6:
                toggleFavorite(books, bookCount); // Placeholder
                break;
            case 7:
                displayFavoriteBooks(books, bookCount); // Placeholder
                break;
            case 8:
                saveToFile(books, bookCount);
                cout << "Exiting... Data saved.\n";
                break;
            default:
                cout << "Invalid choice. Try again.\n";
        }
    } while(choice != 8);

    return 0;
}

// Function to display the main menu
void menu(const string& userName) {
    cout << "\n===== JIT Library Management System =====\n";
    cout << "Hello, " << userName << "!\n";
    cout << "1. Add New Book\n";
    cout << "2. Display All Books\n";
    cout << "3. Search Book\n";
    cout << "4. Update Book\n";
    cout << "5. Delete Book\n";
    cout << "6. Mark / Unmark Favorite\n";
    cout << "7. View Favorite Books\n";
    cout << "8. Save & Exit\n";
    cout << "Enter your choice: ";
}

// Function to add a book
void addBook(Book* books, int& count) {
    if(count >= MAX_BOOKS) {
        cout << "Library full! Cannot add more books.\n";
        return;
    }

    cout << "Enter Book ID: ";
    cin >> books[count].id;
    cin.ignore(); // Clear newline from input buffer

    cout << "Enter Book Title: ";
    cin.getline(books[count].title, 50);

    cout << "Enter Author Name: ";
    cin.getline(books[count].author, 50);

    cout << "Enter Quantity: ";
    cin >> books[count].quantity;

    books[count].isFavorite = false; // Default favorite = false
    count++;

    cout << "Book added successfully!\n";
}

// Function to display all books
void displayBooks(Book* books, int count) {
    if(count == 0) {
        cout << "No books in the library.\n";
        return;
    }

    cout << "\nID\tTitle\tAuthor\tQty\tFav\n";
    cout << "--------------------------------------\n";
    for(int i = 0; i < count; i++) {
        cout << books[i].id << "\t" 
             << books[i].title << "\t" 
             << books[i].author << "\t" 
             << books[i].quantity << "\t"
             << (books[i].isFavorite ? "Yes" : "No") << "\n";
    }
}

// Function to load data from file
void loadFromFile(Book* books, int& count) {
    cout<< "Loading..." << endl;
    ifstream fin("library.txt");
    if(!fin) {
        cout << "No existing data found. Starting fresh.\n";
        return;
    }

    count = 0;
    while(fin >> books[count].id) {
        fin.ignore(); // Ignore whitespace
        fin.getline(books[count].title, 50);
        fin.getline(books[count].author, 50);
        fin >> books[count].quantity >> books[count].isFavorite;
        fin.ignore();
        count++;
    }

    fin.close();
    cout << count << " books loaded successfully.\n";
}

// Function to save data to file
void saveToFile(Book* books, int count) {
    ofstream fout("library.txt");
    for(int i = 0; i < count; i++) {
        fout << books[i].id << "\n"
             << books[i].title << "\n"
             << books[i].author << "\n"
             << books[i].quantity << "\n"
             << books[i].isFavorite << "\n";
    }
    fout.close();
}


// Placeholder functions for features 3-7
void searchBook(Book* books, int count) { cout << "[SearchBook feature not implemented yet]\n"; }
void updateBook(Book* books, int count) { cout << "[UpdateBook feature not implemented yet]\n"; }
void deleteBook(Book* books, int& count) { cout << "[DeleteBook feature not implemented yet]\n"; }
void toggleFavorite(Book* books, int count) { cout << "[ToggleFavorite feature not implemented yet]\n"; }
void displayFavoriteBooks(Book* books, int count) { cout << "[DisplayFavoriteBooks feature not implemented yet]\n"; }