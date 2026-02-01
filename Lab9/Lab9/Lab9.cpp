#include <iostream>
#include <vector>
#include <algorithm>
#include <random>
#include <string>
#include <limits>
#include <cmath>
#include <map>
#include <iomanip>

using namespace std;

class GeneticTSP {
private:
    vector<int> cities;
    vector<vector<double>> distances;
    int numCities;
    mt19937 rng;

public:
    GeneticTSP(const vector<int>& cities, const vector<vector<double>>& distances)
        : cities(cities), distances(distances), numCities(cities.size()), rng(random_device{}()) {
    }

    // Инициализация начальной популяции
    vector<vector<int>> initializePopulation(int populationSize) {
        vector<vector<int>> population;
        for (int i = 0; i < populationSize; ++i) {
            vector<int> individual = cities;
            shuffle(individual.begin(), individual.end(), rng);
            population.push_back(individual);
        }
        return population;
    }

    // Вычисление длины маршрута
    double calculateDistance(const vector<int>& route) {
        double totalDistance = 0.0;
        for (int i = 0; i < route.size(); ++i) {
            int fromCity = route[i];
            int toCity = route[(i + 1) % route.size()];
            totalDistance += distances[fromCity][toCity];
        }
        return totalDistance;
    }

    // Функция приспособленности
    double fitness(const vector<int>& route) {
        return 1.0 / calculateDistance(route);
    }

    // Турнирная селекция
    vector<int> selection(const vector<vector<int>>& population, const vector<double>& fitnesses) {
        const int tournamentSize = 3;
        vector<int> tournamentIndices;
        uniform_int_distribution<int> dist(0, population.size() - 1);

        // Выбираем случайных особей для турнира
        for (int i = 0; i < tournamentSize; ++i) {
            tournamentIndices.push_back(dist(rng));
        }

        // Находим лучшую особь в турнире
        int bestIndex = tournamentIndices[0];
        double bestFitness = fitnesses[bestIndex];

        for (int i = 1; i < tournamentSize; ++i) {
            if (fitnesses[tournamentIndices[i]] > bestFitness) {
                bestIndex = tournamentIndices[i];
                bestFitness = fitnesses[bestIndex];
            }
        }

        return population[bestIndex];
    }

    // Упорядоченный кроссовер (OX)
    pair<vector<int>, vector<int>> orderedCrossover(const vector<int>& parent1, const vector<int>& parent2) {
        int size = parent1.size();
        vector<int> child1(size, -1);
        vector<int> child2(size, -1);

        // Выбираем случайные точки кроссовера
        uniform_int_distribution<int> dist(0, size - 1);
        int start = dist(rng);
        int end = dist(rng);

        if (start > end) {
            swap(start, end);
        }

        // Копируем сегмент от родителей
        for (int i = start; i <= end; ++i) {
            child1[i] = parent1[i];
            child2[i] = parent2[i];
        }

        // Заполняем остальные позиции
        fillChild(child1, parent2, end, start);
        fillChild(child2, parent1, end, start);

        return make_pair(child1, child2);
    }

    // Вспомогательная функция для заполнения потомка
    void fillChild(vector<int>& child, const vector<int>& parent, int end, int start) {
        int size = child.size();
        int currentPos = (end + 1) % size;
        int parentPos = (end + 1) % size;

        while (contains(child, -1)) {
            if (!contains(child, parent[parentPos])) {
                child[currentPos] = parent[parentPos];
                currentPos = (currentPos + 1) % size;
            }
            parentPos = (parentPos + 1) % size;
        }
    }

    // Проверка наличия элемента в векторе
    bool contains(const vector<int>& vec, int value) {
        return find(vec.begin(), vec.end(), value) != vec.end();
    }

