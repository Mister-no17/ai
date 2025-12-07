// #include <iostream>
// #include <vector>
// using namespace std;

// void DFS(int node, vector<int> graph[], vector<bool> &visited) {
//     visited[node] = true;
//     cout << node << " ";

//     for(int neighbour : graph[node]) {
//         if(!visited[neighbour]) {
//             DFS(neighbour, graph, visited);
//         }
//     }
// }

// int main() {
//     int n = 5;
//     vector<int> graph[5];

//     // Adding edges
//     graph[0].push_back(1);
//     graph[0].push_back(2);
//     graph[1].push_back(3);
//     graph[1].push_back(4);

//     vector<bool> visited(n, false);

//     cout << "DFS Traversal: ";
//     DFS(0, graph, visited);

//     return 0;
// }







//USER INPUT.
// #include <iostream>
// #include <vector>
// using namespace std;

// void DFS(int node, vector<vector<int>> &graph, vector<bool> &visited) {
//     visited[node] = true;
//     cout << node << " ";

//     for(int neighbour : graph[node]) {
//         if(!visited[neighbour]) {
//             DFS(neighbour, graph, visited);
//         }
//     }
// }

// int main() {
//     int n, e;
//     cout << "Enter number of nodes: ";
//     cin >> n;

//     cout << "Enter number of edges: ";
//     cin >> e;

//     vector<vector<int>> graph(n);

//     cout << "Enter edges (u v):\n";
//     for(int i = 0; i < e; i++) {
//         int u, v;
//         cin >> u >> v;
//         graph[u].push_back(v);
//         graph[v].push_back(u);   // remove for directed graph
//     }

//     int start;
//     cout << "Enter starting node: ";
//     cin >> start;

//     vector<bool> visited(n, false);

//     cout << "DFS Traversal: ";
//     DFS(start, graph, visited);

//     return 0;
// }



#include<iostream>
#include<vector>

using namespace std;

void DFS(int node, vector<int> graph[],vector<bool> &visited){
    visited[node]=true;
    cout<<node<<" ";

    for(int neighbour : graph[node]){
        if(!visited[neighbour]){
            DFS(neighbour,graph,visited);
        }
    }
}

int main(){
    int n=5;
    vector<int> graph[5];
    
    graph[0].push_back(1);
    graph[0].push_back(2);
    graph[1].push_back(3);
    graph[1].push_back(4);

    vector<bool> visited(n,false);

    cout<<"DFS TRAVERSAL: ";
    DFS(0,graph,visited);
    return 0;
}