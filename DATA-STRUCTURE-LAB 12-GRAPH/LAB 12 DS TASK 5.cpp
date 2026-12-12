#include <iostream>
#include <string>
using namespace std;

class Graph {
private:
    string buildings[5] = {
        "Library",
        "Admin Block",
        "Computer Lab",
        "Cafeteria",
        "Science Block"
    };

    int adj[5][5];
    bool visited[5];

public:
    Graph() {
        for (int i = 0; i < 5; i++) {
            visited[i] = false;

            for (int j = 0; j < 5; j++) {
                adj[i][j] = 0;
            }
        }
    }

    void addWalkway(int u, int v) {
        adj[u][v] = 1;
        adj[v][u] = 1;
    }

    void DFS(int vertex) {
        visited[vertex] = true;

        for (int i = 0; i < 5; i++) {
            if (adj[vertex][i] == 1 && !visited[i]) {
                DFS(i);
            }
        }
    }

    void checkConnected() {
        DFS(0);

        bool connected = true;

        for (int i = 0; i < 5; i++) {
            if (!visited[i]) {
                connected = false;
                break;
            }
        }

        if (connected) {
            cout << "Graph is Connected.";
        } else {
            cout << "Graph is Disconnected.";
        }
    }
};

int main() {
    Graph g;

    g.addWalkway(0, 1);
    g.addWalkway(1, 2);
    g.addWalkway(2, 3);
    g.addWalkway(3, 4);

    g.checkConnected();

    return 0;
}
