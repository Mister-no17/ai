#include <iostream>
#include <vector>
#include <queue>
#include <climits>
using namespace std;

int h(int n) {         // heuristic
    int H[] = {4, 2, 2, 1, 1, 0};   // goal = 5
    return H[n];
}

int main() {
    int n = 6;
    vector<vector<pair<int,int>>> g(n);

    g[0]={{1,2},{2,4}};
    g[1]={{3,7}};
    g[2]={{3,1},{4,3}};
    g[3]={{5,1}};
    g[4]={{5,5}};

    vector<int> dist(n, INT_MAX), parent(n,-1);
    priority_queue<pair<int,int>,vector<pair<int,int>>,greater<pair<int,int>>> pq;

    dist[0]=0;
    pq.push({h(0),0});

    while(!pq.empty()){
        int u=pq.top().second; pq.pop();
        if(u==5) break;

        for(auto e:g[u]){
            int v=e.first, w=e.second;
            if(dist[u]+w < dist[v]){
                dist[v]=dist[u]+w;
                parent[v]=u;
                pq.push({dist[v]+h(v), v});
            }
        }
    }

    cout<<"Path: ";
    for(int v=5; v!=-1; v=parent[v]) cout<<v<<" ";
    cout<<"\nCost = "<<dist[5];

    return 0;
}


// #include<iostream>
// #include<climits>
// #include<vector>
// #include<queue>

// using namespace std;

// int heuristic(int node){
//     int h[]={4,2,2,1,1,0};
//     return h[node];
// }

// int main(){
//     int n=6;
//     vector<vector<pair<int,int>>> graph;

//     graph[0]={{1,2},{2,4}};
//     graph[1]={{3,7}};
//     graph[2]={{3,1},{4,3}};
//     graph[3]={{5,1}};
//     graph[4]={{5,5}};

//     vector<int> dist(n,INT_MAX), parent(n,-1);
//     priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> pq;
    

//     dist[0]=0; //start node

//     pq.push({heuristic(0),0});

//     while(!pq.empty()){
//         int u=pq.top().second;
//         pq.pop();

//         if(u==5){
//             break;
//         }

//         for(auto e : graph[u]){
//             int v=e.first , w=e.second;

//             if(dist[u]+w < dist[v]){
//                 dist[v]=dist[u]+w;
//                 parent[v]=u;
//                 pq.push({heuristic(v)+dist[v],v});
//             }
//         }
//     }

//     for(int v=5; v!=-1; v=parent[v]){
//         cout<<v<<" ";
//     }
//     cout<<"Cost: "<<dist[5];

//     return 0;
// }












































