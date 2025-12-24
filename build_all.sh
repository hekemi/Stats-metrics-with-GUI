#!/bin/bash
# build_all.sh - Скрипт компиляции всех статистических проектов
# Запуск: chmod +x build_all.sh && ./build_all.sh
# Требования: g++ (Debian/Ubuntu/WSL)

set -e  # Остановка при любой ошибке

echo "=== Компиляция статистических проектов ==="
echo "Дата: $(date)"
echo

# Переходим в корневую папку проектов (где лежат ANOVA, Grubbs и т.д.)
cd "$(dirname "$0")"

# 1. MLE проекты (с макросами NORMAL/WEIBULL)
echo "1. MLE:"
cd MLE
g++ -DNORMAL mle.cpp -o MLE_Normal
g++ -DWEIBULL mle.cpp -o MLE_Weibull
echo "   ✓ MLE_Normal и MLE_Weibull готовы"
cd ..

# 2. MLS проекты (с макросами NORMAL/WEIBULL)
echo "2. MLS:"
cd MLS
g++ -DNORMAL mls.cpp -o MLS_Normal
g++ -DWEIBULL mls.cpp -o MLS_Weibull
echo "   ✓ MLS_Normal и MLS_Weibull готовы"
cd ..

# 3. ANOVA
echo "3. ANOVA:"
cd ANOVA
g++ -o annova main.cpp Source.cpp
echo "   ✓ annova готов"
cd ..

# 4. Grubbs
echo "4. Grubbs:"
cd Grubbs
g++ -o grubbs main.cpp Source.cpp
echo "   ✓ grubbs готов"
cd ..

# 5. Shapiro-Wilk
echo "5. Shapiro-Wilk:"
cd ShapiroWilk
g++ -o shapirowilktest main.cpp Source.cpp
echo "   ✓ shapirowilktest готов"
cd ..

# 6. Student-Fisher
echo "6. Student-Fisher:"
cd StudentFisher
g++ -o studentfisher main.cpp Source.cpp
echo "   ✓ studentfisher готов"
cd ..

# 7. Wilcoxon
echo "7. Wilcoxon:"
cd Wilcoxon
g++ -o wilcoxon main.cpp wilcoxon.cpp
echo "   ✓ wilcoxon готов"
cd ..

echo
echo "=== ВСЕ ПРОЕКТЫ СКОМПИЛИРОВАНЫ УСПЕШНО ==="
echo "Бинарники:"
echo "- MLE: ./MLE/{MLE_Normal,MLE_Weibull}"
echo "- MLS: ./MLS/{MLS_Normal,MLS_Weibull}"
echo "- ANOVA: ./ANOVA/annova"
echo "- Grubbs: ./Grubbs/grubbs"
echo "- ShapiroWilk: ./ShapiroWilk/shapirowilktest"
echo "- StudentFisher: ./StudentFisher/studentfisher"
echo "- Wilcoxon: ./Wilcoxon/wilcoxon"
