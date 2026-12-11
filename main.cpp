#include<iostream>
#include "trie.hpp"

using namespace std;

int main(){
    TrieNode* root =new TrieNode();

    cout<<"size of TrieNode: "<<sizeof(TrieNode)<<" bytes\n";

    bool allEmpty=true;

    for(int i=0;i<ALPHABET_SIZE;i++){
        if(root->children[i]!=NULL){
            allEmpty=false;
            break;
        }
    
    }

    cout<<"All childrens are empty: "<< (allEmpty ? "yes":"no")<<"\n";
    cout<<"isEnd= "<< root->isEnd <<" , freq= "<<root->freq<<"\n";

    delete root;
    return 0;
}