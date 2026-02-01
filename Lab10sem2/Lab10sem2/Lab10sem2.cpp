#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>
#include <random>
#include <iomanip>
#include <limits>
#include <ctime>

using namespace std;

class AntColonyOptimization {
private:
    int n; 
    vector<vector<double>> distance; 
    vector<vector<double>> pheromone; 
    vector<vector<double>> heuristic; 

    
    double alpha; 
    double beta;  
    double initialPheromone;
    double evaporationRate = 0.5; 
    double q = 100; 

    int numIterations;
    int numAnts;

    
    vector<int> bestTour;
    double bestTourLength;

    
    mt19937 rng;

public:
    AntColonyOptimization(int cities, double initPheromone, double a, double b, int iterations)
        : n(cities), initialPheromone(initPheromone), alpha(a), beta(b), numIterations(iterations) {

        rng.seed(time(nullptr));
        numAnts = n; 

        
        distance.resize(n, vector<double>(n, 0.0));
        pheromone.resize(n, vector<double>(n, initialPheromone));
        heuristic.resize(n, vector<double>(n, 0.0));

        
        generateDistances();

        
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (i != j) {
                    heuristic[i][j] = 1.0 / distance[i][j];
                }
            }
        }

        bestTourLength = numeric_limits<double>::max();
    }

    
    void generateDistances() {
        uniform_real_distribution<double> dist(1.0, 100.0);

        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                double d = dist(rng);
                distance[i][j] = d;
                distance[j][i] = d;
            }
        }
    }

    
    int selectNextCity(int currentCity, const vector<bool>& visited) {
        vector<double> probabilities(n, 0.0);
        double sum = 0.0;

        
        for (int i = 0; i < n; i++) {
            if (!visited[i]) {
                probabilities[i] = pow(pheromone[currentCity][i], alpha) *
                    pow(heuristic[currentCity][i], beta);
                sum += probabilities[i];
            }
        }

        if (sum == 0.0) {
            // Если сумма вероятностей равна 0, выбираем случайный непосещенный город
            vector<int> availableCities;
            for (int i = 0; i < n; i++) {
                if (!visited[i]) {
                    availableCities.push_back(i);
                }
            }
            uniform_int_distribution<int> dist(0, availableCities.size() - 1);
            return availableCities[dist(rng)];
        }

        // Нормализация вероятностей
        for (int i = 0; i < n; i++) {
            if (!visited[i]) {
                probabilities[i] /= sum;
            }
        }

        // Рулеточный выбор
        uniform_real_distribution<double> dist(0.0, 1.0);
        double r = dist(rng);
        double cumulative = 0.0;

        for (int i = 0; i < n; i++) {
            if (!visited[i]) {
                cumulative += probabilities[i];
                if (r <= cumulative) {
                    return i;
                }
            }
        }

        // Если что-то пошло не так, возвращаем первый непосещенный город
        for (int i = 0; i < n; i++) {
            if (!visited[i]) {
                return i;
            }
        }

        return -1;
    }

    // Построение маршрута для одного муравья
    vector<int> constructTour(int startCity) {
        vector<int> tour;
        tour.reserve(n + 1);
        vector<bool> visited(n, false);

        int currentCity = startCity;
        tour.push_back(currentCity);
        visited[currentCity] = true;

        // Посещение всех городов
        for (int i = 0; i < n - 1; i++) {
            int nextCity = selectNextCity(currentCity, visited);
            tour.push_back(nextCity);
            visited[nextCity] = true;
            currentCity = nextCity;
        }

        // Возврат в начальный город
        tour.push_back(startCity);
        return tour;
    }

    // Вычисление длины маршрута
    double calculateTourLength(const vector<int>& tour) {
        double length = 0.0;
        for (size_t i = 0; i < tour.size() - 1; i++) {
            length += distance[tour[i]][tour[i + 1]];
        }
        return length;
    }

    
    void evaporatePheromones() {
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                pheromone[i][j] *= (1.0 - evaporationRate);
                
                if (pheromone[i][j] < 0.001) {
                    pheromone[i][j] = 0.001;
                }
            }
        }
    }

    
    void updatePheromones(const vector<vector<int>>& tours, const vector<double>& tourLengths) {
        for (int k = 0; k < numAnts; k++) {
            double deltaPheromone = q / tourLengths[k];

            for (size_t i = 0; i < tours[k].size() - 1; i++) {
                int from = tours[k][i];
                int to = tours[k][i + 1];
                pheromone[from][to] += deltaPheromone;
                pheromone[to][from] += deltaPheromone; 
            }
        }
    }

    
    void run() {
        cout << "Начало работы муравьиного алгоритма\n";
        cout << "Параметры: alpha=" << alpha << ", beta=" << beta
            << ", начальный феромон=" << initialPheromone
            << ", количество итераций=" << numIterations << "\n\n";

        for (int iteration = 0; iteration < numIterations; iteration++) {
            vector<vector<int>> antTours(numAnts);
            vector<double> antTourLengths(numAnts);

            
            for (int ant = 0; ant < numAnts; ant++) {
                int startCity = ant % n; 
                antTours[ant] = constructTour(startCity);
                antTourLengths[ant] = calculateTourLength(antTours[ant]);

                
                if (antTourLengths[ant] < bestTourLength) {
                    bestTourLength = antTourLengths[ant];
                    bestTour = antTours[ant];
                }
            }

            
            evaporatePheromones();

            
            updatePheromones(antTours, antTourLengths);

            // Вывод информации об итерации
            printIterationInfo(iteration + 1);
        }

        // Вывод финального результата
        printFinalResult();
    }

    // Вывод информации об итерации
    void printIterationInfo(int iteration) {
        cout << "Итерация " << iteration << ":\n";
        cout << "Лучший маршрут: ";
        for (size_t i = 0; i < bestTour.size(); i++) {
            cout << bestTour[i];
            if (i < bestTour.size() - 1) {
                cout << " -> ";
            }
        }
        cout << "\nРасстояние: " << fixed << setprecision(2) << bestTourLength << "\n\n";
    }

    // Вывод финального результата
    void printFinalResult() {
        cout << "========================================\n";
        cout << "РЕЗУЛЬТАТ РАБОТЫ АЛГОРИТМА:\n";
        cout << "========================================\n";
        cout << "Лучший найденный маршрут:\n";
        for (size_t i = 0; i < bestTour.size(); i++) {
            cout << "Город " << bestTour[i];
            if (i < bestTour.size() - 1) {
                cout << " -> ";
                if ((i + 1) % 10 == 0) cout << "\n";
            }
        }
        cout << "\n\nОбщее расстояние: " << fixed << setprecision(2) << bestTourLength << "\n";
        cout << "Количество городов: " << n << "\n";

        // Вывод матрицы расстояний
        cout << "\nМатрица расстояний:\n";
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                cout << setw(8) << fixed << setprecision(1) << distance[i][j];
            }
            cout << "\n";
        }
    }

    
    const vector<vector<double>>& getDistanceMatrix() const {
        return distance;
    }
};

int main() {
    
    setlocale(LC_ALL, "Russian");

    int n;
    double initialPheromone, alpha, beta;
    int iterations;

    cout << "МУРАВЬИНЫЙ АЛГОРИТМ ДЛЯ ЗАДАЧИ КОММИВОЯЖЕРА\n";
    cout << "===========================================\n\n";

    
    cout << "Введите количество городов: ";
    cin >> n;

    cout << "Введите начальное значение феромонов: ";
    cin >> initialPheromone;

    cout << "Введите коэффициент alpha (влияние феромонов, обычно 1-2): ";
    cin >> alpha;

    cout << "Введите коэффициент beta (влияние эвристики, обычно 2-5): ";
    cin >> beta;

    cout << "Введите количество итераций алгоритма: ";
    cin >> iterations;

    
    if (n <= 1) {
        cout << "Ошибка: количество городов должно быть больше 1!\n";
        return 1;
    }

    if (initialPheromone <= 0 || alpha < 0 || beta < 0 || iterations <= 0) {
        cout << "Ошибка: все параметры должны быть положительными!\n";
        return 1;
    }

    
    AntColonyOptimization aco(n, initialPheromone, alpha, beta, iterations);
    aco.run();

    return 0;
}