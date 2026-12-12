#include <cassert>
#include <iostream>
#include <vector>
#include "trie.hpp"

int main() {
    // 1. Test normalizeWord
    assert(normalizeWord("Apple!") == "apple");
    assert(normalizeWord("C++17") == "c");
    assert(normalizeWord("12345") == "");

    // 2. Test insertWord, searchWord, startsWith
    TrieNode* root = new TrieNode();
    insertWord(root, "App", 10);
    insertWord(root, "apple", 5);
    insertWord(root, "ape", 20);
    insertWord(root, "application", 20);
    insertWord(root, "123", 100); // should be ignored cleanly

    assert(searchWord(root, "app") == true);
    assert(searchWord(root, "APP") == true);     // case-insensitive
    assert(searchWord(root, "ap") == false);
    assert(searchWord(root, "123") == false);
    assert(startsWith(root, "AP") == true);
    assert(startsWith(root, "xyz") == false);

    // 3. Test getTopSuggestions ranking + tie-breaking
    // Expected order for "ap": ape (20), application (20), app (10), apple (5)
    std::vector<Suggestion> top2 = getTopSuggestions(root, "AP", 2);
    assert(top2.size() == 2);
    assert(top2[0].word == "ape" && top2[0].freq == 20);
    assert(top2[1].word == "application" && top2[1].freq == 20);

    // 4. Test edge cases
    assert(getTopSuggestions(root, "ap", 0).empty());
    assert(getTopSuggestions(root, "ap", -5).empty());
    assert(getTopSuggestions(root, "zzz", 5).empty());

    freeTrie(root);

    std::cout << "All Day 5 tests passed!\n";
    return 0;
}