#include <iostream>
#include <vector>
#include <cmath>
#include <iomanip>
#include <limits>
#include <algorithm>
#include <cstdint>
#include <stdexcept>

using namespace std;

// ─────────────────────────── Структура точки ───────────────────────────
struct Point {
    double x, y;   // координаты
    int    id;     // исходный номер (1-based) для вывода
};

// Евклидово расстояние между двумя точками
inline double dist(const Point& a, const Point& b) {
    double dx = a.x - b.x, dy = a.y - b.y;
    return sqrt(dx*dx + dy*dy);
}

int main() {
    ios::sync_with_stdio(false);

    // ─────────────────── Ввод количества точек ───────────────────
    int n;
    cout << "Введите количество точек\n";
    if (!(cin >> n) || n <= 0) { cerr << "Плохое n\n"; return 1; }
    if (n > 20) {
        cerr << "n > 20: DP требует слишком много памяти (2^(n-1)*n)\n";
        return 1;
    }

    // ─────────────────── Ввод координат ───────────────────
    vector<Point> pts(n);
    cout << "Введите координаты точек\n";
    for (int i = 0; i < n; ++i) {
        cin >> pts[i].x >> pts[i].y;
        pts[i].id = i + 1;
    }

    // Вырожденный случай
    if (n == 1) { cout << "0\n1\n"; return 0; }

    // ───────── Матрица расстояний (один раз, O(n²) памяти) ─────────
    vector<vector<double>> d(n, vector<double>(n, 0.0));
    for (int i = 0; i < n; ++i)
        for (int j = i + 1; j < n; ++j) {
            double v = dist(pts[i], pts[j]);
            d[i][j] = d[j][i] = v;   // симметрия — считаем один раз
        }

    // ─────────────────── Основная DP-таблица ───────────────────
    // Маски: бит j (j = 1..n-1) — точка j посещена.
    // Бит 0 (стартовая точка) всегда установлен, поэтому маска
    // хранится как (S без бита 0) = S >> 1 ∈ [0, 2^(n-1)).
    const int M = 1 << (n - 1);
    const double INF = numeric_limits<double>::infinity();

    vector<vector<double>>   dp(M, vector<double>(n, INF));
    vector<vector<int16_t>>  parent(M, vector<int16_t>(n, -1));

    dp[0][0] = 0.0;   // mask=0 означает "только точка 0", цена 0

    // ─────────────── Перебор масок и переходов ───────────────
    for (int mask = 0; mask < M; ++mask) {
        for (int i = 0; i < n; ++i) {
            // Проверка, что точка i в множестве
            // (для i=0 бит всегда "установлен" в исходной маске)
            if (i != 0 && !(mask & (1 << (i - 1)))) continue;
            if (dp[mask][i] == INF) continue;

            // Пытаемся расширить путь точкой j ∉ S
            for (int j = 1; j < n; ++j) {
                if (mask & (1 << (j - 1))) continue;   // уже посещена
                int nmask = mask | (1 << (j - 1));
                double cand = dp[mask][i] + d[i][j];
                if (cand < dp[nmask][j]) {
                    dp[nmask][j]    = cand;
                    parent[nmask][j] = (int16_t)i;      // запоминаем предшественника
                }
            }
        }
    }

    // ─────────────── Замыкание цикла и выбор лучшего ───────────────
    int fullMask = M - 1;   // все биты установлены
    double best = INF;
    int last = -1;
    for (int i = 1; i < n; ++i) {
        if (dp[fullMask][i] == INF) continue;
        double total = dp[fullMask][i] + d[i][0];   // возврат в 0
        if (total < best) { best = total; last = i; }
    }

    if (last == -1) { cerr << "No Hamiltonian cycle\n"; return 1; }

    // ─────────────── Восстановление пути ───────────────
    vector<int> path;
    int cur = last, mask = fullMask;
    while (cur != 0) {
        path.push_back(cur);
        int prev = parent[mask][cur];
        mask ^= (1 << (cur - 1));   // удаляем cur из маски
        cur = prev;
    }
    path.push_back(0);
    reverse(path.begin(), path.end());
    path.push_back(0);   // возврат в старт

    // ─────────────── Вывод результата ───────────────
    cout << fixed << setprecision(4);
    cout << "Минимальная длина: " << best << "\n";
    cout << "Маршрут: ";
    for (size_t k = 0; k < path.size(); ++k) {
        if (k) cout << " -> ";
        cout << pts[path[k]].id;
    }
    cout << "\n";
    return 0;
}