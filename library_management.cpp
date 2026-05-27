#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <vector>
#include <algorithm>

using namespace std;

// ─── Book Class ───────────────────────────────────────────────────────
class Book {
private:
    int    bookId;
    string title;
    string author;
    string category;
    int    totalCopies;
    int    availableCopies;

public:
    Book() {}
    Book(int id, string t, string a, string cat, int copies)
        : bookId(id), title(t), author(a), category(cat),
          totalCopies(copies), availableCopies(copies) {}

    // Getters
    int    getId()        const { return bookId; }
    string getTitle()     const { return title; }
    string getAuthor()    const { return author; }
    string getCategory()  const { return category; }
    int    getTotal()     const { return totalCopies; }
    int    getAvailable() const { return availableCopies; }

    // Issue / Return
    bool issueBook() {
        if (availableCopies <= 0) return false;
        availableCopies--;
        return true;
    }
    bool returnBook() {
        if (availableCopies >= totalCopies) return false;
        availableCopies++;
        return true;
    }

    void display() const {
        cout << left
             << setw(6)  << bookId
             << setw(28) << title.substr(0, 27)
             << setw(20) << author.substr(0, 19)
             << setw(12) << category.substr(0, 11)
             << setw(6)  << totalCopies
             << availableCopies << "\n";
    }
};

// ─── Member Class ─────────────────────────────────────────────────────
class Member {
private:
    int    memberId;
    string name;
    string contact;
    int    booksIssued;   // current count

public:
    Member() {}
    Member(int id, string n, string c)
        : memberId(id), name(n), contact(c), booksIssued(0) {}

    int    getId()          const { return memberId; }
    string getName()        const { return name; }
    string getContact()     const { return contact; }
    int    getBooksIssued() const { return booksIssued; }

    bool canIssue()  const { return booksIssued < 3; }  // max 3 books
    void incrementIssue()  { booksIssued++; }
    void decrementIssue()  { if (booksIssued > 0) booksIssued--; }

    void display() const {
        cout << left
             << setw(8)  << memberId
             << setw(22) << name.substr(0, 21)
             << setw(15) << contact.substr(0, 14)
             << booksIssued << "/3\n";
    }
};

// ─── Borrow Record ────────────────────────────────────────────────────
struct BorrowRecord {
    int  memberId;
    int  bookId;
    char issueDate[20];
    bool returned;
};

// ─── Raw structs for binary I/O ───────────────────────────────────────
struct RawBook {
    int  bookId;
    char title[50];
    char author[30];
    char category[20];
    int  totalCopies;
    int  availableCopies;
};

struct RawMember {
    int  memberId;
    char name[30];
    char contact[15];
    int  booksIssued;
};

// ─── File Names ───────────────────────────────────────────────────────
const string BOOKS_FILE   = "books.dat";
const string MEMBERS_FILE = "members.dat";
const string BORROW_FILE  = "borrows.dat";

// ─── Save / Load Books ────────────────────────────────────────────────
void saveBooks(const vector<Book>& books) {
    ofstream f(BOOKS_FILE, ios::binary | ios::trunc);
    for (const auto& b : books) {
        RawBook r;
        r.bookId          = b.getId();
        r.totalCopies     = b.getTotal();
        r.availableCopies = b.getAvailable();
        strncpy(r.title,    b.getTitle().c_str(),    49); r.title[49]    = '\0';
        strncpy(r.author,   b.getAuthor().c_str(),   29); r.author[29]   = '\0';
        strncpy(r.category, b.getCategory().c_str(), 19); r.category[19] = '\0';
        f.write(reinterpret_cast<const char*>(&r), sizeof(r));
    }
}

vector<Book> loadBooks() {
    vector<Book> books;
    ifstream f(BOOKS_FILE, ios::binary);
    if (!f) return books;
    RawBook r;
    while (f.read(reinterpret_cast<char*>(&r), sizeof(r))) {
        Book b(r.bookId, r.title, r.author, r.category, r.totalCopies);
        // restore available copies manually
        for (int i = 0; i < r.totalCopies - r.availableCopies; i++) b.issueBook();
        books.push_back(b);
    }
    return books;
}

// ─── Save / Load Members ──────────────────────────────────────────────
void saveMembers(const vector<Member>& members) {
    ofstream f(MEMBERS_FILE, ios::binary | ios::trunc);
    for (const auto& m : members) {
        RawMember r;
        r.memberId    = m.getId();
        r.booksIssued = m.getBooksIssued();
        strncpy(r.name,    m.getName().c_str(),    29); r.name[29]    = '\0';
        strncpy(r.contact, m.getContact().c_str(), 14); r.contact[14] = '\0';
        f.write(reinterpret_cast<const char*>(&r), sizeof(r));
    }
}

