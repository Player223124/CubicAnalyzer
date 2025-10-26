#include <iostream>
#include <vector>
#include <utility> 
#include <fstream> 
#include <cstdlib>

using namespace std;

// Функция находит точки, при которых уравнение кубической кривой совпадает с уравнением квадрата по модулю.
vector<pair<int, int>> find_dots(int a, int b, int mod) {
    // Массивы для хранения результатов для каждого x и y
    vector<int> xs(mod);
    vector<int> ys(mod);

    // Заполнение массива xs значениями (x^3 + ax + b) % mod
    for (int x = 0; x < mod; ++x) {
        int res = (x * x * x + a * x + b) % mod;
        xs[x] = res;
    }

    // Заполнение массива ys значениями (y^2) % mod
    for (int y = 0; y < mod; ++y) {
        int res = (y * y) % mod;
        ys[y] = res;
    }

    // Массив для хранения совпадающих точек
    vector<pair<int, int>> points;

    // Проверка, какие значения в xs и ys совпадают
    for (int indx = 0; indx < mod; ++indx) {
        for (int indy = 0; indy < mod; ++indy) {
            if (xs[indx] == ys[indy]) {
                points.emplace_back(indx, indy); // Добавляем совпадающую точку
            }
        }
    }

    return points; // Возвращаем список совпадающих точек
}

// Функция для построения графика точек
void plot_points(const vector<pair<int, int>>& points, const string& filename) {
    ofstream datafile(filename);

    if (!datafile) {
        cerr << "Ошибка открытия файла!" << endl;
        return;
    }

    // Записываем точки в файл
    for (const auto& point : points) {
        datafile << point.first << " " << point.second << endl;
    }

    datafile.close();

    // Используем GNUplot для построения графика
    string gnuplot_command = "gnuplot -e \"set term png; set output 'plot.png'; "
        "plot '" + filename + "' using 1:2 with points pointtype 7;\"";

    // Выполняем команду для построения графика
    system(gnuplot_command.c_str());

    cout << "График сохранен как 'plot.png'" << endl;
}

int main() {
    setlocale(LC_ALL, "RUS");

    vector<pair<int, int>> dots = find_dots(6, 3, 11);

    for (pair <int, int> dot : dots) {
        cout << "(" << dot.first << ", " << dot.second << ")" << endl;
    }
    plot_points(dots, "points.dat");
}