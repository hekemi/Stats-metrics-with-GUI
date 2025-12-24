// main.cpp
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include "wilcoxon.hpp"

int main()
{
    // Ввод: Inp/input.inp
    std::ifstream fin("Inp/wilcoxon.inp");
    if (!fin) {
        std::cerr << "Не удалось открыть файл Inp/wilcoxon.inp\n";
        return 1;
    }

    std::size_t m, n;
    double alpha;

    // Формат:
    // m n alpha
    // m чисел первой выборки
    // n чисел второй выборки
    fin >> m >> n >> alpha;

    std::vector<double> x(m), y(n);
    for (std::size_t i = 0; i < m; ++i) fin >> x[i];
    for (std::size_t i = 0; i < n; ++i) fin >> y[i];
    fin.close();

    WilcoxonResult r;
    try {
        r = wilcoxon_rank_sum(x, y, alpha);
    }
    catch (const std::exception& ex) {
        std::cerr << "Ошибка при вычислении критерия: " << ex.what() << '\n';
        return 1;
    }

    // Вывод: Out/output.out
    std::ofstream fout("Out/wilcoxon.out");
    if (!fout) {
        std::cerr << "Не удалось открыть файл Out/wilcoxon.out\n";
        return 1;
    }

    fout.setf(std::ios::fixed);
    fout.precision(4);

    fout << "Sample 1 size: " << m << "\n";
    fout << "Sample 2 size: " << n << "\n";

    std::size_t k = m + n;
    double total_ranks = (k * (k + 1)) / 2.0;
    double W_small = r.W;
    double R1, R2;
    bool first_is_small = (m <= n);
    if (first_is_small) {
        R1 = W_small;
        R2 = total_ranks - W_small;
    } else {
        R2 = W_small;
        R1 = total_ranks - W_small;
    }

    fout << "Sum of ranks for sample 1 (R1): " << R1 << "\n";
    fout << "Sum of ranks for sample 2 (R2): " << R2 << "\n";

    double U1 = R1 - m * (m + 1) / 2.0;
    double U2 = R2 - n * (n + 1) / 2.0;
    double U  = std::min(U1, U2);

    fout << "U1 statistic: " << U1 << "\n";
    fout << "U2 statistic: " << U2 << "\n";
    fout << "U-statistic (min(U1, U2)): " << U << "\n";

    fout << "W1: " << r.W1 << "\n";
    fout << "W1': " << r.W1_prime << "\n";
    fout << "Critical interval for W: [" << r.W_lower << "; " << r.W_upper << "]\n";
    fout << "Decision (two-sided, alpha = " << alpha << "): "
         << (r.accept_H0_two_sided ? "H0 is NOT rejected" : "H0 is rejected")
         << "\n";

    fout.close();
    std::cout << "Результат записан в wilcoxon.out" << std::endl;
    return 0;
}
