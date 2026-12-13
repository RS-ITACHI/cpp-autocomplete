#include<queue>
#include "trie.hpp"
#include<algorithm>
#include<cctype>

void insertWord(TrieNode* root,const std::string& word,int count){
    if(root==NULL)return;

    std::string clean = normalizeWord(word);
    if(clean.empty())return;

    TrieNode* curr =root;
    for(char c:clean){
        if(c<'a' || c>'z')return;

        int idx = c-'a';

        if(curr->children[idx]==NULL){
            curr->children[idx]= new TrieNode();
        }

        curr = curr->children[idx];
    }

    curr->isEnd=true;
    (curr->freq)+=count;

}


bool searchWord(TrieNode* root,const std::string& clean){
    if(root==NULL)return false;
    
    std::string word = normalizeWord(clean);
    if(word.empty())return false;
    TrieNode* curr = root;
    for(char c:word){
        if(c<'a' || c>'z')return false;
        int idx = c-'a';
        if(curr->children[idx]==NULL)return false;

        curr = curr->children[idx];
    }

    return curr->isEnd;
}

bool startsWith(TrieNode* root,const std::string& clean){
    if(root==NULL)return false;
    std::string prefix = normalizeWord(clean);
    if(prefix.empty())return false;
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
TrieNode* findNode(TrieNode* root,const std::string& prefix,std::string& curr){
    TrieNode* temp=root;
    if(root==NULL)return NULL;
    for(char c:prefix){
        
        if(c<'a' || c>'z')return NULL;
        int idx = c-'a';
        if(temp->children[idx]==NULL)return NULL;
        curr.push_back(c);
        temp = temp->children[idx];
    }  
    return temp;  
}

std::vector<std::string> getSuggestions(TrieNode* root,const std::string& clean){
    
    std::string curr = "";

    std::string prefix = normalizeWord(clean);
    if(prefix.empty())return {};

    TrieNode* temp=findNode(root,prefix,curr);
    if(temp==NULL)return {};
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

struct MinHeapCompare{
    bool operator()(const Suggestion& a,const Suggestion& b)const{
        if(a.freq!= b.freq){
            return a.freq>b.freq;
        }
        return a.word<b.word;
    }
};

using MinHeap = std::priority_queue<Suggestion,std::vector<Suggestion>,MinHeapCompare>;

static void collectTopK(TrieNode* node,std::string& curr,int k,MinHeap& minHeap){
    if(node==NULL)return;

    if(node->isEnd){
        minHeap.push({curr,node->freq});
        if(minHeap.size()>static_cast<std::size_t>(k)){
            minHeap.pop();
        }
    }

    for(int i=0;i<ALPHABET_SIZE;i++){
        if(node->children[i] !=NULL){
            curr.push_back(static_cast<char>('a'+i));
            collectTopK(node->children[i],curr,k,minHeap);
            curr.pop_back();
        }
    }
}

std::vector<Suggestion> getTopSuggestions(TrieNode* root,const std::string& clean,int k){
    if(k<=0)return {};
    std::string curr="";
    std::string prefix = normalizeWord(clean);
    if(prefix.empty())return {};

    TrieNode* temp =findNode(root,prefix,curr);
    if(temp==NULL)return {};

    MinHeap minheap;
    collectTopK(temp,curr,k,minheap);

    std::vector<Suggestion> results;
    while(!minheap.empty()){
        results.push_back(minheap.top());
        minheap.pop();
    }
    std::reverse(results.begin(),results.end());    

    return results;
}


std::string normalizeWord(const std::string& raw){
    std::string clean;
    for(char c:raw){
        unsigned char uch = static_cast<unsigned char>(c);
        char lower = static_cast<char>(std::tolower(uch));
        if(lower>='a' && lower<='z'){
            clean.push_back(lower);
        }

    }
    return clean;
}