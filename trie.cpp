#include "trie.hpp"

void insertWord(TrieNode* root,const std::string& word){
    if(root==NULL)return;

    TrieNode* curr =root;
    for(char c:word){
        if(c<'a' || c>'z')return;

        int idx = c-'a';

        if(curr->children[idx]==NULL){
            curr->children[idx]= new TrieNode();
        }

        curr = curr->children[idx];
    }

    curr->isEnd=true;
    (curr->freq)++;

}


bool searchWord(TrieNode* root,const std::string& word){
    if(root==NULL)return false;
    TrieNode* curr = root;
    for(char c:word){
        if(c<'a' || c>'z')return false;
        int idx = c-'a';
        if(curr->children[idx]==NULL)return false;

        curr = curr->children[idx];
    }

    return curr->isEnd;
}

bool startsWith(TrieNode* root,const std::string& prefix){
    if(root==NULL)return false;
    TrieNode* curr = root;
    for(char c:prefix){
        if(c<'a' || c>'z')return false;
        int idx = c-'a';
        if(curr->children[idx]==NULL)return false;

        curr = curr->children[idx];
    }

    return true;    
}