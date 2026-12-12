#include <iostream>
using namespace std;

class Graph {
private:
    int adj[8][8];
    bool visited[8];

public:
    Graph() {
        for (int i = 0; i < 8; i++) {
            visited[i] = false;

            for (int j = 0; j < 8; j++) {
                adj[i][j] = 0;
            }
        }
    }

    void addFriendship(int u, int v) {
        adj[u][v] = 1;
        adj[v][u] = 1;
    }

    void DFS(int vertex) {
        visited[vertex] = true;
        cout << vertex + 1 << " ";

        for (int i = 0; i < 8; i++) {
            if (adj[vertex][i] == 1 && visited[i] == false) {
                DFS(i);
            }
        }
    }

    void findComponents() {
        int count = 0;

        cout << "Connected Components:\n";

        for (int i = 0; i < 8; i++) {
            if (visited[i] == false) {
                count++;

                cout << "Group " << count << ": ";
                DFS(i);
                cout << endl;
            }
        }

        cout << "\nTotal Connected Components: " << count;
    }
};

int main() {
    Graph g;

    g.addFriendship(0, 1);
    g.addFriendship(1, 2);
    g.addFriendship(3, 4);
    g.addFriendship(4, 5);
    g.addFriendship(6, 7);

    g.findComponents();

    return 0;
}
