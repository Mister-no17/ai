#include <iostream>
#include <vector>
using namespace std;

int LIMIT = 3;

bool DLS(int node, vector<int> graph[], vector<bool> &visited, int depth) {
    if (depth > LIMIT)
        return false;

    visited[node] = true;
    cout << node << " ";

    for (int neighbour : graph[node]) {
        if (!visited[neighbour]) {
            if (DLS(neighbour, graph, visited, depth + 1))
                return true;
        }
    }
    return false;
}

int main() {
    int n = 6;
    vector<int> graph[6];

    // Graph edges
    graph[0].push_back(1);
    graph[0].push_back(2);
    graph[1].push_back(3);
    graph[1].push_back(4);
    graph[3].push_back(5);

    vector<bool> visited(n, false);

    cout << "DLS Traversal (Depth Limit = 3): ";
    DLS(0, graph, visited, 0);

    return 0;
}





//USER INPUT
// #include <iostream>
// #include <vector>
// using namespace std;

// int LIMIT;

// void DLS(int node, vector<vector<int>> &graph,
//          vector<bool> &visited, int depth) {
//     if (depth > LIMIT)
//         return;

//     visited[node] = true;
//     cout << node << " ";

//     for (int neighbour : graph[node]) {
//         if (!visited[neighbour]) {
//             DLS(neighbour, graph, visited, depth + 1);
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

//     cout << "Enter depth limit: ";
//     cin >> LIMIT;

//     vector<bool> visited(n, false);

//     cout << "DLS Traversal (Depth Limit = " << LIMIT << "): ";
//     DLS(start, graph, visited, 0);

//     return 0;
// }
