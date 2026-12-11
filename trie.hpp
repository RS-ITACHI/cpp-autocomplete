#pragma once

const int ALPHABET_SIZE =26;

struct TrieNode{
    TrieNode* children[ALPHABET_SIZE]={};
    bool isEnd = false;
    int freq=0;
};