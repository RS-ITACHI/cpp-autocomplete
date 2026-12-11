#pragma once
#include<string>
#include<vector>

const int ALPHABET_SIZE =26;

struct TrieNode{
    TrieNode* children[ALPHABET_SIZE]={};
    bool isEnd = false;
    int freq=0;
};

void insertWord(TrieNode* root,const std::string& word);

bool searchWord(TrieNode* root,const std::string& word);

bool startsWith(TrieNode* root,const std::string& prefix);

std::vector<std::string> getSuggestions(TrieNode* root,const std::string& prefix);

void freeTrie(TrieNode* root);