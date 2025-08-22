#include <bits/stdc++.h>
using namespace std;

// layout
struct TrieNode
{
    // table
    unordered_map<char, TrieNode *> um;

    bool is_complete = false;

    int cnt = 0;
};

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

        cur = cur->um[ch]; // moved to next node
        cur->cnt += 1;
    }

    cur->is_complete = true;
}

int prefix_count(string word, TrieNode *root)
{
    TrieNode *cur = root;

    for (int i = 0; i < word.size(); i++)
    {
        char ch = word[i];

        if (cur->um.count(ch) == false)
        {
            return 0;
        }

        cur = cur->um[ch];
    }

    return cur->cnt;
}

int main()
{
    TrieNode *root = new TrieNode();

    insertion("apple", root);
    insertion("appo", root);
    insertion("app", root);

    cout << prefix_count("dfasdf", root) << endl;

    return 0;
}