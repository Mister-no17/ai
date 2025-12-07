#include <iostream>
#include <vector>
#include <queue>
using namespace std;

int main() {
    int n = 5; // number of nodes

    vector<int> graph[5];

    // edges
    graph[0].push_back(1);
    graph[0].push_back(2);
    graph[1].push_back(3);
    graph[1].push_back(4);

    vector<bool> visited(5, false);
    queue<int> q;

    q.push(0);           // start node
    visited[0] = true;

    cout << "BFS traversal: ";

    while (!q.empty()) {
        int node = q.front();
        q.pop();

    //      if (node == goal) {
    //     cout << "Found goal: " << goal << "\n";
    //     break; // or return here
    // }

        cout << node << " ";

        for (int neighbour : graph[node]) {
            if (!visited[neighbour]) {
                visited[neighbour] = true;
                q.push(neighbour);
            }
        }
    }
    return 0;
}





// USER INPUT.
// #include <iostream>
// #include <vector>
// #include <queue>
// using namespace std;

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
//         graph[v].push_back(u);   // remove this line for directed graph
//     }

//     int start;
//     cout << "Enter starting node: ";
//     cin >> start;

//     vector<bool> visited(n, false);
//     queue<int> q;

//     q.push(start);
//     visited[start] = true;

//     cout << "BFS Traversal: ";

//     while(!q.empty()) {
//         int node = q.front();
//         q.pop();

//         cout << node << " ";

//         for(int neighbour : graph[node]) {
//             if(!visited[neighbour]) {
//                 visited[neighbour] = true;
//                 q.push(neighbour);
//             }
//         }
//     }

//     return 0;
// }




































