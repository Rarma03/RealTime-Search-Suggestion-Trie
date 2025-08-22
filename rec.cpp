class Solution {
private:
    string ans;

    void func(string& word, string s, int ind, int cur_split, int mx_split) {
        if (ans < s){
            ans = s;
            // cout<<ans<<endl;
        } 

        if (cur_split == mx_split) {
            for (int i = ind; i < word.size(); i++) {
                s += word[i];
            }
            if (ans < s) ans = s;
            return;
        }

        bool ispos = ((word.size() - ind) > (mx_split - cur_split));

        if (ispos) {
            func(word, s + word[ind], ind + 1, cur_split, mx_split);
        }

        func(word, string(1, word[ind]), ind + 1, cur_split + 1, mx_split);
    }

public:
    string answerString(string word, int n) {
        ans = "";
        int mx_split = n - 1;

        // func("zdbzabz", 'z', 1, 0 , 6);
        func(word, string(1, word[0]), 1, 0, mx_split);

        return ans;
    }
};
