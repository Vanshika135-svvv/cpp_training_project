#include <iostream>
#include <unordered_map>
#include <string>
#include <vector>
#include <fstream>
#include <utility>

using namespace std;

struct TrieNode {
    unordered_map<char, TrieNode*> children;
    string phoneNumber;
    bool isEndOfName;

    TrieNode() {
        isEndOfName = false;
        phoneNumber = "";
    }
};

class ContactTrie {
private:
    TrieNode* root;

    void deleteNode(TrieNode* node) {
        unordered_map<char, TrieNode*>::iterator it;
        for (it = node->children.begin(); it != node->children.end(); it++) {
            deleteNode(it->second);
        }
        delete node;
    }

    void getContactsDFS(TrieNode* node, string currentPrefix, vector<pair<string, string>>& results) {
        if (node->isEndOfName == true) {
            results.push_back(make_pair(currentPrefix, node->phoneNumber));
        }
        
        unordered_map<char, TrieNode*>::iterator it;
        for (it = node->children.begin(); it != node->children.end(); it++) {
            getContactsDFS(it->second, currentPrefix + it->first, results);
        }
    }

public:
    ContactTrie() {
        root = new TrieNode();
    }

    ~ContactTrie() {
        deleteNode(root);
    }

    void insert(string name, string phoneNumber) {
        TrieNode* current = root;
        
        for (int i = 0; i < name.length(); i++) {
            char ch = name[i];
            
            if (current->children.count(ch) == 0) {
                current->children[ch] = new TrieNode();
            }
            current = current->children[ch];
        }
        current->isEndOfName = true;
        current->phoneNumber = phoneNumber;
    }

    vector<pair<string, string>> searchPrefix(string prefix) {
        TrieNode* current = root;
        vector<pair<string, string>> results;

        for (int i = 0; i < prefix.length(); i++) {
            char ch = prefix[i];
            
            if (current->children.count(ch) == 0) {
                return results; 
            }
            current = current->children[ch];
        }

        getContactsDFS(current, prefix, results);
        return results;
    }

    void saveToFile(string filename) {
        ofstream outFile(filename);
        vector<pair<string, string>> allContacts;
        
        getContactsDFS(root, "", allContacts); 

        for (int i = 0; i < allContacts.size(); i++) {
            outFile << allContacts[i].first << "," << allContacts[i].second << "\n";
        }
        
        outFile.close();
        cout << "Contacts saved to " << filename << " successfully." << endl;
    }

    void loadFromFile(string filename) {
        ifstream inFile(filename);
        if (inFile.is_open() == false) {
            cout << "No existing contact file found. Starting fresh." << endl;
            return;
        }

        string line;
        int count = 0;
        
        while (getline(inFile, line)) {
            int commaPos = line.find(',');
            if (commaPos != -1) {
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

int main() {
    ContactTrie phonebook;
    string filename = "my_contacts.txt";

    cout << "--- Contact Search App Started ---" << endl;

    phonebook.loadFromFile(filename);

    cout << "\nAdding new contacts..." << endl;
    phonebook.insert("Alice", "555-0101");
    phonebook.insert("Alicia", "555-0102");
    phonebook.insert("Al", "555-0103");
    phonebook.insert("Bob", "555-0200");
    phonebook.insert("Charlie", "555-0300");

    phonebook.saveToFile(filename);

    cout << "\n--- Searching for 'Al' ---" << endl;
    vector<pair<string, string>> results = phonebook.searchPrefix("Al");
    
    if (results.size() == 0) {
        cout << "No contacts found." << endl;
    } else {
        for (int i = 0; i < results.size(); i++) {
            cout << "Found: " << results[i].first << " -> " << results[i].second << endl;
        }
    }

    cout << "\n--- Searching for 'Bo' ---" << endl;
    results = phonebook.searchPrefix("Bo");
    for (int i = 0; i < results.size(); i++) {
        cout << "Found: " << results[i].first << " -> " << results[i].second << endl;
    }

    cout << "\n--- Searching for 'Z' ---" << endl;
    results = phonebook.searchPrefix("Z");
    if (results.size() == 0) {
        cout << "No contacts found for 'Z'." << endl;
    }

    return 0; 
}