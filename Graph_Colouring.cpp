#include <bits/stdc++.h>
using namespace std;

int N, K;
vector<vector<int>> adj;
vector<int> colors;
vector<int> orderv;
bool FIND_ALL = false;
int solutions = 0;

bool safe(int v, int c){
    for(int nb : adj[v]) if(colors[nb] == c) return false;
    return true;
}

void backtrack(int idx){
    if(idx == (int)orderv.size()){
        solutions++;
        cout << "Solution " << solutions << ":";
        for(int v=0; v<N; v++) cout << " " << colors[v];
        cout << "\n";
        return;
    }
    int v = orderv[idx];
    for(int c=1; c<=K; c++){
        if(safe(v,c)){
            colors[v] = c;
            backtrack(idx+1);
            if(!FIND_ALL && solutions>0) return;
            colors[v] = 0;
        }
    }
}

void build_order(){
    vector<pair<int,int>> d;
    for(int i=0;i<N;i++) d.push_back({(int)adj[i].size(), i});
    sort(d.begin(), d.end(), [](auto &a, auto &b){
        if(a.first != b.first) return a.first > b.first;
        return a.second < b.second;
    });
    orderv.clear();
    for(auto &p: d) orderv.push_back(p.second);
}

int main(){
    N = 5;
    K = 3;
    adj.assign(N, {});
    auto add = [&](int u,int v){ adj[u].push_back(v); adj[v].push_back(u); };
    add(0,1); add(0,2); add(1,2); add(1,3); add(2,4);

    colors.assign(N, 0);
    build_order();

    backtrack(0);

    if(solutions == 0) cout << "No valid colouring.\n";
    else cout << "Total solutions: " << solutions << "\n";
}
