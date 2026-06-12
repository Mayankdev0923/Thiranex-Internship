#include <iostream>
#include <fstream>
#include <vector>
#include <string>

using namespace std;

class Book {
public:
    int isbn;
    string title;
    string author;
    bool available;
    
    Book() {}
    Book(int i, string t, string a) : isbn(i), title(t), author(a), available(true) {}
};

class Member {
public:
    int memberId;
    string name;
    
    Member() {}
    Member(int m, string n) : memberId(m), name(n) {}
};

class BorrowRecord {
public:
    int isbn;
    int memberId;
    
    BorrowRecord() {}
    BorrowRecord(int i, int m) : isbn(i), memberId(m) {}
};

class Library {
private:
    vector<Book> books;
    vector<Member> members;
    vector<BorrowRecord> records;
    
public:
    Library() {
        loadBooks();
        loadMembers();
        loadRecords();
    }
    
    void loadBooks() {
        ifstream f("books.txt");
        int isbn;
        string title, author;
        int avail;
        char comma;
        
        while (f >> isbn >> comma) {
            getline(f, title, ',');
            getline(f, author, ',');
            f >> avail;
            f.ignore();
            
            Book b(isbn, title, author);
            b.available = (avail == 1);
            books.push_back(b);
        }
        f.close();
    }
    
    void loadMembers() {
        ifstream f("members.txt");
        int id;
        string name;
        char comma;
        
        while (f >> id >> comma) {
            getline(f, name);
            members.push_back(Member(id, name));
        }
        f.close();
    }
    
    void loadRecords() {
        ifstream f("records.txt");
        int isbn, memberId;
        char comma;
        
        while (f >> isbn >> comma >> memberId) {
            f.ignore();
            records.push_back(BorrowRecord(isbn, memberId));
        }
        f.close();
    }
    
    void saveBooks() {
        ofstream f("books.txt");
        for (auto &b : books) {
            f << b.isbn << "," << b.title << "," << b.author << "," 
              << (b.available ? 1 : 0) << "\n";
        }
        f.close();
    }
    
    void saveMembers() {
        ofstream f("members.txt");
        for (auto &m : members) {
            f << m.memberId << "," << m.name << "\n";
        }
        f.close();
    }
    
    void saveRecords() {
        ofstream f("records.txt");
        for (auto &r : records) {
            f << r.isbn << "," << r.memberId << "\n";
        }
        f.close();
    }
    
    void addBook() {
        Book b;
        cout << "ISBN: ";
        cin >> b.isbn;
        cin.ignore();
        cout << "Title: ";
        getline(cin, b.title);
        cout << "Author: ";
        getline(cin, b.author);
        b.available = true;
        
        books.push_back(b);
        saveBooks();
        cout << "Book added!\n";
    }
    
    void addMember() {
        Member m;
        cout << "Member ID: ";
        cin >> m.memberId;
        cin.ignore();
        cout << "Name: ";
        getline(cin, m.name);
        
        members.push_back(m);
        saveMembers();
        cout << "Member added!\n";
    }
    
    Book* findBook(int isbn) {
        for (auto &b : books) {
            if (b.isbn == isbn) return &b;
        }
        return NULL;
    }
    
    Member* findMember(int id) {
        for (auto &m : members) {
            if (m.memberId == id) return &m;
        }
        return NULL;
    }
    
    void issueBook() {
        int isbn, memberId;
        cout << "ISBN: ";
        cin >> isbn;
        cout << "Member ID: ";
        cin >> memberId;
        
        Book *b = findBook(isbn);
        Member *m = findMember(memberId);
        
        if (!b) {
            cout << "Book not found!\n";
            return;
        }
        if (!m) {
            cout << "Member not found!\n";
            return;
        }
        if (!b->available) {
            cout << "Book not available!\n";
            return;
        }
        
        b->available = false;
        records.push_back(BorrowRecord(isbn, memberId));
        saveBooks();
        saveRecords();
        cout << "Book issued!\n";
    }
    
    void returnBook() {
        int isbn, memberId;
        cout << "ISBN: ";
        cin >> isbn;
        cout << "Member ID: ";
        cin >> memberId;
        
        for (int i = 0; i < records.size(); i++) {
            if (records[i].isbn == isbn && records[i].memberId == memberId) {
                records.erase(records.begin() + i);
                
                Book *b = findBook(isbn);
                if (b) b->available = true;
                
                saveBooks();
                saveRecords();
                cout << "Book returned!\n";
                return;
            }
        }
        cout << "Record not found!\n";
    }
    
    void searchTitle() {
        string title;
        cin.ignore();
        cout << "Title: ";
        getline(cin, title);
        
        bool found = false;
        for (auto &b : books) {
            if (b.title.find(title) != string::npos) {
                cout << b.isbn << " | " << b.title << " | " << b.author 
                     << " | " << (b.available ? "Available" : "Not Available") << "\n";
                found = true;
            }
        }
        if (!found) cout << "No books found!\n";
    }
    
    void searchAuthor() {
        string author;
        cin.ignore();
        cout << "Author: ";
        getline(cin, author);
        
        bool found = false;
        for (auto &b : books) {
            if (b.author.find(author) != string::npos) {
                cout << b.isbn << " | " << b.title << " | " << b.author 
                     << " | " << (b.available ? "Available" : "Not Available") << "\n";
                found = true;
            }
        }
        if (!found) cout << "No books found!\n";
    }
    
    void displayBooks() {
        if (books.empty()) {
            cout << "No books!\n";
            return;
        }
        for (auto &b : books) {
            cout << b.isbn << " | " << b.title << " | " << b.author 
                 << " | " << (b.available ? "Available" : "Not Available") << "\n";
        }
    }
    
    void displayMembers() {
        if (members.empty()) {
            cout << "No members!\n";
            return;
        }
        for (auto &m : members) {
            cout << m.memberId << " | " << m.name << "\n";
        }
    }
};

int main() {
    Library lib;
    int choice;
    
    cout << "Library Management System\n";
    
    while (true) {
        cout << "\n1. Add Book\n2. Add Member\n3. Issue Book\n4. Return Book\n";
        cout << "5. Search by Title\n6. Search by Author\n7. Display Books\n";
        cout << "8. Display Members\n9. Exit\nChoice: ";
        cin >> choice;
        
        switch (choice) {
            case 1:
                lib.addBook();
                break;
            case 2:
                lib.addMember();
                break;
            case 3:
                lib.issueBook();
                break;
            case 4:
                lib.returnBook();
                break;
            case 5:
                lib.searchTitle();
                break;
            case 6:
                lib.searchAuthor();
                break;
            case 7:
                lib.displayBooks();
                break;
            case 8:
                lib.displayMembers();
                break;
            case 9:
                return 0;
            default:
                cout << "Invalid!\n";
        }
    }
    return 0;
}