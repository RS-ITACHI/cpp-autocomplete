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

void collectwords(TrieNode* Node,std::vector<std::string> &results,std::string& curr){
    if(Node->isEnd == true)results.push_back(curr);

    for(int i=0;i<ALPHABET_SIZE;i++){
        if(Node->children[i]!=NULL){
            curr.push_back('a'+i);
            collectwords(Node->children[i],results,curr);
            curr.pop_back();
        }
    }
}

std::vector<std::string> getSuggestions(TrieNode* root,const std::string& prefix){
    TrieNode* temp=root;
    if(root==NULL)return {};
    std::string curr="";
    for(char c:prefix){
        
        if(c<'a' || c>'z')return {};
        int idx = c-'a';
        if(temp->children[idx]==NULL)return {};
        curr.push_back(c);
        temp = temp->children[idx];
    }

    std::vector<std::string> ans;
    collectwords(temp,ans,curr);
    
    return ans;
}

void freeTrie(TrieNode* root){
    if(root==NULL)return;

    for(int i=0;i<ALPHABET_SIZE;i++){
        freeTrie(root->children[i]);
    }

    delete root;
}