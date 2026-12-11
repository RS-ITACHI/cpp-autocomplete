#include <iostream>
#include "trie.hpp"

int main() {
    TrieNode* root = new TrieNode();

    insertWord(root, "app");
    insertWord(root, "apple");
    insertWord(root, "ape");
    insertWord(root, "apple"); // insert twice to test freq

    // std::boolalpha prints "true"/"false" instead of "1"/"0"
    std::cout << std::boolalpha;

    std::cout << "search(\"app\"):      " << searchWord(root, "app") << "\n";
    std::cout << "search(\"apple\"):    " << searchWord(root, "apple") << "\n";
    std::cout << "search(\"ap\"):       " << searchWord(root, "ap") << "\n";
    std::cout << "search(\"apply\"):    " << searchWord(root, "apply") << "\n";
    std::cout << "startsWith(\"ap\"):   " << startsWith(root, "ap") << "\n";
    std::cout << "startsWith(\"appl\"): " << startsWith(root, "appl") << "\n";
    std::cout << "startsWith(\"bat\"):  " << startsWith(root, "bat") << "\n";

    // Note: Day 3 will add a proper recursive freeTrie(root) to delete ALL nodes!
    delete root;
    return 0;
}