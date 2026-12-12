#include <iostream>
using namespace std;

class Graph {
private:
    int adj[4][4];
    string computers[4] = {
        "Computer 1",
        "Computer 2",
        "Computer 3",
        "Computer 4"
    };

public:
    Graph() {
        for (int i = 0; i < 4; i++) {
            for (int j = 0; j < 4; j++) {
                adj[i][j] = 0;
            }
        }
    }

    void addConnection(int u, int v) {
        adj[u][v] = 1;
        adj[v][u] = 1;
    }

    void display() {
        cout << "Computer Network Adjacency Matrix\n\n";

        cout << "\t";

        for (int i = 0; i < 4; i++) {
            cout << "C" << i + 1 << "\t";
        }

        cout << endl;

        for (int i = 0; i < 4; i++) {
            cout << "C" << i + 1 << "\t";

            for (int j = 0; j < 4; j++) {
                cout << adj[i][j] << "\t";
            }

            cout << endl;
        }
    }
};

int main() {
    Graph g;

    g.addConnection(0, 1);
    g.addConnection(0, 2);
    g.addConnection(1, 3);
    g.addConnection(2, 3);

    g.display();

    return 0;
}
