#include <iostream>
#include <vector>
#include <iomanip>
#include <climits>

using namespace std;

const int INF = INT_MAX;
class FloydWarshall {
private:
    int n; // количество вершин
    vector<vector<int>> D; // матрица кратчайших расстояний
    vector<vector<int>> S; // матрица последовательности вершин

public:
    FloydWarshall(int vertices) : n(vertices) {
        D.assign(n, vector<int>(n, INF));
        S.assign(n, vector<int>(n, 0));

        // Инициализируем матрицу последовательности
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                S[i][j] = j;
            }
        }
    }

    // Установить вес ребра между вершинами
    void setEdge(int from, int to, int weight) {
        if (from >= 0 && from < n && to >= 0 && to < n) {
            D[from][to] = weight;
        }
    }

    // Установить диагональные элементы в 0
    void setDiagonal() {
        for (int i = 0; i < n; i++) {
            D[i][i] = 0;
        }
    }

    // Основной алгоритм Флойда-Уоршелла
    void findAllShortestPaths() {
        cout << "Начальная матрица D0 = C:" << endl;
        printMatrix(D, true);
        cout << endl;

        cout << "Начальная матрица S0:" << endl;
        printMatrix(S, false);  
        cout << endl;

        // Основной цикл алгоритма
        for (int k = 0; k < n; k++) {
            cout << "Шаг " << (k + 1) << " (через вершину " << (k + 1) << "):" << endl;

            for (int i = 0; i < n; i++) {
                for (int j = 0; j < n; j++) {
                    // Проверяем, существуют ли пути через k
                    if (D[i][k] != INF && D[k][j] != INF) {
                        int newDistance = D[i][k] + D[k][j];

                        if (newDistance < D[i][j]) {
                            D[i][j] = newDistance;
                            S[i][j] = S[i][k]; // обновляем следующую вершину
                        }
                    }
                }
            }

            cout << "Матрица D" << (k + 1) << ":" << endl;
            printMatrix(D, true);
            cout << endl;

            cout << "Матрица S" << (k + 1) << ":" << endl;
            printMatrix(S, false);
            cout << endl;
        }
    }

    // Печать матрицы
    void printMatrix(const vector<vector<int>>& matrix, bool isDistance) {
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (isDistance && matrix[i][j] == INF) {
                    cout << setw(4) << "∞";
                }
                else if (isDistance) {
                    cout << setw(4) << matrix[i][j];
                }
                else {
                    cout << setw(4) << (matrix[i][j] + 1); // +1 для отображения вершин с 1
                }
            }
            cout << endl;
        }
    }

    // Печать финальных результатов
    void printResults() {
        cout << "=== ФИНАЛЬНЫЕ РЕЗУЛЬТАТЫ ===" << endl;
        cout << "Матрица кратчайших расстояний D:" << endl;
        printMatrix(D, true);
        cout << endl;

        cout << "Матрица последовательности вершин S:" << endl;
        printMatrix(S, false);
        cout << endl;
    }

    // Восстановление пути между двумя вершинами
    vector<int> getPath(int from, int to) {
        vector<int> path;

        if (D[from][to] == INF) {
            cout << "Путь от вершины " << (from + 1) << " к вершине " << (to + 1) << " не существует!" << endl;
            return path;
        }

        int current = from;
        path.push_back(current + 1); // +1 для отображения с 1

        while (current != to) {
            current = S[current][to];
            path.push_back(current + 1);
        }

        return path;
    }

    // Печать конкретного пути
    void printPath(int from, int to) {
        vector<int> path = getPath(from, to);

        if (!path.empty()) {
            cout << "Кратчайший путь от вершины " << (from + 1) << " к вершине " << (to + 1)
                << " (длина " << D[from][to] << "): ";

            for (size_t i = 0; i < path.size(); i++) {
                cout << path[i];
                if (i < path.size() - 1) cout << " -> ";
            }
            cout << endl;
        }
    }
};

int main() {
    // Инициализируем граф с 6 вершинами (нумерация с 0)
    FloydWarshall graph(6);
    setlocale(LC_ALL, "rus");

    // Устанавливаем диагональные элементы в 0
    graph.setDiagonal();

    // Добавляем рёбра согласно исходной матрице D0 = C
    // Вершина 0 (в матрице вершина 1)
    graph.setEdge(0, 1, 28);  // 1→2: 28
    graph.setEdge(0, 2, 21);  // 1→3: 21
    graph.setEdge(0, 3, 59);  // 1→4: 59
    graph.setEdge(0, 4, 12);  // 1→5: 12
    graph.setEdge(0, 5, 27);  // 1→6: 27

    // Вершина 1 (в матрице вершина 2)
    graph.setEdge(1, 0, 7);   // 2→1: 7
    graph.setEdge(1, 2, 24);  // 2→3: 24
    graph.setEdge(1, 4, 21);  // 2→5: 21
    graph.setEdge(1, 5, 9);   // 2→6: 9

    // Вершина 2 (в матрице вершина 3)
    graph.setEdge(2, 0, 9);   // 3→1: 9
    graph.setEdge(2, 1, 32);  // 3→2: 32
    graph.setEdge(2, 3, 13);  // 3→4: 13
    graph.setEdge(2, 4, 11);  // 3→5: 11

    // Вершина 3 (в матрице вершина 4)
    graph.setEdge(3, 0, 8);   // 4→1: 8
    graph.setEdge(3, 2, 5);   // 4→3: 5
    graph.setEdge(3, 4, 16);  // 4→5: 16

    // Вершина 4 (в матрице вершина 5)
    graph.setEdge(4, 0, 14);  // 5→1: 14
    graph.setEdge(4, 1, 13);  // 5→2: 13
    graph.setEdge(4, 2, 15);  // 5→3: 15
    graph.setEdge(4, 3, 10);  // 5→4: 10
    graph.setEdge(4, 5, 22);  // 5→6: 22

    // Вершина 5 (в матрице вершина 6)
    graph.setEdge(5, 0, 15);  // 6→1: 15
    graph.setEdge(5, 1, 18);  // 6→2: 18
    graph.setEdge(5, 4, 6);   // 6→5: 6

    cout << "Алгоритм Флойда-Уоршелла для поиска кратчайших путей" << endl;
    cout << "=====================================================" << endl << endl;

    graph.findAllShortestPaths();

    
    graph.printResults();

    // Примеры восстановления путей
    cout << "=== ПРИМЕРЫ КРАТЧАЙШИХ ПУТЕЙ ===" << endl;
    graph.printPath(0, 3); // от вершины 1 к вершине 4
    graph.printPath(1, 4); // от вершины 2 к вершине 5
    graph.printPath(5, 2); // от вершины 6 к вершине 3
    graph.printPath(2, 5); // от вершины 3 к вершине 6

    return 0;
}