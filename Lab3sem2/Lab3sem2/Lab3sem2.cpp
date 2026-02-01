#include <iostream>
#include <vector>
#include <queue>
#include <limits>
#include <map>
#include <iomanip>

using namespace std;

class Graph {
private:
    // Список смежности: вершина -> список пар (соседняя_вершина, вес)
    map<char, vector<pair<char, int>>> adjacencyList;
    vector<char> vertices;

public:
    Graph() {
        // Инициализация вершин
        vertices = { 'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H', 'I' };

        // Инициализация списков смежности
        for (char v : vertices) {
            adjacencyList[v] = vector<pair<char, int>>();
        }

        // Добавление рёбер согласно графу
        addEdge('A', 'B', 7);
        addEdge('A', 'C', 10);
        addEdge('B', 'G', 27);
        addEdge('B', 'F', 9);
        addEdge('C', 'F', 8);
        addEdge('C', 'E', 31);
        addEdge('F', 'H', 11);
        addEdge('E', 'D', 32);
        addEdge('D', 'H', 17);
        addEdge('D', 'I', 21);
        addEdge('G', 'I', 15);
        addEdge('H', 'I', 15);
    }

    void addEdge(char from, char to, int weight) {
        adjacencyList[from].push_back({ to, weight });
        adjacencyList[to].push_back({ from, weight }); // Неориентированный граф
    }

    map<char, int> dijkstra(char start) {
        // Инициализация расстояний
        map<char, int> distances;
        for (char v : vertices) {
            distances[v] = numeric_limits<int>::max();
        }
        distances[start] = 0;

        // Приоритетная очередь: пара (расстояние, вершина)
        priority_queue<pair<int, char>, vector<pair<int, char>>, greater<pair<int, char>>> pq;
        pq.push({ 0, start });

        // Множество посещённых вершин
        map<char, bool> visited;
        for (char v : vertices) {
            visited[v] = false;
        }

        while (!pq.empty()) {
            int currentDistance = pq.top().first;
            char currentVertex = pq.top().second;
            pq.pop();

            // Пропускаем, если вершина уже посещена
            if (visited[currentVertex]) {
                continue;
            }

            visited[currentVertex] = true;

            // Проходим по всем соседям текущей вершины
            for (auto& edge : adjacencyList[currentVertex]) {
                char neighbor = edge.first;
                int weight = edge.second;
                int newDistance = currentDistance + weight;

                // Если найден более короткий путь
                if (newDistance < distances[neighbor]) {
                    distances[neighbor] = newDistance;
                    pq.push({ newDistance, neighbor });
                }
            }
        }

        return distances;
    }

    void printGraph() {
        cout << "\n=== Структура графа ===" << endl;
        for (char vertex : vertices) {
            cout << vertex << " -> ";
            for (size_t i = 0; i < adjacencyList[vertex].size(); i++) {
                cout << adjacencyList[vertex][i].first << "(" << adjacencyList[vertex][i].second << ")";
                if (i < adjacencyList[vertex].size() - 1) {
                    cout << ", ";
                }
            }
            cout << endl;
        }
        cout << endl;
    }

    vector<char> getVertices() {
        return vertices;
    }
};

void printHeader() {
    cout << "Алгоритм Дейктры" << endl;
}

void printResults(char startVertex, const map<char, int>& distances) {
    cout << "Результат:\n";
    cout << "\nКратчайшие расстояния от вершины " << startVertex << ":" << endl;
    cout << "|   Вершина   |   Расстояние   |" << endl;

    for (const auto& pair : distances) {
        cout << "|      " << pair.first << "      |";
        if (pair.second == numeric_limits<int>::max()) {
            cout << "       ∞       |" << endl;
        }
        else {
            cout << setw(8) << pair.second << "       |" << endl;
        }
    }
}

char getStartVertex(const vector<char>& vertices) {
    char choice;
    bool validChoice = false;

    cout << "\nДоступные вершины: ";
    for (size_t i = 0; i < vertices.size(); i++) {
        cout << vertices[i];
        if (i < vertices.size() - 1) {
            cout << ", ";
        }
    }
    cout << endl;

    while (!validChoice) {
        cout << "\nВведите стартовую вершину: ";
        cin >> choice;

        // Преобразование в верхний регистр
        choice = toupper(choice);

        // Проверка корректности ввода
        for (char v : vertices) {
            if (v == choice) {
                validChoice = true;
                break;
            }
        }

        if (!validChoice) {
            cout << "Ошибка! Введите корректную вершину из списка." << endl;
        }
    }

    return choice;
}

int main() {

    setlocale(LC_ALL, "Russian");

    printHeader();

    Graph graph;
    graph.printGraph();

    char continueChoice = 'y';

    while (continueChoice == 'y' || continueChoice == 'Y' ||
        continueChoice == 'д' || continueChoice == 'Д') {

        char startVertex = getStartVertex(graph.getVertices());

        cout << "\nВыполнение алгоритма Дейкстры..." << endl;

        map<char, int> distances = graph.dijkstra(startVertex);

        printResults(startVertex, distances);

        cout << "\nХотите выбрать другую стартовую вершину? (y/n): ";
        cin >> continueChoice;
    }

    cout << "\nСпасибо за использование программы!" << endl;
    cout << "Программа завершена." << endl;

    return 0;
}