    // Мутация обменом двух городов
    vector<int> swapMutation(vector<int> individual, double mutationRate = 0.1) {
        uniform_real_distribution<double> rateDist(0.0, 1.0);
        if (rateDist(rng) < mutationRate) {
            uniform_int_distribution<int> indexDist(0, individual.size() - 1);
            int i = indexDist(rng);
            int j = indexDist(rng);
            swap(individual[i], individual[j]);
        }
        return individual;
    }

    // Основной цикл эволюции
    pair<vector<int>, double> evolve(int initialPopulationSize, int numOffspring, int numGenerations) {
        auto population = initializePopulation(initialPopulationSize);
        vector<int> bestIndividual;
        double bestDistance = numeric_limits<double>::max();

        cout << "Начало эволюции..." << endl;
        cout << string(50, '=') << endl;

        for (int generation = 0; generation < numGenerations; ++generation) {
            // Вычисляем приспособленность для каждой особи
            vector<double> fitnesses;
            for (const auto& individual : population) {
                fitnesses.push_back(fitness(individual));
            }

            // Находим лучшую особь
            for (const auto& individual : population) {
                double dist = calculateDistance(individual);
                if (dist < bestDistance) {
                    bestDistance = dist;
                    bestIndividual = individual;
                }
            }

            // Вывод информации о популяции
            cout << "Популяция " << (generation + 1) << ":" << endl;
            cout << "  Лучший маршрут: ";
            printRoute(bestIndividual);
            cout << "  Длина маршрута: " << fixed << setprecision(2) << bestDistance << endl;
            cout << string(30, '-') << endl;

            // Создаем новое поколение
            vector<vector<int>> newPopulation;

            // Элитизм - сохраняем лучшую особь
            newPopulation.push_back(bestIndividual);

            // Скрещивание и мутация
            while (newPopulation.size() < initialPopulationSize) {
                // Селекция родителей
                auto parent1 = selection(population, fitnesses);
                auto parent2 = selection(population, fitnesses);

                // Скрещивание
                auto children = orderedCrossover(parent1, parent2);

                // Мутация
                auto child1 = swapMutation(children.first);
                auto child2 = swapMutation(children.second);

                newPopulation.push_back(child1);
                if (newPopulation.size() < initialPopulationSize) {
                    newPopulation.push_back(child2);
                }
            }

            population = newPopulation;
        }

        // Финальный результат
        cout << string(50, '=') << endl;
        cout << "ФИНАЛЬНЫЙ РЕЗУЛЬТАТ:" << endl;
        cout << "Лучший маршрут: ";
        printRoute(bestIndividual);
        cout << "Длина маршрута: " << fixed << setprecision(2) << bestDistance << endl;

        return make_pair(bestIndividual, bestDistance);
    }

    // Печать маршрута
    void printRoute(const vector<int>& route) {
        for (int i = 0; i < route.size(); ++i) {
            cout << route[i];
            if (i < route.size() - 1) {
                cout << " -> ";
            }
        }
        cout << endl;
    }
};

class GraphManager {
private:
    vector<int> cities;
    vector<vector<double>> distances;

public:
    GraphManager() {}

    // Добавление нового города
    void addCity() {
        int newCity = cities.size();
        cities.push_back(newCity);

        // Обновляем матрицу расстояний
        if (!distances.empty()) {
            for (auto& row : distances) {
                row.push_back(0.0);
            }
        }
        distances.push_back(vector<double>(cities.size(), 0.0));
    }

    // Удаление города
    void removeCity(int cityIndex) {
        if (cityIndex >= 0 && cityIndex < cities.size()) {
            cities.erase(cities.begin() + cityIndex);
            distances.erase(distances.begin() + cityIndex);
            for (auto& row : distances) {
                row.erase(row.begin() + cityIndex);
            }
        }
    }

    // Установка расстояния между городами
    void setDistance(int city1, int city2, double distance) {
        if (city1 >= 0 && city1 < cities.size() && city2 >= 0 && city2 < cities.size()) {
            distances[city1][city2] = distance;
            distances[city2][city1] = distance;
        }
    }

