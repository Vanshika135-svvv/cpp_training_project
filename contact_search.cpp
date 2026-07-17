#include <iostream>
#include <unordered_map>
#include <string>
#include <vector>
#include <fstream>

using namespace std;

// 1. Define the Trie Node
struct TrieNode {
    unordered_map<char, TrieNode*> children;
    string phoneNumber;
    bool isEndOfName;

    TrieNode() {
        isEndOfName = false;
        phoneNumber = "";
    }
};

// 2. Define the Contact Trie Manager
class ContactTrie {
private:
    TrieNode* root;

    // Helper for Destructor (Recursively deletes nodes to free memory)
    void deleteNode(TrieNode* node) {
        for (auto& pair : node->children) {
            deleteNode(pair.second);
        }
        delete node;
    }

    // Helper for Auto-complete (Depth First Search to find all words under a prefix)
    void getContactsDFS(TrieNode* node, string currentPrefix, vector<pair<string, string>>& results) {
        if (node->isEndOfName) {
            results.push_back({currentPrefix, node->phoneNumber});
        }
        for (auto& pair : node->children) {
            getContactsDFS(pair.second, currentPrefix + pair.first, results);
        }
    }

public:
    ContactTrie() {
        root = new TrieNode();
    }

    // Destructor to prevent memory leaks!
    ~ContactTrie() {
        deleteNode(root);
    }

    // Insert a new contact
    void insert(string name, string phoneNumber) {
        TrieNode* current = root;
        for (char ch : name) {
            // If the character node doesn't exist, create it
            if (current->children.find(ch) == current->children.end()) {
                current->children[ch] = new TrieNode();
            }
            current = current->children[ch];
        }
        current->isEndOfName = true;
        current->phoneNumber = phoneNumber;
    }

    // Search contacts by typing a prefix
    vector<pair<string, string>> searchPrefix(string prefix) {
        TrieNode* current = root;
        vector<pair<string, string>> results;

        // Traverse to the end of the prefix
        for (char ch : prefix) {
            if (current->children.find(ch) == current->children.end()) {
                return results; // Prefix not found, return empty
            }
            current = current->children[ch];
        }

        // We reached the end of the prefix, now find all names branching from here
        getContactsDFS(current, prefix, results);
        return results;
    }

    // Save all contacts to a text file
    void saveToFile(string filename) {
        ofstream outFile(filename);
        vector<pair<string, string>> allContacts;
        getContactsDFS(root, "", allContacts); // Get everything

        for (auto& contact : allContacts) {
            outFile << contact.first << "," << contact.second << "\n";
        }
        outFile.close();
        cout << "Contacts saved to " << filename << " successfully." << endl;
    }

    // Load contacts from a text file
    void loadFromFile(string filename) {
        ifstream inFile(filename);
        if (!inFile.is_open()) {
            cout << "No existing contact file found. Starting fresh." << endl;
            return;
        }

        string line;
        int count = 0;
        while (getline(inFile, line)) {
            size_t commaPos = line.find(',');
            if (commaPos != string::npos) {
                string name = line.substr(0, commaPos);
                string phone = line.substr(commaPos + 1);
                insert(name, phone);
                count++;
            }
        }
        inFile.close();
        cout << "Loaded " << count << " contacts from " << filename << "." << endl;
    }
};

// 3. Driver Code to test the system
int main() {
    ContactTrie phonebook;
    string filename = "my_contacts.txt";

    cout << "--- Contact Search App Started ---" << endl;

    // Load existing data if any (will print starting fresh if first run)
    phonebook.loadFromFile(filename);

    cout << "\nAdding new contacts..." << endl;
    phonebook.insert("Alice", "555-0101");
    phonebook.insert("Alicia", "555-0102");
    phonebook.insert("Al", "555-0103");
    phonebook.insert("Bob", "555-0200");
    phonebook.insert("Charlie", "555-0300");

    // Save to file so they persist
    phonebook.saveToFile(filename);

    // Test Prefix Search
    cout << "\n--- Searching for 'Al' ---" << endl;
    vector<pair<string, string>> results = phonebook.searchPrefix("Al");
    
    if (results.empty()) {
        cout << "No contacts found." << endl;
    } else {
        for (auto& contact : results) {
            cout << "Found: " << contact.first << " -> " << contact.second << endl;
        }
    }

    cout << "\n--- Searching for 'Bo' ---" << endl;
    results = phonebook.searchPrefix("Bo");
    for (auto& contact : results) {
        cout << "Found: " << contact.first << " -> " << contact.second << endl;
    }

    cout << "\n--- Searching for 'Z' ---" << endl;
    results = phonebook.searchPrefix("Z");
    if (results.empty()) {
        cout << "No contacts found for 'Z'." << endl;
    }

    return 0; // The ~ContactTrie() destructor is automatically called here, freeing all memory!
}