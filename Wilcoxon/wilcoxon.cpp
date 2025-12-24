#include "wilcoxon.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

// Подключаем Boost.Math для работы с квантилями t- и нормального распределений.
// Нам нужны функции boost::math::quantile и классы распределений.
#include <boost/math/distributions/students_t.hpp>
#include <boost/math/distributions/normal.hpp>

WilcoxonResult wilcoxon_rank_sum(
    const std::vector<double>& x,
    const std::vector<double>& y,
    double alpha)
{
    using std::size_t;
    
    // Размеры выборок и общее число наблюдений.
    const size_t m = x.size();
    const size_t n = y.size();
    const size_t k = m + n;

    // Защита от пустых выборок: критерий не определён, если хотя бы одна выборка пуста
    if (m == 0 || n == 0)
        throw std::invalid_argument("Both samples must be non-empty");

    // 1. Объединённый вариационный ряд с пометкой, из какой выборки значение
    struct Item { double value; bool from_first; }; // value — само значение, from_first == true, если из x.
    std::vector<Item> all;
    all.reserve(k);
    for (double v : x) all.push_back({v, true});
    for (double v : y) all.push_back({v, false});

    // Сортируем общий вариационный ряд по значениям value по возрастанию.
    // Ранги потом будем присваивать по позиции в этом отсортированном массиве.
    std::sort(all.begin(), all.end(),
              [](const Item& a, const Item& b){ return a.value < b.value; });

    // 2. Ранги с учётом связей (средние ранги для одинаковых значений)
    //    Если несколько элементов имеют одинаковое значение, им по методике
    //    присваивается один и тот же ранг, равный среднему от рангов,
    //    которые они бы получили без связи (так называемые "average ranks").
    std::vector<double> ranks(k);
    size_t i = 0;
    while (i < k) {
        size_t j = i + 1;
        while (j < k && all[j].value == all[i].value) ++j;
        double avg_rank =
            0.5 * (static_cast<double>(i + 1) + static_cast<double>(j));
        for (size_t t = i; t < j; ++t)
            ranks[t] = avg_rank;
        i = j;
    }

    // 3. Меньшая по объёму выборка и сумма её рангов W (3.32)
    bool first_is_small = (m <= n);
    size_t m_small = first_is_small ? m : n;

    double W = 0.0; // сюда накапливаем сумму рангов меньшей выборки
    size_t count_small = 0; // считаем, сколько элементов реально попало в сумму
    // Проходим по всем элементам объединённого ряда (в порядке возрастания значений).
    for (size_t idx = 0; idx < k; ++idx) {
        bool from_first = all[idx].from_first;
        bool take = first_is_small ? from_first : !from_first;
        if (take) {
            W += ranks[idx];
            ++count_small;
        }
    }
    if (count_small != m_small)
        throw std::runtime_error("Internal error: wrong number of ranks in W");

    // 4. Приближённые статистики W1 и W1' (3.34)
    //    Эти формулы используются для больших m, n, когда применяется нормальная / t-аппроксимация.
    double md = static_cast<double>(m);
    double nd = static_cast<double>(n);

    // Математическое ожидание и дисперсия суммы рангов W при H0 (формулы под (3.34)):
    double EW   = md * (nd + md + 1.0) / 2.0;          // E(W)
    double VarW = md * nd * (md + nd + 1.0) / 12.0;    // D(W)
    double sigma = std::sqrt(VarW);
    
    // Стандартизованная статистика W1:
    double W1 = (W - EW + 0.5) / sigma;

    double f = md + nd - 2.0; // число степеней свободы
    double W1_sq = W1 * W1;
    // Вторая статистика W1' (также из (3.34)).
    double W1_prime =
        W1 * std::sqrt( (f / (f + 1.0)) *
                        ( (f + 1.0) / f + (W1_sq - 1.0) / 2.0 ) );

    // 5. Критические коэффициенты (3.35)
    boost::math::students_t t_dist(static_cast<int>(f));
    double t_quant = boost::math::quantile(t_dist, 1.0 - alpha / 2.0);

    boost::math::normal normal_dist;
    double z_quant = boost::math::quantile(normal_dist, 1.0 - alpha / 2.0);

    double A = 0.5 * (1.0 - alpha + z_quant * z_quant / (f + 1.0));
    double B = std::sqrt(
        (1.0 - alpha - z_quant * z_quant / (f + 1.0)) / (4.0 * f));

    double W_star_lower = A - t_quant * B;
    double W_star_upper = A + t_quant * B;

    double W_lower = W_star_lower * sigma + EW - 0.5;
    double W_upper = W_star_upper * sigma + EW - 0.5;

    bool accept = (W >= W_lower && W <= W_upper);

    WilcoxonResult res;
    res.W        = W;
    res.W1       = W1;
    res.W1_prime = W1_prime;
    res.W_lower  = W_lower;
    res.W_upper  = W_upper;
    res.accept_H0_two_sided = accept;
    return res;
}
