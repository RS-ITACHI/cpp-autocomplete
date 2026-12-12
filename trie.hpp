#pragma once
#include<string>
#include<vector>

const int ALPHABET_SIZE =26;

struct TrieNode{
    TrieNode* children[ALPHABET_SIZE]={};
    bool isEnd = false;
    int freq=0;
};

struct Suggestion{
    std::string word;
    int freq;
};

std::string normalizeWord(const std::string& raw);

void insertWord(TrieNode* root,const std::string& word,int count=1);

bool searchWord(TrieNode* root,const std::string& word);

bool startsWith(TrieNode* root,const std::string& prefix);

std::vector<std::string> getSuggestions(TrieNode* root,const std::string& prefix);

std::vector<Suggestion> getTopSuggestions(TrieNode* root,const std::string& prefix, int k);

void freeTrie(TrieNode* root);