// variant_tests.hpp
// Блок из 20 автотестов для модуля сортировки методом последовательного обмена

#pragma once

#include "variant_mine.hpp"   // подключаем модуль варианта (относительный путь)
#include <vector>
#include <string>
#include <cmath>
#include <sstream>

// Вспомогательная функция сравнения двух массивов
inline bool arrays_equal(const std::vector<double>& a, const std::vector<double>& b) {
    if (a.size() != b.size()) return false;
    for (size_t i = 0; i < a.size(); ++i) {
        if (std::fabs(a[i] - b[i]) > 1e-9) return false;
    }
    return true;
}

// Вспомогательная функция: валидация через validate, которая возвращает строку ошибки
inline bool is_valid(const TaskVariant::Input& in) {
    return TaskVariant::validate(in).empty();
}

// Запуск всех 20 тестов. Возвращает количество пройденных.
inline int run_variant_tests() {
    int passed = 0;

    // 1. Пустой массив — валидация должна вернуть ошибку
    {
        TaskVariant::Input in{{}, "asc"};
        if (!is_valid(in)) ++passed;
    }
    // 2. Один элемент — сортировка не меняет, счётчики 0
    {
        TaskVariant::Input in{{42}, "asc"};
        TaskVariant::Output out = TaskVariant::calculate(in);
        if (arrays_equal(out.sorted_array, {42}) &&
            out.comparisons == 0 && out.swaps == 0) ++passed;
    }
    // 3. Уже отсортированный массив — swaps = 0
    {
        TaskVariant::Input in{{1,2,3,4,5}, "asc"};
        TaskVariant::Output out = TaskVariant::calculate(in);
        if (arrays_equal(out.sorted_array, {1,2,3,4,5}) &&
            out.swaps == 0) ++passed;
    }
    // 4. Обратный порядок — 10 сравнений, 10 обменов
    {
        TaskVariant::Input in{{5,4,3,2,1}, "asc"};
        TaskVariant::Output out = TaskVariant::calculate(in);
        if (arrays_equal(out.sorted_array, {1,2,3,4,5}) &&
            out.comparisons == 10 && out.swaps == 10) ++passed;
    }
    // 5. Дубликаты
    {
        TaskVariant::Input in{{7,7,7,7}, "asc"};
        TaskVariant::Output out = TaskVariant::calculate(in);
        if (arrays_equal(out.sorted_array, {7,7,7,7}) && out.swaps == 0) ++passed;
    }
    // 6. Отрицательные и дробные числа
    {
        TaskVariant::Input in{{-3.5, 0.0, 2.1, -1.2}, "asc"};
        TaskVariant::Output out = TaskVariant::calculate(in);
        if (arrays_equal(out.sorted_array, {-3.5,-1.2,0.0,2.1})) ++passed;
    }
    // 7. Сортировка по убыванию
    {
        TaskVariant::Input in{{5,3,8,1}, "desc"};
        TaskVariant::Output out = TaskVariant::calculate(in);
        if (arrays_equal(out.sorted_array, {8,5,3,1})) ++passed;
    }
    // 8. Контрольный пример [5,3,8,1,9,2] — 15 сравнений, 8 обменов
    {
        TaskVariant::Input in{{5,3,8,1,9,2}, "asc"};
        TaskVariant::Output out = TaskVariant::calculate(in);
        if (arrays_equal(out.sorted_array, {1,2,3,5,8,9}) &&
            out.comparisons == 15 && out.swaps == 8) ++passed;
    }
    // 9. Неверный order
    {
        TaskVariant::Input in{{1,2,3}, "up"};
        if (!is_valid(in)) ++passed;
    }
    // 10. Длина 1001 — валидация false
    {
        TaskVariant::Input in;
        in.array.resize(1001, 1.0);
        in.order = "asc";
        if (!is_valid(in)) ++passed;
    }
    // 11. Длина 1000 — валидация true
    {
        TaskVariant::Input in;
        in.array.resize(1000, 1.0);
        in.order = "asc";
        if (is_valid(in)) ++passed;
    }
    // 12. Два элемента [2,1]
    {
        TaskVariant::Input in{{2,1}, "asc"};
        TaskVariant::Output out = TaskVariant::calculate(in);
        if (arrays_equal(out.sorted_array, {1,2}) &&
            out.comparisons == 1 && out.swaps == 1) ++passed;
    }
    // 13. Два элемента [1,2]
    {
        TaskVariant::Input in{{1,2}, "asc"};
        TaskVariant::Output out = TaskVariant::calculate(in);
        if (arrays_equal(out.sorted_array, {1,2}) &&
            out.comparisons == 1 && out.swaps == 0) ++passed;
    }
    // 14. Три элемента [3,2,1]
    {
        TaskVariant::Input in{{3,2,1}, "asc"};
        TaskVariant::Output out = TaskVariant::calculate(in);
        if (arrays_equal(out.sorted_array, {1,2,3}) &&
            out.comparisons == 3 && out.swaps == 3) ++passed;
    }
    // 15. Убывание с дубликатами
    {
        TaskVariant::Input in{{3,1,2,1}, "desc"};
        TaskVariant::Output out = TaskVariant::calculate(in);
        if (arrays_equal(out.sorted_array, {3,2,1,1})) ++passed;
    }
    // 16. Пустой order
    {
        TaskVariant::Input in{{1,2,3}, ""};
        if (!is_valid(in)) ++passed;
    }
    // 17. Отрицательные по убыванию
    {
        TaskVariant::Input in{{-1,-5,-3}, "desc"};
        TaskVariant::Output out = TaskVariant::calculate(in);
        if (arrays_equal(out.sorted_array, {-1,-3,-5})) ++passed;
    }
    // 18. Одинаковые по убыванию
    {
        TaskVariant::Input in{{5,5,5}, "desc"};
        TaskVariant::Output out = TaskVariant::calculate(in);
        if (arrays_equal(out.sorted_array, {5,5,5}) && out.swaps == 0) ++passed;
    }
    // 19. Четыре элемента
    {
        TaskVariant::Input in{{4,1,3,2}, "asc"};
        TaskVariant::Output out = TaskVariant::calculate(in);
        if (arrays_equal(out.sorted_array, {1,2,3,4})) ++passed;
    }
    // 20. Большие числа
    {
        TaskVariant::Input in{{1e9, -1e9, 0}, "asc"};
        TaskVariant::Output out = TaskVariant::calculate(in);
        if (arrays_equal(out.sorted_array, {-1e9, 0, 1e9})) ++passed;
    }

    return passed; // количество пройденных тестов
}