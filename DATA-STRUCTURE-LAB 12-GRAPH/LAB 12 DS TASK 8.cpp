#include <iostream>
using namespace std;

class Graph {
private:
    int adj[7][7];
    bool visited[7];

public:
    Graph() {
        for (int i = 0; i < 7; i++) {
            visited[i] = false;

            for (int j = 0; j < 7; j++) {
                adj[i][j] = 0;
            }
        }
    }

    void addRoad(int u, int v) {
        adj[u][v] = 1;
        adj[v][u] = 1;
    }

    void DFS(int vertex) {
        visited[vertex] = true;
        cout << "City " << vertex + 1 << " ";

        for (int i = 0; i < 7; i++) {
            if (adj[vertex][i] == 1 && visited[i] == false) {
                DFS(i);
            }
        }
    }

    void findComponents() {
        int count = 0;

        cout << "Separate Transportation Networks:\n\n";

        for (int i = 0; i < 7; i++) {
            if (visited[i] == false) {
                count++;

                cout << "Network " << count << ": ";
                DFS(i);
                cout << endl;
            }
        }

        cout << "\nTotal Separate Networks: " << count;
    }
};

int main() {
    Graph g;

    g.addRoad(0, 1);
    g.addRoad(1, 2);

    g.addRoad(3, 4);
    g.addRoad(4, 5);

    g.addRoad(5, 3);

    g.findComponents();

    return 0;
}
