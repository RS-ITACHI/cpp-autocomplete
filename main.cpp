#include <iostream>
#include <string>
#include <vector>
#include "trie.hpp"

void printSuggestions(TrieNode* root, const std::string& prefix) {
    std::vector<std::string> suggestions = getSuggestions(root, prefix);

    std::cout << "Suggestions for \"" << prefix << "\": ";
    if (suggestions.empty()) {
        std::cout << "(none)\n";
        return;
    }

    for (const std::string& word : suggestions) {
        std::cout << word << " ";
    }
    std::cout << "\n";
}

int main() {
    TrieNode* root = new TrieNode();

    insertWord(root, "app");
    insertWord(root, "apple");
    insertWord(root, "ape");
    insertWord(root, "application");
    insertWord(root, "bat");
    insertWord(root, "ball");

    std::cout << std::boolalpha;
    std::cout << "searchWord(\"apple\"):  " << searchWord(root, "apple") << "\n";
    std::cout << "searchWord(\"ap\"):     " << searchWord(root, "ap") << "\n";
    std::cout << "startsWith(\"ap\"):     " << startsWith(root, "ap") << "\n";
    std::cout << "startsWith(\"cat\"):    " << startsWith(root, "cat") << "\n\n";

    printSuggestions(root, "ap");
    printSuggestions(root, "app");
    printSuggestions(root, "ba");
    printSuggestions(root, "cat");

    freeTrie(root);
    return 0;
}