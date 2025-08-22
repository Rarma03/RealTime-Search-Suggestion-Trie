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

bool func(string &word, TrieNode *cur, int ind)
{
    if (cur->um.size() == 0)
    {
        if (cur->is_complete == true)
        {
            cur->cnt -= 1;

            if (cur->cnt == 0)
            {
                delete cur;
                return true;
            }
        }

        return false;
    }

    char ch = word[ind];

    bool fl = func(word, cur->um[ch], ind + 1);
    if (ind != 0)
    {
        cur->cnt -= 1;
    }

    if (fl and cur->cnt == 0)
    {
        // we dont want to delete the root node
        if (ind != 0)
        {
            cur->um.erase(ch); // avoid dangling pointer
            delete cur;
        }
        return true;
    }

    return false;
}

void deletion(string word, TrieNode *root)
{
    TrieNode *cur = root;

    func(word, cur, 0);
}

int main()
{
    TrieNode *root = new TrieNode();

    insertion("apple", root);
    insertion("apple", root);
    insertion("appo", root);
    insertion("app", root);

    cout << prefix_count("apple", root) << endl;
    deletion("apple", root);
    cout << prefix_count("apple", root) << endl;

    return 0;
}