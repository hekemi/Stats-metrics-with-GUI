// wilcoxon.hpp
#pragma once

#include <vector>

struct WilcoxonResult
{
    double W;        // сумма рангов меньшей выборки (3.32)
    double W1;       // статистика W1 (3.34)
    double W1_prime; // статистика W1' (3.34)
    double W_lower;  // нижняя граница критической области (3.35)
    double W_upper;  // верхняя граница критической области (3.35)
    bool   accept_H0_two_sided; // true -> H0 не отвергается
};

// Критерий Уилкоксона–Манна–Уитни для двух независимых выборок
WilcoxonResult wilcoxon_rank_sum(
    const std::vector<double>& x, // выборка X
    const std::vector<double>& y, // выборка Y
    double alpha = 0.05           // уровень значимости
);
