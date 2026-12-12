#include <iostream>
#include <vector>
#include <string>
using namespace std;

class Graph {
private:
    vector<int> adj[7];
    string buildings[7] = {
        "Library",
        "Admin Block",
        "Computer Lab",
        "Cafeteria",
        "Science Block",
        "Auditorium",
        "Hostel"
    };
    bool visited[7];

public:
    Graph() {
        for (int i = 0; i < 7; i++) {
            visited[i] = false;
        }
    }

    void addConnection(int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    void DFS(int vertex) {
        visited[vertex] = true;

        cout << buildings[vertex] << " ";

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
    g.addConnection(4, 6);

    g.startDFS(0);

    return 0;
}
