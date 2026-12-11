#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include "trie.hpp"

int main() {
    std::ifstream file("words.txt");
    if (!file.is_open()) {
        std::cout << "Error: could not open words.txt\n";
        return 1;
    }

    TrieNode* root = new TrieNode();
    std::string word;
    int freq = 0;
    int loadedCount = 0;

    while (file >> word >> freq) {
        insertWord(root, word, freq);
        loadedCount++;
    }
    file.close();

    std::cout << "Loaded " << loadedCount << " words from words.txt!\n";
    std::cout << "Type a lowercase prefix (or 'quit' to exit):\n";

    std::string prefix;
    while (true) {
        std::cout << "\n> ";
        if (!(std::cin >> prefix) || prefix == "quit") {
            break;
        }

        std::vector<Suggestion> top = getTopSuggestions(root, prefix, 5);
        if (top.empty()) {
            std::cout << "  No suggestions found.\n";
            continue;
        }

        for (std::size_t i = 0; i < top.size(); i++) {
            std::cout << "  " << (i + 1) << ". " << top[i].word
                      << " (freq: " << top[i].freq << ")\n";
        }
    }

    freeTrie(root);
    return 0;
}