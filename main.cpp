#include <iostream>
#include <string>
#include <vector>
#include <functional>
#include <limits>
using namespace std;

struct Contact {
    string id, name, phone;
};

struct Node {
    Contact data;
    Node* next;
    Node(const Contact& c) : data(c), next(nullptr) {}
};

class HashTable {
    struct Entry {
        string key;
        Node* contact;
        Entry* next;
        Entry(const string& k, Node* p) : key(k), contact(p), next(nullptr) {}
    };

    static const int SIZE = 101;
    vector<Entry*> buckets;

    int indexFor(const string& key) const {
        return static_cast<int>(hash<string>{}(key) % SIZE);
    }

public:
    HashTable() : buckets(SIZE, nullptr) {}
    HashTable(const HashTable&) = delete;
    HashTable& operator=(const HashTable&) = delete;

    Node* search(const string& key) const {
        Entry* current = buckets[indexFor(key)];
        while (current) {
            if (current->key == key) return current->contact;
            current = current->next;
        }
        return nullptr;
    }

    void insert(const string& key, Node* contact) {
        int index = indexFor(key);
        Entry* entry = new Entry(key, contact);
        entry->next = buckets[index];
        buckets[index] = entry;
    }

    void remove(const string& key) {
        int index = indexFor(key);
        Entry* current = buckets[index];
        Entry* previous = nullptr;
        while (current) {
            if (current->key == key) {
                if (previous) previous->next = current->next;
                else buckets[index] = current->next;
                delete current;
                return;
            }
            previous = current;
            current = current->next;
        }
    }

    ~HashTable() {
        for (Entry* head : buckets) {
            while (head) {
                Entry* temp = head;
                head = head->next;
                delete temp;
            }
        }
    }
};

class ContactManager {
    Node* head;
    HashTable idIndex;
    HashTable phoneIndex;

public:
    ContactManager() : head(nullptr) {}
    ContactManager(const ContactManager&) = delete;
    ContactManager& operator=(const ContactManager&) = delete;

    void addContact() {
        Contact c;
        cout << "Enter Contact ID: ";
        getline(cin, c.id);
        cout << "Enter Name: ";
        getline(cin, c.name);
        cout << "Enter Phone Number: ";
        getline(cin, c.phone);

        if (c.id.empty() || c.name.empty() || c.phone.empty()) {
            cout << "All fields are required.\n";
            return;
        }
        if (idIndex.search(c.id)) {
            cout << "This ID already exists.\n";
            return;
        }
        if (phoneIndex.search(c.phone)) {
            cout << "This phone number already exists.\n";
            return;
        }

        Node* node = new Node(c);
        if (!head) head = node;
        else {
            Node* current = head;
            while (current->next) current = current->next;
            current->next = node;
        }
        idIndex.insert(c.id, node);
        phoneIndex.insert(c.phone, node);
        cout << "Contact added successfully.\n";
    }

    void searchContact() const {
        cout << "Search by: 1) ID  2) Phone: ";
        int option;
        if (!(cin >> option)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid choice.\n";
            return;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        string key;
        cout << "Enter ID or phone: ";
        getline(cin, key);

        Node* found = nullptr;
        if (option == 1) found = idIndex.search(key);
        else if (option == 2) found = phoneIndex.search(key);
        else {
            cout << "Invalid choice.\n";
            return;
        }

        if (!found) cout << "Contact not found.\n";
        else printContact(found->data);
    }

    void updateContact() {
        string id;
        cout << "Enter ID of contact to update: ";
        getline(cin, id);
        Node* found = idIndex.search(id);
        if (!found) {
            cout << "Contact not found.\n";
            return;
        }

        string newName, newPhone;
        cout << "Enter new name: ";
        getline(cin, newName);
        cout << "Enter new phone: ";
        getline(cin, newPhone);
        if (newName.empty() || newPhone.empty()) {
            cout << "Fields cannot be empty.\n";
            return;
        }
        Node* phoneOwner = phoneIndex.search(newPhone);
        if (phoneOwner && phoneOwner != found) {
            cout << "This phone number belongs to another contact.\n";
            return;
        }

        phoneIndex.remove(found->data.phone);
        found->data.name = newName;
        found->data.phone = newPhone;
        phoneIndex.insert(found->data.phone, found);
        cout << "Contact updated successfully.\n";
    }

    void deleteContact() {
        string id;
        cout << "Enter ID of contact to delete: ";
        getline(cin, id);
        Node* current = head;
        Node* previous = nullptr;

        while (current && current->data.id != id) {
            previous = current;
            current = current->next;
        }
        if (!current) {
            cout << "Contact not found.\n";
            return;
        }

        if (previous) previous->next = current->next;
        else head = current->next;

        idIndex.remove(current->data.id);
        phoneIndex.remove(current->data.phone);
        delete current;
        cout << "Contact deleted successfully.\n";
    }

    void displayContacts() const {
        if (!head) {
            cout << "No contacts available.\n";
            return;
        }
        cout << "\n========== CONTACT LIST ==========\n";
        Node* current = head;
        while (current) {
            printContact(current->data);
            cout << "----------------------------------\n";
            current = current->next;
        }
    }

    static void printContact(const Contact& c) {
        cout << "ID: " << c.id << "\nName: " << c.name
             << "\nPhone: " << c.phone << "\n";
    }

    ~ContactManager() {
        while (head) {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
    }
};

int main() {
    ContactManager manager;
    int choice = -1;

    do {
        cout << "\n================================\n"
             << "     CONTACT MANAGEMENT SYSTEM\n"
             << "================================\n"
             << "1. Add Contact\n"
             << "2. Search Contact\n"
             << "3. Update Contact\n"
             << "4. Delete Contact\n"
             << "5. Display All Contacts\n"
             << "0. Exit\n"
             << "================================\n"
             << "Enter your choice: ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Please enter a valid number.\n";
            choice = -1;
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (choice) {
            case 1: manager.addContact(); break;
            case 2: manager.searchContact(); break;
            case 3: manager.updateContact(); break;
            case 4: manager.deleteContact(); break;
            case 5: manager.displayContacts(); break;
            case 0: cout << "Thank you for using the system!\n"; break;
            default: cout << "Invalid choice. Try again.\n";
        }
    } while (choice != 0);

    return 0;
}