vector<Member> loadMembers() {
    vector<Member> members;
    ifstream f(MEMBERS_FILE, ios::binary);
    if (!f) return members;
    RawMember r;
    while (f.read(reinterpret_cast<char*>(&r), sizeof(r))) {
        Member m(r.memberId, r.name, r.contact);
        for (int i = 0; i < r.booksIssued; i++) m.incrementIssue();
        members.push_back(m);
    }
    return members;
}

// ─── Save / Load Borrow Records ───────────────────────────────────────
void saveBorrows(const vector<BorrowRecord>& records) {
    ofstream f(BORROW_FILE, ios::binary | ios::trunc);
    for (const auto& r : records)
        f.write(reinterpret_cast<const char*>(&r), sizeof(r));
}

vector<BorrowRecord> loadBorrows() {
    vector<BorrowRecord> records;
    ifstream f(BORROW_FILE, ios::binary);
    if (!f) return records;
    BorrowRecord r;
    while (f.read(reinterpret_cast<char*>(&r), sizeof(r)))
        records.push_back(r);
    return records;
}

// ─── Display Helpers ──────────────────────────────────────────────────
void printBookHeader() {
    cout << "\n" << string(75, '=') << "\n";
    cout << left
         << setw(6)  << "ID"
         << setw(28) << "Title"
         << setw(20) << "Author"
         << setw(12) << "Category"
         << setw(6)  << "Total"
         << "Avail\n";
    cout << string(75, '-') << "\n";
}

void printMemberHeader() {
    cout << "\n" << string(50, '=') << "\n";
    cout << left
         << setw(8)  << "Mem ID"
         << setw(22) << "Name"
         << setw(15) << "Contact"
         << "Issued\n";
    cout << string(50, '-') << "\n";
}

// ─── BOOK Operations ──────────────────────────────────────────────────
void addBook() {
    auto books = loadBooks();
    int id, copies; string title, author, category;

    cout << "\n--- Add New Book ---\n";
    cout << "Book ID    : "; cin >> id;
    for (const auto& b : books)
        if (b.getId() == id) { cout << "[ERROR] Book ID exists!\n"; return; }

    cin.ignore();
    cout << "Title      : "; getline(cin, title);
    cout << "Author     : "; getline(cin, author);
    cout << "Category   : "; getline(cin, category);
    cout << "No. Copies : "; cin >> copies;

    books.emplace_back(id, title, author, category, copies);
    saveBooks(books);
    cout << "[SUCCESS] Book added!\n";
}

void displayAllBooks() {
    auto books = loadBooks();
    if (books.empty()) { cout << "\n[INFO] No books found.\n"; return; }
    printBookHeader();
    for (const auto& b : books) b.display();
    cout << string(75, '=') << "\n";
    cout << "Total books: " << books.size() << "\n";
}

// ─── MEMBER Operations ────────────────────────────────────────────────
void addMember() {
    auto members = loadMembers();
    int id; string name, contact;

    cout << "\n--- Register New Member ---\n";
    cout << "Member ID : "; cin >> id;
    for (const auto& m : members)
        if (m.getId() == id) { cout << "[ERROR] Member ID exists!\n"; return; }

    cin.ignore();
    cout << "Name      : "; getline(cin, name);
    cout << "Contact   : "; getline(cin, contact);

    members.emplace_back(id, name, contact);
    saveMembers(members);
    cout << "[SUCCESS] Member registered!\n";
}

void displayAllMembers() {
    auto members = loadMembers();
    if (members.empty()) { cout << "\n[INFO] No members found.\n"; return; }
    printMemberHeader();
    for (const auto& m : members) m.display();
    cout << string(50, '=') << "\n";
}

// ─── ISSUE Book ───────────────────────────────────────────────────────
void issueBook() {
    auto books   = loadBooks();
    auto members = loadMembers();
    auto borrows = loadBorrows();
    int  bookId, memberId;

    cout << "\n--- Issue Book ---\n";
    cout << "Member ID : "; cin >> memberId;
    cout << "Book ID   : "; cin >> bookId;

    Member* mp = nullptr;
    for (auto& m : members) if (m.getId() == memberId) { mp = &m; break; }
    if (!mp) { cout << "[ERROR] Member not found!\n"; return; }
    if (!mp->canIssue()) { cout << "[ERROR] Member has reached 3-book limit!\n"; return; }

    Book* bp = nullptr;
    for (auto& b : books) if (b.getId() == bookId) { bp = &b; break; }
    if (!bp) { cout << "[ERROR] Book not found!\n"; return; }
    if (!bp->issueBook()) { cout << "[ERROR] No copies available!\n"; return; }

    mp->incrementIssue();

    // Log borrow record
    BorrowRecord rec;
    rec.memberId = memberId;
    rec.bookId   = bookId;
    rec.returned = false;
    time_t now = time(0);
    strncpy(rec.issueDate, ctime(&now), 19); rec.issueDate[19] = '\0';
    borrows.push_back(rec);

    saveBooks(books);
    saveMembers(members);
    saveBorrows(borrows);
    cout << "[SUCCESS] Book \"" << bp->getTitle() << "\" issued to " << mp->getName() << "\n";
}

