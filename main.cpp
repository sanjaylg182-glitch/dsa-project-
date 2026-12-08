
#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;

// ---------- BOOK LINKED LIST ----------
struct Book {
    int id, year;
    string title, author, category;
    Book* next;
};

// ---------- CATEGORY BST ----------
struct Node {
    string category;
    vector<Book*> books;
    Node *left, *right;

    Node(string c) : category(c), left(nullptr), right(nullptr) {}
};

Book* head = nullptr;
Node* root = nullptr;
vector<Book*> idIndex, titleIndex;

// ---------- BST INSERTION ----------
Node* insert(Node* r, string c) {
    if (!r) return new Node(c);

    if (c < r->category)
        r->left = insert(r->left, c);
    else if (c > r->category)
        r->right = insert(r->right, c);

    return r;
}

// ---------- BST SEARCH ----------
Node* findCategory(Node* r, string c) {
    while (r) {
        if (c == r->category) return r;
        r = (c < r->category) ? r->left : r->right;
    }
    return nullptr;
}

// ---------- DISPLAY BOOK ----------
void display(Book* b) {
    cout << "\nID: " << b->id
         << "\nTitle: " << b->title
         << "\nAuthor: " << b->author
         << "\nCategory: " << b->category
         << "\nYear: " << b->year << "\n";
}

// ---------- SORTING ----------
void sortBooks() {
    idIndex.clear();
    titleIndex.clear();

    for (Book* p = head; p; p = p->next) {
        idIndex.push_back(p);
        titleIndex.push_back(p);
    }

    sort(idIndex.begin(), idIndex.end(),
         [](Book* a, Book* b) { return a->id < b->id; });

    sort(titleIndex.begin(), titleIndex.end(),
         [](Book* a, Book* b) {
             return a->title < b->title;
         });
}

// ---------- BINARY SEARCH BY ID ----------
Book* searchID(int id) {
    int low = 0, high = (int)idIndex.size() - 1;

    while (low <= high) {
        int mid = low + (high - low) / 2;

        if (idIndex[mid]->id == id)
            return idIndex[mid];

        if (idIndex[mid]->id < id)
            low = mid + 1;
        else
            high = mid - 1;
    }
    return nullptr;
}

// ---------- BINARY SEARCH BY TITLE ----------
Book* searchTitle(string title) {
    int low = 0, high = (int)titleIndex.size() - 1;

    while (low <= high) {
        int mid = low + (high - low) / 2;

        if (titleIndex[mid]->title == title)
            return titleIndex[mid];

        if (titleIndex[mid]->title < title)
            low = mid + 1;
        else
            high = mid - 1;
    }
    return nullptr;
}

// ---------- ADD BOOK ----------
void addBook() {
    int id, year;
    string title, author, category;

    cout << "Enter ID: ";
    cin >> id;

    if (id <= 0 || searchID(id)) {
        cout << "Invalid or duplicate ID!\n";
        return;
    }

    cin.ignore();
    cout << "Enter title: ";
    getline(cin, title);

    cout << "Enter author: ";
    getline(cin, author);

    cout << "Enter category: ";
    getline(cin, category);

    cout << "Enter year: ";
    cin >> year;

    if (title.empty() || author.empty() || category.empty()) {
        cout << "Fields cannot be empty!\n";
        return;
    }

    Book* b = new Book{id, year, title, author, category, head};
    head = b;

    root = insert(root, category);
    Node* c = findCategory(root, category);
    c->books.push_back(b);

    sortBooks();
    cout << "Book added successfully!\n";
}

// ---------- DISPLAY ALL BOOKS ----------
void displayAll() {
    for (Book* b : titleIndex)
        display(b);
}

// ---------- SEARCH BOOK ----------
void searchBook() {
    int choice;
    cout << "1. Search by ID\n2. Search by title\n";
    cin >> choice;

    Book* result = nullptr;

    if (choice == 1) {
        int id;
        cout << "Enter ID: ";
        cin >> id;
        result = searchID(id);
    }
    else if (choice == 2) {
        string title;
        cin.ignore();
        cout << "Enter title: ";
        getline(cin, title);
        result = searchTitle(title);
    }

    if (result) display(result);
    else cout << "Book not found!\n";
}

// ---------- CATEGORY RECOMMENDATION ----------
void recommend() {
    string category;
    cin.ignore();
    cout << "Enter category: ";
    getline(cin, category);

    Node* c = findCategory(root, category);

    if (!c || c->books.empty()) {
        cout << "No books found!\n";
        return;
    }

    for (Book* b : c->books)
        display(b);
}

// ---------- MEMORY CLEANUP ----------
void freeTree(Node* r) {
    if (!r) return;
    freeTree(r->left);
    freeTree(r->right);
    delete r;
}

void freeBooks() {
    while (head) {
        Book* temp = head;
        head = head->next;
        delete temp;
    }
}

// ---------- MAIN ----------
int main() {
    int choice;

    do {
        cout << "\n===== BOOK RECOMMENDATION SYSTEM =====\n";
        cout << "1. Add Book\n";
        cout << "2. Display Books (Sorted)\n";
        cout << "3. Search Book\n";
        cout << "4. Recommend by Category\n";
        cout << "5. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: addBook(); break;
            case 2: displayAll(); break;
            case 3: searchBook(); break;
            case 4: recommend(); break;
            case 5: cout << "Goodbye!\n"; break;
            default: cout << "Invalid choice!\n";
        }
    } while (choice != 5);

    idIndex.clear();
    titleIndex.clear();
    freeTree(root);
    freeBooks();

    return 0;
}
