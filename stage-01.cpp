#include <bits/stdc++.h>
using namespace std;

struct Node
{
    unordered_map<char, Node *> um;
    int cnt = 0;
    bool is_complete = false;
};

void insertion(string word, Node *root)
{
    Node *cur = root;

    for (int i = 0; i < word.size(); i++)
    {
        char ch = word[i];

        if (cur->um.count(ch) == false)
        {
            cur->um[ch] = new Node();
        }

        cur = cur->um[ch]; // moved to next Node
        cur->cnt += 1;
    }

    cur->is_complete = true;
}

Node *user_word_traverse(string user, Node *root)
{
    Node *tmp = root;
    for (int i = 0; i < user.size(); i++)
    {
        char ch = user[i];

        if (tmp->um.count(ch) == false)
        {
            return nullptr;
        }

        tmp = tmp->um[ch];
    }

    return tmp;
}

void dfs(vector<pair<string, int>> &vp, string user, Node *cur)
{
    if (cur->is_complete == true)
    {
        vp.push_back({user, cur->cnt});
    }

    for (auto &val : cur->um)
    {
        char ch = val.first;
        Node *nxt = val.second;

        dfs(vp, user + ch, nxt);
    }
}

int main()
{
    // intialize root node for first time
    Node *root = new Node();

    insertion("apa", root);
    insertion("app", root);
    insertion("apple", root);
    insertion("apun", root);
    insertion("ab", root);
    insertion("ac", root);

    string user = "";
    cout << "------------------------------" << endl;
    cout << "|   Search Please : ";
    cin >> user;
    cout << "------------------------------" << endl;

    // traverse user word prefix in the Trie
    Node *cur = user_word_traverse(user, root);

    if (cur == nullptr)
    {
        cout << "No Search Found" << endl;
    }
    else
    {
        // fetch all the words starting to that prefix
        vector<pair<string, int>> suggestions;
        dfs(suggestions, user, cur);

        // sort them based on their frequency
        sort(begin(suggestions), end(suggestions), [&](const auto a, const auto b)
             { return a.second > b.second; });

        // list the suggestion
        cout << "Related keywords : " << "\n";
        for (auto &val : suggestions)
        {
            cout << val.first << " " << val.second << "\n";
        }
    }

    return 0;
}