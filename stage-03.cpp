#include <bits/stdc++.h>
#include <conio.h> // Windows-only for _kbhit and _getch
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

void load_words_from_file(Node *root, string &filename)
{
    ifstream fetch_data(filename);
    string word;

    while (fetch_data >> word)
    {
        insertion(word, root);
    }

    cout << "Okay, start searching now" << '\n';
}

void append_word_to_file(string &filename, string &word)
{
    ofstream outfile(filename, ios::app);
    outfile << word << "\n";
}

int main()
{
    Node *root = new Node();

    string filename = "data.txt";

    cout << "[ Please wait a min we are processing engine ]\n";
    load_words_from_file(root, filename);

    string user = "";

    cout << "1. Press ESC to exit\n";
    cout << "2. Press Enter to start\n";

    while (true)
    {
        if (_kbhit())
        {
            char ch = _getch();

            if (ch == 27) // ESC key
                break;

            else if (ch == 8) // Backspace
            {
                if (!user.empty())
                    user.pop_back();
                else
                {
                    user = "^";
                }
            }

            else if (isprint(ch)) // Printable characters
            {
                user += ch;
                if (!user.empty() and user != "^")
                {
                    append_word_to_file(filename, user);
                }
            }

            system("cls"); // Clear screen for fresh redraw

            cout << "Press ESC to exit.\n";
            cout << "------------------------------" << '\n';
            cout << "|   Search Please : " << user << '\n';
            cout << "------------------------------" << '\n';

            Node *cur = user_word_traverse(user, root);

            if (cur == nullptr)
            {
                cout << "No Search Found\n";
            }
            else
            {
                vector<pair<string, int>> suggestions;
                dfs(suggestions, user, cur);

                sort(begin(suggestions), end(suggestions), [&](const auto &a, const auto &b)
                     { return a.second > b.second; });

                cout << "Suggestions Based on your entered keywords:\n";
                for (auto &val : suggestions)
                {
                    cout << val.first << '\n';
                }
            }
        }
    }

    if (!user.empty())
    {
        append_word_to_file(filename, user);
    }

    return 0;
}