// ─── RETURN Book ──────────────────────────────────────────────────────
void returnBook() {
    auto books   = loadBooks();
    auto members = loadMembers();
    auto borrows = loadBorrows();
    int  bookId, memberId;

    cout << "\n--- Return Book ---\n";
    cout << "Member ID : "; cin >> memberId;
    cout << "Book ID   : "; cin >> bookId;

    bool found = false;
    for (auto& r : borrows) {
        if (r.memberId == memberId && r.bookId == bookId && !r.returned) {
            r.returned = true;
            found = true;
            break;
        }
    }
    if (!found) { cout << "[ERROR] No active issue record found!\n"; return; }

    for (auto& b : books)   if (b.getId()   == bookId)   { b.returnBook();       break; }
    for (auto& m : members) if (m.getId()   == memberId) { m.decrementIssue();   break; }

    saveBooks(books);
    saveMembers(members);
    saveBorrows(borrows);
    cout << "[SUCCESS] Book returned successfully!\n";
}

// ─── SEARCH ───────────────────────────────────────────────────────────
void searchBook() {
    auto books = loadBooks();
    int choice; string keyword;

    cout << "\n--- Search Book ---\n";
    cout << "1. Search by Title\n2. Search by Author\nChoice: "; cin >> choice;
    cin.ignore();
    cout << "Enter keyword: "; getline(cin, keyword);

    // case-insensitive: lowercase both
    string kw = keyword;
    transform(kw.begin(), kw.end(), kw.begin(), ::tolower);

    bool found = false;
    printBookHeader();
    for (const auto& b : books) {
        string field = (choice == 2) ? b.getAuthor() : b.getTitle();
        transform(field.begin(), field.end(), field.begin(), ::tolower);
        if (field.find(kw) != string::npos) {
            b.display();
            found = true;
        }
    }
    if (!found) cout << "[INFO] No matching books found.\n";
    else cout << string(75, '=') << "\n";
}

// ─── VIEW Borrow History ──────────────────────────────────────────────
void viewBorrowHistory() {
    auto borrows = loadBorrows();
    if (borrows.empty()) { cout << "\n[INFO] No borrow records.\n"; return; }

    cout << "\n" << string(60, '=') << "\n";
    cout << left << setw(10) << "MemberID" << setw(10) << "BookID"
         << setw(22) << "Issue Date" << "Status\n";
    cout << string(60, '-') << "\n";
    for (const auto& r : borrows) {
        cout << left << setw(10) << r.memberId
             << setw(10) << r.bookId
             << setw(22) << r.issueDate
             << (r.returned ? "Returned" : "Issued") << "\n";
    }
    cout << string(60, '=') << "\n";
}

// ─── Main Menu ────────────────────────────────────────────────────────
void showMenu() {
    cout << "\n";
    cout << "╔══════════════════════════════════════╗\n";
    cout << "║      LIBRARY MANAGEMENT SYSTEM       ║\n";
    cout << "╠══════════════════════════════════════╣\n";
    cout << "║  1. Add Book                         ║\n";
    cout << "║  2. Display All Books                ║\n";
    cout << "║  3. Search Book (Title / Author)     ║\n";
    cout << "║  4. Register Member                  ║\n";
    cout << "║  5. Display All Members              ║\n";
    cout << "║  6. Issue Book                       ║\n";
    cout << "║  7. Return Book                      ║\n";
    cout << "║  8. View Borrow History              ║\n";
    cout << "║  9. Exit                             ║\n";
    cout << "╚══════════════════════════════════════╝\n";
    cout << "Enter choice: ";
}

int main() {
    cout << "\n  Welcome to Library Management System\n";
    int choice;
    do {
        showMenu();
        cin >> choice;
        switch (choice) {
            case 1: addBook();           break;
            case 2: displayAllBooks();   break;
            case 3: searchBook();        break;
            case 4: addMember();         break;
            case 5: displayAllMembers(); break;
            case 6: issueBook();         break;
            case 7: returnBook();        break;
            case 8: viewBorrowHistory(); break;
            case 9: cout << "\nGoodbye!\n"; break;
            default: cout << "[ERROR] Invalid choice!\n";
        }
    } while (choice != 9);

    return 0;
}
