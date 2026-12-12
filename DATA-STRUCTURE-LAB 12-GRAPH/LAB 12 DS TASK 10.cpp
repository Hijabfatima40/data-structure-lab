#include <iostream>
#include <vector>
using namespace std;

class Graph {
private:
    vector<int> adj[6];
    bool visited[6];

public:
    Graph() {
        for (int i = 0; i < 6; i++) {
            visited[i] = false;
        }
    }

    void addConnection(int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    void DFS(int vertex) {
        visited[vertex] = true;

        cout << "Computer " << vertex + 1 << " ";

        for (int i = 0; i < adj[vertex].size(); i++) {
            int next = adj[vertex][i];

            if (visited[next] == false) {
                DFS(next);
            }
        }
    }

    void startDFS(int start) {
        cout << "DFS Traversal:\n";
        DFS(start);
    }
};

int main() {
    Graph g;

    g.addConnection(0, 1);
    g.addConnection(0, 2);
    g.addConnection(1, 3);
    g.addConnection(2, 4);
    g.addConnection(3, 5);

    g.startDFS(0);

    return 0;
}
