#include <chrono>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include "trie.hpp"

int main(int argc, char* argv[]) {
    std::string filename = (argc >= 2) ? argv[1] : "words.txt";
    bool benchMode = (argc >= 3 && std::string(argv[2]) == "--bench");

    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cout << "Error: could not open " << filename << "\n";
        return 1;
    }

    TrieNode* root = new TrieNode();
    std::string word;
    int freq = 0;
    int loadedCount = 0;

    auto loadStart = std::chrono::steady_clock::now();
    while (file >> word >> freq) {
        insertWord(root, word, freq);
        loadedCount++;
    }
    auto loadEnd = std::chrono::steady_clock::now();
    file.close();

    auto loadUs = std::chrono::duration_cast<std::chrono::microseconds>(loadEnd - loadStart).count();
    std::cout << "Loaded " << loadedCount << " words from " << filename
              << " in " << loadUs << " us.\n";

    if (benchMode) {
        const int NUM_QUERIES = 10000;
        auto qStart = std::chrono::steady_clock::now();
        std::size_t totalFound = 0;

        for (int i = 0; i < NUM_QUERIES; i++) {
            std::vector<Suggestion> res = getTopSuggestions(root, "ap", 5);
            totalFound += res.size();
        }

        auto qEnd = std::chrono::steady_clock::now();
        auto qMs = std::chrono::duration_cast<std::chrono::milliseconds>(qEnd - qStart).count();

        std::cout << "Benchmark: " << NUM_QUERIES << " queries took " << qMs
                  << " ms (total results: " << totalFound << ").\n";
        freeTrie(root);
        return 0;
    }

    std::cout << "Type a prefix, ':add' to insert, or 'quit' to exit:\n";
    std::string prefix;
    while (true) {
        std::cout << "\n> ";
        if (!(std::cin >> prefix) || prefix == "quit") {
            break;
        }
        if(prefix==":add"){
            std::string newWord;
            if(std::cin>>newWord){
                insertWord(root,newWord,1);
                std::cout<<" Added \""<<normalizeWord(newWord)<<"\" to the dictionary\n";
            }
            continue;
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