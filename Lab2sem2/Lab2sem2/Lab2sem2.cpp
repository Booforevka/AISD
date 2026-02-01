#include <iostream>
#include <vector>
#include <queue>
using namespace std;

const int N = 10;
vector<pair<int, int>> edges;              // список рёбер
vector<vector<int>> adjMatrix(N + 1, vector<int>(N + 1, 0)); // матрица смежности
vector<int> adj[N + 1];                     // список смежности
vector<bool> visited(N + 1, false);

void BFS(int v) {
    queue<int> q;
    q.push(v);
    cout << "BFS:";
    while (!q.empty()) {
        int u = q.front();
        q.pop();

        if (!visited[u]) {
            visited[u] = true;
            cout << u << " ";

            for (int w : adj[u]) {
                if (!visited[w]) {
                    q.push(w);
                }
            }
        }
    }
}

void dfsUtil(int v) {
    visited[v] = true;
    cout << v << " ";
    for (int u : adj[v]) {
        if (!visited[u]) dfsUtil(u);
    }
}

void dfs(int start) {
    visited.assign(N + 1, false);
    cout << "\nDFS:";
    dfsUtil(start);
    cout << endl;
}

int main() {
    setlocale(LC_ALL, "rus");
    vector<pair<int, int>> edges = {
        {1,2},{1,5},{2,7},{2,8},{3,8},
        {4,6},{4,9},{5,6},{6,9},{7,8},{9,10}
    };
    for (auto e : edges) {
        adjMatrix[e.first][e.second] = 1;
        adjMatrix[e.second][e.first] = 1; // так как граф неориентированный
    }

    // ==== 3. Список смежности ====
    for (auto e : edges) {
        adj[e.first].push_back(e.second);
        adj[e.second].push_back(e.first);
    }

    // ==== Вывод ====
    cout << "Список рёбер:" << endl;
    for (auto e : edges) cout << e.first << " - " << e.second << endl;

    cout << "\nМатрица смежности:" << endl;
    for (int i = 1; i <= N; i++) {
        for (int j = 1; j <= N; j++) {
            cout << adjMatrix[i][j] << " ";
        }
        cout << endl;
    }

    cout << "\nСписок смежности:" << endl;
    for (int i = 1; i <= N; i++) {
        cout << i << ": ";
        for (int v : adj[i]) cout << v << " ";
        cout << endl;
    }

    cout << endl;
    BFS(1);
    dfs(1);
}
