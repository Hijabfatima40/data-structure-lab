#include <iostream>
#include <string>
using namespace std;

class Graph {
private:
    string users[5] = {"Ali", "Ahmed", "Sara", "Ayesha", "Usman"};
    int adj[5][5]s;

public:
    void addFriendship(int u, int v) {
        adj[u][v] = 1;
        adj[v][u] = 1;
    }

    void display() {
        cout << "Social Media Friendship Network\n\n";

        for (int i = 0; i < 5; i++) {
            cout << users[i] << " is friends with: ";

            for (int j = 0; j < 5; j++) {
                if (adj[i][j] == 1) {
                    cout << users[j] << " ";
                }
            }

            cout << endl;
        }
    }
};

int main() {
    Graph g;

    g.addFriendship(0, 1);
    g.addFriendship(0, 2);
    g.addFriendship(1, 3);
    g.addFriendship(2, 4);
    g.addFriendship(3, 4);

    g.display();

    return 0;
}
