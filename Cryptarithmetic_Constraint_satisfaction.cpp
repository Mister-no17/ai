//Try digits for each letter one-by-one, avoid invalid states early, 
//and stop once you find a digit assignment that makes the equation numerically correct.

#include <bits/stdc++.h>
using namespace std;

using State = unordered_map<char,int>;
string eq = "TWO+TWO=FOUR";

string trim(const string &s){ string t; for(char c:s) if(!isspace(c)) t.push_back(c); return t; }

vector<string> split_add(const string &s){
    vector<string> v; string cur;
    for(char c:s){ if(c=='+'){ v.push_back(cur); cur.clear(); } else cur.push_back(c); }
    v.push_back(cur); return v;
}

long long val(const string &w, State &A){
    long long x=0; for(char c:w) x = x*10 + A[c]; return x;
}

bool leading_zero(const string &w, State &A){
    return w.size()>1 && A[w[0]]==0;
}

bool solve_rec(vector<char> &L, int i, vector<bool> &used, State &A,
               vector<string> &add, string &res){
    if(i==L.size()){
        for(auto &w:add) if(leading_zero(w,A)) return false;
        if(leading_zero(res,A)) return false;
        long long sum=0; for(auto &w:add) sum+=val(w,A);
        return sum==val(res,A);
    }
    for(int d=0; d<=9; d++){
        if(used[d]) continue;
        A[L[i]] = d;
        used[d] = true;
        if(solve_rec(L, i+1, used, A, add, res)) return true;
        used[d] = false;
        A.erase(L[i]);
    }
    return false;
}

int main(){
    eq = trim(eq);
    auto p = eq.find('=');
    string left = eq.substr(0,p);
    string res = eq.substr(p+1);
    auto add = split_add(left);

    set<char> S;
    for(auto &w:add) for(char c:w) S.insert(c);
    for(char c:res) S.insert(c);
    vector<char> L(S.begin(), S.end());
    vector<bool> used(10,false);
    State A;

    if(solve_rec(L,0,used,A,add,res)){
        cout << "Solved: " << eq << "\n";
        for(auto &x:A) cout << x.first << "=" << x.second << " ";
        cout << "\n";
        long long sum=0; for(auto &w:add) sum+=val(w,A);
        cout << "Check: ";
        for(int i=0;i<add.size();i++){
            cout<<val(add[i],A);
            if(i+1<add.size()) cout<<" + ";
        }
        cout<<" = "<<val(res,A)<<"\n";
    } else {
        cout << "No solution.\n";
    }
}