    // Получение текущего графа
    pair<vector<int>, vector<vector<double>>> getGraph() {
        return make_pair(cities, distances);
    }

    // Создание тестового графа
    void createTestGraph() {
        // Очищаем текущий граф
        cities.clear();
        distances.clear();

        // Создаем 8 городов
        for (int i = 0; i < 8; ++i) {
            addCity();
        }

        
        vector<vector<double>> testDistances = {
            {0, 27, 22, 5, 6, 10, 4, 9},
            {27, 0, 24, 1, 6, 7, 3, 17},
            {22, 24, 0, 15, 25, 2, 30, 15},
            {5, 1, 15, 0, 8, 12, 6, 20},
            {6, 6, 25, 8, 0, 18, 9, 11},
            {10, 7, 2, 12, 18, 0, 14, 5},
            {4, 3, 30, 6, 9, 14, 0, 22},
            {9, 17, 15, 20, 11, 5, 22, 0}
        };

        distances = testDistances;
    }

    
    void visualizeGraph(const vector<int>& bestRoute = vector<int>()) {
        cout << "\nВИЗУАЛИЗАЦИЯ ГРАФА:" << endl;
        cout << "Матрица расстояний:" << endl;
        cout << "    ";
        for (int i = 0; i < cities.size(); ++i) {
            cout << setw(4) << i << " ";
        }
        cout << endl;

        for (int i = 0; i < cities.size(); ++i) {
            cout << setw(2) << i << " |";
            for (int j = 0; j < cities.size(); ++j) {
                cout << setw(4) << fixed << setprecision(0) << distances[i][j] << " ";
            }
            cout << endl;
        }

        if (!bestRoute.empty()) {
            cout << "\nОПТИМАЛЬНЫЙ МАРШРУТ:" << endl;
            cout << "Маршрут: ";
            for (int i = 0; i < bestRoute.size(); ++i) {
                cout << bestRoute[i];
                if (i < bestRoute.size() - 1) {
                    cout << " -> ";
                }
            }
            cout << " -> " << bestRoute[0] << endl;
        }
    }
};

// Функция для ввода целого числа с проверкой
int inputInt(const string& prompt) {
    int value;
    while (true) {
        cout << prompt;
        cin >> value;
        if (cin.fail() || value <= 0) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Ошибка! Введите положительное целое число." << endl;
        }
        else {
            break;
        }
    }
    return value;
}

int main() {
    setlocale(LC_ALL, "Russian");

    cout << "ГЕНЕТИЧЕСКИЙ АЛГОРИТМ ДЛЯ ЗАДАЧИ КОММИВОЯЖЕРА" << endl;
    cout << string(50, '=') << endl;

    // Создаем тестовый граф
    GraphManager graphManager;
    graphManager.createTestGraph();
    auto graphData = graphManager.getGraph();
    vector<int> cities = graphData.first;
    vector<vector<double>> distances = graphData.second;

    // Параметры от пользователя
    cout << "\nВведите параметры генетического алгоритма:" << endl;
    int initialPopulationSize = inputInt("Размер начальной популяции: ");
    int numOffspring = inputInt("Количество потомков от одной пары родителей: ");
    int numGenerations = inputInt("Количество поколений (эволюций): ");

    // Создаем и запускаем генетический алгоритм
    GeneticTSP tspSolver(cities, distances);

    cout << "\nЗапуск генетического алгоритма..." << endl;
    auto result = tspSolver.evolve(initialPopulationSize, numOffspring, numGenerations);
    vector<int> bestRoute = result.first;
    double bestDistance = result.second;

    // Визуализация результатов
    graphManager.visualizeGraph(bestRoute);

    // Вывод финального маршрута
    cout << "\n" << string(50, '=') << endl;
    cout << "РЕЗУЛЬТАТЫ:" << endl;
    cout << "Оптимальный маршрут: ";
    tspSolver.printRoute(bestRoute);
    cout << "Общая длина: " << fixed << setprecision(2) << bestDistance << endl;

    return 0;
}