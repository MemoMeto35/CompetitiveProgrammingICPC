/*
 * ============================================================================
 *  ALGORITHM: Trie (prefix tree) over lowercase strings with insert / erase / count
 * ============================================================================
 *
 *  WHAT IT DOES
 *  ------------
 *  Pointer-based trie with 26 children per node ('a'..'z'). Each node stores
 *  pre = number of stored words whose path goes through the node (words having this
 *  prefix) and is_word = number of stored copies ending exactly here, so it works as a
 *  multiset of strings. Every operation is O(length of the word).
 *  API: Trie t; t.insert(s); t.count(s) -> number of copies of s; t.erase(s) removes one
 *  copy if present and unlinks nodes whose pre drops to 0.
 *  Needs <cstring> for memset.
 *
 *  CLASSICAL PROBLEMS
 *  ------------------
 *  - Dictionary with add / delete / exists queries.
 *  - Count words with a given prefix, autocomplete (SPOJ "PHONELST" style prefix checks).
 *  - Word break DP over a dictionary (CSES "Word Combinations").
 *  - Longest common prefix of a set, k-th lexicographic string, distinct substrings by
 *    inserting all suffixes of a short string.
 *
 *  HOW TO PLAY AROUND WITH IT
 *  --------------------------
 *  - Prefix count: walk the prefix like count() does and return cur->pre instead of
 *    cur->is_word (the field is maintained, only the accessor is missing).
 *  - Other alphabets: change 26 and the  c - 'a'  mapping (62 for alphanumerics, 2 for bits).
 *  - erase() frees a node as soon as its pre counter reaches 0 (delete first, then null
 *    the parent's pointer), so memory follows the live set of words. There is no
 *    destructor: the remaining nodes are not freed when the Trie goes out of scope.
 *  - For speed and memory limits switch to an array trie: vector<array<int,26>> with int
 *    indices; pointer nodes cost about 216 bytes each.
 *  - Store extra data per node (best score, index of a word, min/max id) to answer
 *    "best word with this prefix" queries.
 *  - erase() is recursive over the word length; very long strings (1e6) may need an
 *    iterative version.
 *
 * ============================================================================
 */

struct Trie {
    struct Node {
        Node* child[26];
        int pre = 0;
        int is_word = 0;
 
        Node(){
            memset(child, 0, sizeof(child));
        }
    };

    Node* root;

    Trie(){
        root = new Node;
    }

    int count(const string& word){
        Node* cur = root; 
        for(auto &c : word){
            int x = c - 'a';
            if(! cur -> child[x])
                return 0;
            cur = cur -> child[x];
        }
        return cur -> is_word;
    }

    void erase(const string& word, int i, Node* cur){
        if(i == word.size()){ 
            cur -> is_word--;
            return;
        }
        int x = word[i] - 'a';
        erase(word, i + 1, cur -> child[x]);
        if(--cur -> child[x] -> pre == 0){
            delete cur -> child[x];
            cur -> child[x] = nullptr;
        }
    }

    void erase(const string& word){
        if(count(word)) 
            erase(word, 0, root);
    }
    
    void insert(const string &word){
        Node* cur = root; 
        for(auto& c : word){
            int x = c - 'a';
            if(! cur -> child[x]) 
                cur -> child[x] = new Node;
            cur = cur -> child[x];
            cur -> pre++;
        }
        cur -> is_word++;
    }
};
