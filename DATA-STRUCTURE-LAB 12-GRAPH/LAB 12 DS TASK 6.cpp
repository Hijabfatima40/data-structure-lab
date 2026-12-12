#include <iostream>
using namespace std;

class Graph {
private:
    int adj[6][6];
    bool visited[6];

public:
    Graph() {
        for (int i = 0; i < 6; i++) {
            visited[i] = false;

            for (int j = 0; j < 6; j++) {
                adj[i][j] = 0;
            }
        }
    }

    void addConnection(int u, int v) {
        adj[u][v] = 1;
        adj[v][u] = 1;
    }

    void DFS(int vertex) {
        visited[vertex] = true;

        for (int i = 0; i < 6; i++) {
            if (adj[vertex][i] == 1 && visited[i] == false) {
                DFS(i);
            }
        }
    }

    void checkConnectivity() {
        DFS(0);

        bool connected = true;

        for (int i = 0; i < 6; i++) {
            if (visited[i] == false) {
                connected = false;
                break;
            }
        }

        if (connected) {
            cout << "All routers are connected.";
        } else {
            cout << "Network is disconnected.";
        }
    }
};

int main() {
    Graph g;

    g.addConnection(0, 1);
    g.addConnection(0, 2);
    g.addConnection(1, 3);
    g.addConnection(2, 4);
    g.addConnection(3, 5);
    g.addConnection(4, 5);

    g.checkConnectivity();

    return 0;
}
