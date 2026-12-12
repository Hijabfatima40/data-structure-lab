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

public:
    Graph() {
        for (int i = 0; i < 5; i++) {
            for (int j = 0; j < 5; j++) {
                adj[i][j] = 0;
            }
        }
    }

    void addRoad(int u, int v) {
        adj[u][v] = 1;
        adj[v][u] = 1;
    }

    void display() {
        cout << "University Campus Road Network\n\n";

        for (int i = 0; i < 5; i++) {
            cout << buildings[i] << " is connected to: ";

            for (int j = 0; j < 5; j++) {
                if (adj[i][j] == 1) {
                    cout << buildings[j] << " ";
                }
            }

            cout << endl;
        }
    }
};

int main() {
    Graph g;

    g.addRoad(0, 1);
    g.addRoad(0, 2);
    g.addRoad(1, 3);
    g.addRoad(2, 4);
    g.addRoad(3, 4);

    g.display();

    return 0;
}
