
#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <cctype>
#include <sstream>
using namespace std;

// ---------- LINKED LIST ----------
struct Book {
    int id, year;
    string title, author, category;
    Book* next;
};

// ---------- HELPER FUNCTIONS ----------
string trim(const string& s) {
    size_t a = s.find_first_not_of(" \t\r\n");
    return a == string::npos ? "" :
        s.substr(a, s.find_last_not_of(" \t\r\n") - a + 1);
}

string keyOf(const string& s) {
    string key = trim(s);
    transform(key.begin(), key.end(), key.begin(),
        [](unsigned char c) { return static_cast<char>(tolower(c)); });
    return key;
}

bool readInt(const string& prompt, int& value) {
    string line;
    while (cout << prompt && getline(cin, line)) {
        stringstream ss(trim(line));
        char extra;
        if (ss >> value && !(ss >> extra)) return true;
        cout << "Invalid input! Enter a valid integer.\n";
    }
    return false;
}

bool readText(const string& prompt, string& value) {
    while (cout << prompt && getline(cin, value)) {
        value = trim(value);
        if (!value.empty()) return true;
        cout << "Input cannot be empty!\n";
    }
    return false;
}

void displayBook(const Book* b) {
    cout << "\n---------------------------\n"
         << "ID       : " << b->id << '\n'
         << "Title    : " << b->title << '\n'
         << "Author   : " << b->author << '\n'
         << "Category : " << b->category << '\n'
         << "Year     : " << b->year << '\n'
         << "---------------------------\n";
}

// ---------- BINARY SEARCH TREE ----------
struct CategoryNode {
    string key, name;
    vector<Book*> books;
    CategoryNode *left = nullptr, *right = nullptr;

    CategoryNode(const string& s) : key(keyOf(s)), name(s) {}
};

Book* head = nullptr;
CategoryNode* root = nullptr;
vector<Book*> idIndex, titleIndex;

// Find category or insert it if missing
CategoryNode* getCategory(CategoryNode*& node, const string& name) {
    if (!node) return node = new CategoryNode(name);

    string key = keyOf(name);

    if (key < node->key) return getCategory(node->left, name);
    if (key > node->key) return getCategory(node->right, name);

    return node;
}

// Search for an existing category
CategoryNode* findCategory(CategoryNode* node, const string& name) {
    string key = keyOf(name);

    while (node && node->key != key)
        node = key < node->key ? node->left : node->right;

    return node;
}

// ---------- SORTING ----------
void rebuildIndexes() {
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
            string x = keyOf(a->title), y = keyOf(b->title);
            return x == y ? a->id < b->id : x < y;
        });
}

// ---------- BINARY SEARCH BY ID ----------
Book* binarySearchById(int id) {
    int low = 0, high = static_cast<int>(idIndex.size()) - 1;

    while (low <= high) {
        int mid = low + (high - low) / 2;

        if (idIndex[mid]->id == id) return idIndex[mid];
        if (idIndex[mid]->id < id) low = mid + 1;
        else high = mid - 1;
    }

    return nullptr;
}

// ---------- BINARY SEARCH BY TITLE ----------
int binarySearchByTitle(const string& title) {
    string key = keyOf(title);
    int low = 0, high = static_cast<int>(titleIndex.size());

    // Find the first matching title
    while (low < high) {
        int mid = low + (high - low) / 2;

        if (keyOf(titleIndex[mid]->title) < key)
            low = mid + 1;
        else
            high = mid;
    }

    return low < static_cast<int>(titleIndex.size()) &&
           keyOf(titleIndex[low]->title) == key ? low : -1;
}

void searchByTitle(const string& title) {
    string key = keyOf(title);
    int first = binarySearchByTitle(key), count = 0;

    if (first == -1) {
        cout << "\nBook not found!\n";
        return;
    }

    // Display every book with the same title
    for (int i = first; i < static_cast<int>(titleIndex.size()) &&
         keyOf(titleIndex[i]->title) == key; ++i) {
        displayBook(titleIndex[i]);
        ++count;
    }

    cout << "\nMatching books: " << count << '\n';
}

// ---------- ADD BOOK ----------
void addBook() {
    int id, year;
    string title, author, category;

    while (true) {
        if (!readInt("Enter Book ID: ", id)) return;

        if (id <= 0)
            cout << "ID must be positive!\n";
        else if (binarySearchById(id))
            cout << "Duplicate ID! This ID already exists.\n";
        else
            break;
    }

    if (!readText("Enter Title: ", title) ||
        !readText("Enter Author: ", author) ||
        !readText("Enter Category: ", category))
        return;

    while (true) {
        if (!readInt("Enter Publication Year: ", year)) return;
        if (year > 0) break;
        cout << "Year must be positive!\n";
    }

    // Create and insert book into linked list
    Book* b = new Book{id, year, title, author, category, head};
    head = b;

    // Add book pointer to its BST category
    getCategory(root, category)->books.push_back(b);

    rebuildIndexes();
    cout << "\nBook added successfully!\n";
}

// ---------- DISPLAY ALL BOOKS ----------
void displayAllBooks() {
    if (titleIndex.empty()) {
        cout << "\nNo books available!\n";
        return;
    }

    cout << "\n===== ALL BOOKS (SORTED BY TITLE) =====\n";
    for (Book* b : titleIndex) displayBook(b);

    cout << "\nTotal books: " << titleIndex.size() << '\n';
}

// ---------- SEARCH BOOK ----------
void searchBook() {
    int choice;

    cout << "\n===== SEARCH BOOK =====\n"
         << "1. Search by ID\n"
         << "2. Search by Title\n";

    if (!readInt("Enter choice: ", choice)) return;

    if (choice == 1) {
        int id;
        if (!readInt("Enter Book ID: ", id)) return;

        Book* b = binarySearchById(id);
        if (b) displayBook(b);
        else cout << "\nBook not found!\n";
    }
    else if (choice == 2) {
        string title;
        if (readText("Enter Book Title: ", title))
            searchByTitle(title);
    }
    else {
        cout << "\nInvalid search choice!\n";
    }
}

// ---------- RECOMMEND BY CATEGORY ----------
void recommendByCategory() {
    string category;
    if (!readText("Enter Category: ", category)) return;

    CategoryNode* node = findCategory(root, category);

    if (!node) {
        cout << "\nCategory not found!\n";
        return;
    }

    cout << "\n===== BOOKS IN " << node->name << " =====\n";

    for (Book* b : node->books)
        displayBook(b);

    cout << "\nTotal recommendations: " << node->books.size() << '\n';
}

// ---------- MEMORY CLEANUP ----------
void freeTree(CategoryNode* node) {
    if (!node) return;

    freeTree(node->left);
    freeTree(node->right);
    delete node;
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

    cout << "====================================\n"
         << "   BOOK RECOMMENDATION SYSTEM\n"
         << "====================================\n";

    while (true) {
        cout << "\n========== MAIN MENU ==========\n"
             << "1. Add Book\n"
             << "2. Display All Books\n"
             << "3. Search Book\n"
             << "4. Recommend by Category\n"
             << "5. Exit\n";

        if (!readInt("Enter your choice: ", choice) || choice == 5)
            break;

        switch (choice) {
            case 1: addBook(); break;
            case 2: displayAllBooks(); break;
            case 3: searchBook(); break;
            case 4: recommendByCategory(); break;
            default: cout << "\nInvalid menu choice!\n";
        }
    }

    cout << "\nExiting program...\n";

    idIndex.clear();
    titleIndex.clear();
    freeTree(root);
    freeBooks();

    cout << "Memory released successfully.\n";
    return 0;
}
