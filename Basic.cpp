#include <bits/stdc++.h>
using namespace std;

// layout
struct TrieNode
{
    // table
    unordered_map<char, TrieNode *> um;

    bool is_complete = false;
};

// struct TrieNode
// {
//     // table
//     //  int arr[26];
//     TrieNode *arr[26];

//     TrieNode()
//     {
//         for (int i = 0; i < 26; i++)
//         {
//             arr[i] = nullptr;
//         }
//     }
// };

void insertion(string word, TrieNode *root)
{
    TrieNode *cur = root;

    for (int i = 0; i < word.size(); i++)
    {
        char ch = word[i];

        if (cur->um.count(ch) == false)
        {
            cur->um[ch] = new TrieNode();
        }

        cur = cur->um[ch];
    }

    cur->is_complete = true;
}

bool prefix(string word, TrieNode *root)
{
    TrieNode *cur = root;

    for (int i = 0; i < word.size(); i++)
    {
        char ch = word[i];

        if (cur->um.count(ch) == false)
        {
            return false;
        }

        cur = cur->um[ch];
    }

    return true;
}

bool is_word(string word, TrieNode *root)
{
    TrieNode *cur = root;

    for (int i = 0; i < word.size(); i++)
    {
        char ch = word[i];

        if (cur->um.count(ch) == false)
        {
            return false;
        }

        cur = cur->um[ch];
    }

    if (cur->is_complete == false)
    {
        return false;
    }

    return true;
}

int main()
{
    TrieNode *root = new TrieNode();

    insertion("intuit", root);
    insertion("ink", root);

    cout << prefix("int", root) << endl; // 1
    cout << prefix("iny", root) << endl; // 0

    cout << is_word("int", root) << endl;    // 0
    cout << is_word("intuit", root) << endl; // 1

    return 0;
}