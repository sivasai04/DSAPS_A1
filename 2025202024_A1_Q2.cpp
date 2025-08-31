#include<iostream>
#include<string>
#include<vector>
#include<algorithm>

using namespace std;

////////....................... structure to impletent trie 
struct Node{
    Node* arr[26];
    bool flag;
    Node() {
        for (int i = 0; i < 26; i++) {
            arr[i] = nullptr;
        }
        flag = false;
    }
    bool find(char ch){
        return arr[ch-'a'] != NULL;
    }
    Node* insert(char ch,  Node* node){
        return arr[ch-'a'] = node;
    }
    Node* next(char ch){
        return arr[ch-'a'];
    }
    void end(){
        flag = true;
    }
    bool isend(){
        return flag;
    }
};



int findmin_arr(vector<int> & arr){
    int min_val = arr[0];
    for(int i=1; i<arr.size(); i++){
        if(arr[i] < min_val){
            min_val = arr[i];
        }
    }
    return min_val;
}

int find_min(int a, int b, int c){
    int min_val = a;
    if(b < min_val){
        min_val = b;
    }
    if(c < min_val){
        min_val = c;
    }
    return min_val;
}

///////.............. created a class trie to implement all the functions (insertion,  search, autocorrect, autoupdate)
class TrieHarder{
    Node *root;
    public:
    TrieHarder(){
        root = new Node();
    }

    void insertintotrie(string word){
        Node *node = root;
        for(int i=0; i<word.size(); i++){
            if(!node->find(word[i])){
                node->insert(word[i], new Node());
            }
            node = node->next(word[i]);
        }
        node->end();
    }
    
    bool search(string word){
        Node *node = root;
        for(int i=0; i<word.size(); i++){
            if(!node->find(word[i])){
                return false;
            }
            node = node->next(word[i]);
        }
        return node->isend();
    }

    void solve(vector<string>&ans, string word, Node* node){
        if(node->isend()){
            ans.push_back(word);
        }
        for(int i=0; i<26; i++){
            char ch = i+'a';
            if(node->find(ch)){
                solve(ans,word+ch,node->next(ch));
            }
        }
    }

    vector<string> autocomplete(string word){
        Node* node = root;
        for(int i=0; i<word.size(); i++){
            if(!node->find(word[i])){
                return {};
            }
            node = node->next(word[i]);
        }
        vector<string> ans;
        solve(ans, word, node);
        return ans;
    }

    void solve_autocorrect(Node* node, char ch, string word1, const string& word2, vector<int> dp,vector<string>& ans, int n){
        vector<int> dp1(n+1, 0);
        dp1[0] = dp[0]+1;

        for(int i=1; i<=n; i++){
            if(ch == word2[i-1]){
                dp1[i] = dp[i-1];
            }
            else{
                dp1[i] = 1+ find_min(dp[i], dp1[i-1], dp[i-1]);
            }
        }

        if(node->isend() && dp1[n] <= 3){
            ans.push_back(word1);
        }

        if(findmin_arr(dp1) <= 3){
            for(int i=0; i<26; i++){
                char n_ch = 'a' + i;
                if (node->find(n_ch)) {
                    solve_autocorrect(node->next(n_ch), n_ch, word1 + n_ch,word2, dp1,ans,n);
                }
            }
        }
    }

    vector<string> autocorrect(string word){
        vector<string> ans;
        vector<int> dp(word.size()+1);
        int n = word.size();
        for(int i=0; i<= n; i++){
            dp[i] = i;
        }
        for(int i=0; i<26; i++){
            char ch = 'a' + i;
            if(root->find(ch)){
                solve_autocorrect(root->next(ch),ch,string(1,ch), word, dp,ans, n);
            }
        }
        return ans;
    }

};

int main(){
    ios_base::sync_with_stdio(0);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int n,q;
    cin >> n >> q;

    TrieHarder trie = TrieHarder();

    for(int i=0; i<n; i++){
        string s;
        cin >> s;
        trie.insertintotrie(s);
    }
    vector<string> answer;

    while(q--){
        int a;
        string s;
        cin >> a >> s;


        if(a == 1){
            bool find = trie.search(s);
            cout << find << endl;
        }
        else if(a == 2){
            vector<string> temp;
            temp = trie.autocomplete(s);
            cout << temp.size() << endl;
            for(auto &str : temp){
                cout << str << endl;
            }
        }
        else if(a == 3){
            vector<string> temp;
            temp = trie.autocorrect(s);
            cout << temp.size() << endl;
            for(auto &str : temp){
                cout << str << endl;
            }
        }
    }
    return 0;
}