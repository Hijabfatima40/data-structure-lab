#include <iostream>
#include <vector>
#include <queue>
using namespace std;

class Graph {
private:
    vector<int> adj[7];
    bool visited[7];

public:
    Graph() {
        for (int i = 0; i < 7; i++) {
            visited[i] = false;
        }
    }

    void addFriendship(int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    void BFS(int start) {
        queue<int> q;

        visited[start] = true;
        q.push(start);

        cout << "BFS Traversal:\n";

        while (!q.empty()) {
            int vertex = q.front();
            q.pop();

            cout << "User " << vertex + 1 << " ";

            for (int i = 0; i < adj[vertex].size(); i++) {
                int next = adj[vertex][i];

                if (visited[next] == false) {
                    visited[next] = true;
                    q.push(next);
                }
            }
        }
    }
};

int main() {
    Graph g;

    g.addFriendship(0, 1);
    g.addFriendship(0, 2);
    g.addFriendship(1, 3);
    g.addFriendship(1, 4);
    g.addFriendship(2, 5);
    g.addFriendship(2, 6);

    g.BFS(0);

    return 0;
}
