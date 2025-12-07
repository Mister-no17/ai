#include <bits/stdc++.h>
using namespace std;

// ---------------- SIMPLE COMMON PART ----------------
int A = 4, B = 3;                      // capacities
pair<int,int> START = {4,1};
pair<int,int> GOAL  = {0,2};

bool isGoal(pair<int,int> s){ return s == GOAL; }

vector<pair<string,pair<int,int>>> getNext(pair<int,int> s){
    int a = s.first, b = s.second;
    vector<pair<string,pair<int,int>>> out;

    out.push_back({"Fill A",  {A, b}});
    out.push_back({"Fill B",  {a, B}});
    out.push_back({"Empty A", {0, b}});
    out.push_back({"Empty B", {a, 0}});

    if(a > 0 && b < B){
        int p = min(a, B - b);
        out.push_back({"Pour A->B", {a - p, b + p}});
    }
    if(b > 0 && a < A){
        int p = min(b, A - a);
        out.push_back({"Pour B->A", {a + p, b - p}});
    }
    return out;
}

vector<pair<string,pair<int,int>>> buildPath(
    map<pair<int,int>, pair<string,pair<int,int>>> &parent,
    pair<int,int> end)
{
    vector<pair<string,pair<int,int>>> path;
    if(parent.count(end) == 0) return path;
    while(parent[end].second.first != -1){
        path.push_back({parent[end].first, end});
        end = parent[end].second;
    }
    reverse(path.begin(), path.end());
    return path;
}

void printPath(const vector<pair<string,pair<int,int>>> &path){
    if(path.empty()){ 
        cout << "No solution.\n"; 
        return; 
    }
    cout << "Steps:\n";
    for(int i=0;i<path.size();++i){
        cout << i+1 << ". " << path[i].first
             << " -> (" << path[i].second.first
             << "," << path[i].second.second << ")\n";
    }
}
// ---------------- end of common code ----------------

// ---------------- BFS (simple) ----------------
vector<pair<string,pair<int,int>>> BFS(){
    queue<pair<int,int>> q;
    map<pair<int,int>, pair<string,pair<int,int>>> parent;

    q.push(START);
    parent[START] = {"", {-1,-1}};

    while(!q.empty()){
        auto cur = q.front(); q.pop();
        if(isGoal(cur)) return buildPath(parent, cur);

        for(auto nxt : getNext(cur)){
            auto st = nxt.second;
            if(parent.count(st) == 0){
                parent[st] = {nxt.first, cur};
                q.push(st);
            }
        }
    }
    return {}; 
}

// ---------------- DFS (iterative, simple) ----------------
vector<pair<string,pair<int,int>>> DFS(){
    vector<pair<int,int>> st;
    map<pair<int,int>, pair<string,pair<int,int>>> parent;
    set<pair<int,int>> visited;
    st.push_back(START);
    parent[START] = {"", {-1,-1}};
    visited.insert(START);

    while(!st.empty()){
        auto cur = st.back(); st.pop_back();
        if(isGoal(cur)) return buildPath(parent, cur);

        auto nexts = getNext(cur);
        for(auto &pr : nexts){
            auto state = pr.second;
            if(!visited.count(state)){
                visited.insert(state);
                parent[state] = {pr.first, cur};
                st.push_back(state);
            }
        }
    }
    return {};
}

// // ---------------- DLS (depth-limited, simple recursive) ----------------
// int LIMIT = 3;
// bool DLS_rec(pair<int,int> cur, int depth,
//              map<pair<int,int>, pair<string,pair<int,int>>> &parent,
//              set<pair<int,int>> &onpath)
// {
//     if(isGoal(cur)) return true;
//     if(depth >= LIMIT) return false;
//     for(auto &pr : getNext(cur)){
//         auto nxt = pr.second;
//         if(onpath.count(nxt)) continue;
//         parent[nxt] = { pr.first, cur };
//         onpath.insert(nxt);
//         if(DLS_rec(nxt, depth + 1, parent, onpath)) return true;
//         onpath.erase(nxt);
//         parent.erase(nxt);
//     }
//     return false;
// }

// vector<pair<string,pair<int,int>>> DLS(){
//     map<pair<int,int>, pair<string,pair<int,int>>> parent;
//     set<pair<int,int>> onpath;
//     parent[START] = {"", {-1,-1}};
//     onpath.insert(START);
//     if(DLS_rec(START, 0, parent, onpath)){
//         if(parent.count(GOAL)) return buildPath(parent, GOAL);
//         for(auto &p : parent) if(p.first == GOAL) return buildPath(parent, p.first);
//     }
//     return {}; 
// }


// ---------------- Best-First (greedy by h) simple ----------------
int h(pair<int,int> s){ return abs(s.first - GOAL.first) + abs(s.second - GOAL.second); }

vector<pair<string,pair<int,int>>> BestFirst(){
    using P = pair<int, pair<int,int>>; // (h, state)
    priority_queue<P, vector<P>, greater<P>> pq;
    map<pair<int,int>, pair<string,pair<int,int>>> parent;
    set<pair<int,int>> closed;

    pq.push({h(START), START});
    parent[START] = {"", {-1,-1}};

    while(!pq.empty()){
        auto top = pq.top(); pq.pop();
        auto cur = top.second;
        if(closed.count(cur)) continue;
        closed.insert(cur);

        if(isGoal(cur)) return buildPath(parent, cur);

        for(auto &pr : getNext(cur)){
            auto nxt = pr.second;
            if(closed.count(nxt)) continue;
            if(parent.count(nxt) == 0) parent[nxt] = {pr.first, cur};
            pq.push({h(nxt), nxt});
        }
    }
    return {};
}

// ---------------- A* (simple) ----------------
vector<pair<string,pair<int,int>>> AStar(){
    using P = pair<int, pair<int,int>>; // (f, state)
    priority_queue<P, vector<P>, greater<P>> open;
    map<pair<int,int>, int> g;
    map<pair<int,int>, pair<string,pair<int,int>>> parent;
    set<pair<int,int>> closed;

    open.push({h(START), START});
    g[START] = 0;
    parent[START] = {"", {-1,-1}};

    while(!open.empty()){
        auto top = open.top(); open.pop();
        auto cur = top.second;
        if(closed.count(cur)) continue;
        if(isGoal(cur)) return buildPath(parent, cur);
        closed.insert(cur);

        for(auto &pr : getNext(cur)){
            auto nxt = pr.second;
            int tentative = g[cur] + 1;
            if(!g.count(nxt) || tentative < g[nxt]){
                g[nxt] = tentative;
                parent[nxt] = {pr.first, cur};
                int f = tentative + h(nxt);
                open.push({f, nxt});
            }
        }
    }
    return {};
}

// ---------------- MAIN ----------------
int main(){
    cout << "BFS:\n";
    auto p1 = BFS(); printPath(p1); cout << "\n";

    cout << "DFS:\n";
    auto p2 = DFS(); printPath(p2); cout << "\n";

    // cout << "DLS (limit=3):\n";
    // auto p3 = DLS(); printPath(p3); cout << "\n";

    cout << "Best-First:\n";
    auto p4 = BestFirst(); printPath(p4); cout << "\n";

    cout << "A*:\n";
    auto p5 = AStar(); printPath(p5); cout << "\n";

    return 0;
}


 // or DFS(), DLS(), BestFirst(), AStar()