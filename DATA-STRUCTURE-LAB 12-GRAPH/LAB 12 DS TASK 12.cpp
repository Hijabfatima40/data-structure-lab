#include <iostream>
#include <vector>
#include <queue>
#include <string>
using namespace std;

class Graph {
private:
    vector<int> adj[7];

    string departments[7] = {
        "Reception",
        "Emergency",
        "Cardiology",
        "Neurology",
        "Radiology",
        "Pharmacy",
        "Laboratory"
    };

    bool visited[7];

public:
    Graph() {
        for (int i = 0; i < 7; i++) {
            visited[i] = false;
        }
    }

    void addPathway(int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    void BFS(int start) {
        queue<int> q;

        visited[start] = true;
        q.push(start);

        cout << "Hospital Department BFS Traversal:\n";

        while (!q.empty()) {
            int vertex = q.front();
            q.pop();

            cout << departments[vertex] << endl;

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

    g.addPathway(0, 1);
    g.addPathway(0, 2);
    g.addPathway(1, 3);
    g.addPathway(1, 4);
    g.addPathway(2, 5);
    g.addPathway(2, 6);

    g.BFS(0);

    return 0;
}
