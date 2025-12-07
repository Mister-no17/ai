#include <iostream>
#include <vector>
#include <queue>
using namespace std;

int heuristic(int node) {
    int h[] = {5, 3, 4, 2, 1, 0};
    return h[node];
}

int main() {
    int n = 6;
    int start = 0;   // ✅ start node variable
    int goal  = 5;   // ✅ goal node variable

    vector<int> graph[6];

    graph[0].push_back(1);
    graph[0].push_back(2);
    graph[1].push_back(3);
    graph[1].push_back(4);
    graph[2].push_back(4);
    graph[3].push_back(5);
    graph[4].push_back(5);

    vector<bool> visited(n, false);

    priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> pq;

    pq.push({heuristic(start), start});   // ✅ use start

    cout << "Best First Search Traversal: ";

    while (!pq.empty()) {
        int node = pq.top().second;
        pq.pop();

        if (visited[node]) continue;

        visited[node] = true;
        cout << node << " ";

        if (node == goal) break;   // ✅ use goal

        for (int neighbour : graph[node]) {
            if (!visited[neighbour]) {
                pq.push({heuristic(neighbour), neighbour});
            }
        }
    }

    return 0;
}






//USER INPUT
// #include <iostream>
// #include <vector>
// #include <queue>
// using namespace std;

// // heuristic values (user-defined)
// int heuristic(int node, vector<int> &h) {
//     return h[node];
// }

// int main() {
//     int n, e;
//     cout << "Enter number of nodes: ";
//     cin >> n;

//     cout << "Enter number of edges: ";
//     cin >> e;

//     vector<vector<int>> graph(n);

//     cout << "Enter edges (u v):\n";
//     for (int i = 0; i < e; i++) {
//         int u, v;
//         cin >> u >> v;
//         graph[u].push_back(v);
//         graph[v].push_back(u);   // remove for directed graph
//     }

//     vector<int> h(n);
//     cout << "Enter heuristic values for each node:\n";
//     for (int i = 0; i < n; i++) {
//         cin >> h[i];
//     }

//     int start, goal;
//     cout << "Enter start node: ";
//     cin >> start;
//     cout << "Enter goal node: ";
//     cin >> goal;

//     vector<bool> visited(n, false);

//     // Min-heap priority queue (h, node)
//     priority_queue<pair<int,int>,
//         vector<pair<int,int>>,
//         greater<pair<int,int>>> pq;

//     pq.push({heuristic(start, h), start});

//     cout << "Best First Search Traversal: ";

//     while (!pq.empty()) {
//         int node = pq.top().second;
//         pq.pop();

//         if (visited[node])
//             continue;

//         visited[node] = true;
//         cout << node << " ";

//         if (node == goal)
//             break;

//         for (int neighbour : graph[node]) {
//             if (!visited[neighbour]) {
//                 pq.push({heuristic(neighbour, h), neighbour});
//             }
//         }
//     }

//     return 0;
// }



// #include<iostream>
// #include<vector>
// #include<queue>

// using namespace std;

// int heuristic(int node){
//     int h[]={5,3,4,2,1,0};
//     return h[node];
// }

// int main(){
//     int n = 6;
//     int start=0;
//     int goal=5;

//     vector<int> graph[6];

//     graph[0].push_back(1);
//     graph[0].push_back(2);
//     graph[1].push_back(3);
//     graph[1].push_back(4);
//     graph[2].push_back(4);
//     graph[3].push_back(5);
//     graph[4].push_back(5);


//     vector<bool> visited(n,false);

//     priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> pq;
    

//     pq.push({heuristic(start),start});
//     cout<<"Best First Search Traversal:";

//     while(!pq.empty()){
//         int node = pq.top().second;
//         pq.pop();

//         if(visited[node]){
//             continue;
//         }

//         visited[node]=true;
//         cout<<node<<" ";

//         if(node==goal){
//             break;
//         }

//         for(int neighbour : graph[node]){
//             if(!visited[neighbour]){
//                 pq.push({heuristic(neighbour),neighbour});
//             }
//         }

//     }

//     return 0;

// }






































