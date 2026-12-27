// variant_tests.hpp
// Блок из 20 автотестов для модуля сортировки методом последовательного обмена

#pragma once

#include "src/modules/individual/variant_mine.hpp"
#include <vector>
#include <string>

// Структура результата одного теста
struct TestResult {
    bool passed;        // прошёл ли тест
    std::string name;   // название теста
};

// Вспомогательная функция сравнения двух массивов
inline bool arrays_equal(const std::vector<double>& a, const std::vector<double>& b) {
    if (a.size() != b.size()) return false;
    for (size_t i = 0; i < a.size(); ++i) {
        if (std::fabs(a[i] - b[i]) > 1e-9) return false;
    }
    return true;
}

// Запуск всех 20 тестов. Возвращает количество пройденных тестов.
inline int run_variant_tests(std::vector<TestResult>& results) {
    int passed = 0;

    // Тест 1: пустой массив — валидация должна вернуть false
    {
        TaskVariant::Input in{{}, "asc"};
        std::string err;
        bool ok = TaskVariant::validate(in, err);
        results.push_back({!ok, "1. Пустой массив"});
        if (!ok) ++passed;
    }
    // Тест 2: массив из одного элемента — сортировка не меняет, счётчики 0
    {
        TaskVariant::Input in{{42}, "asc"};
        TaskVariant::Output out = TaskVariant::calculate(in);
        results.push_back({out.sorted_array == std::vector<double>{42} &&
                           out.comparisons == 0 && out.swaps == 0,
                           "2. Один элемент"});
        if (results.back().passed) ++passed;
    }
    // Тест 3: уже отсортированный массив — swaps = 0
    {
        TaskVariant::Input in{{1,2,3,4,5}, "asc"};
        TaskVariant::Output out = TaskVariant::calculate(in);
        results.push_back({out.sorted_array == std::vector<double>{1,2,3,4,5} &&
                           out.swaps == 0, "3. Уже отсортирован"});
        if (results.back().passed) ++passed;
    }
    // Тест 4: обратный порядок — 10 обменов для 5 элементов
    {
        TaskVariant::Input in{{5,4,3,2,1}, "asc"};
        TaskVariant::Output out = TaskVariant::calculate(in);
        results.push_back({out.sorted_array == std::vector<double>{1,2,3,4,5} &&
                           out.comparisons == 10 && out.swaps == 10,
                           "4. Обратный порядок"});
        if (results.back().passed) ++passed;
    }
    // Тест 5: дубликаты
    {
        TaskVariant::Input in{{7,7,7,7}, "asc"};
        TaskVariant::Output out = TaskVariant::calculate(in);
        results.push_back({out.sorted_array == std::vector<double>{7,7,7,7} &&
                           out.swaps == 0, "5. Дубликаты"});
        if (results.back().passed) ++passed;
    }
    // Тест 6: отрицательные и дробные числа
    {
        TaskVariant::Input in{{-3.5, 0.0, 2.1, -1.2}, "asc"};
        TaskVariant::Output out = TaskVariant::calculate(in);
        results.push_back({arrays_equal(out.sorted_array, {-3.5,-1.2,0.0,2.1}),
                           "6. Отрицательные и дробные"});
        if (results.back().passed) ++passed;
    }
    // Тест 7: сортировка по убыванию
    {
        TaskVariant::Input in{{5,3,8,1}, "desc"};
        TaskVariant::Output out = TaskVariant::calculate(in);
        results.push_back({out.sorted_array == std::vector<double>{8,5,3,1},
                           "7. По убыванию"});
        if (results.back().passed) ++passed;
    }
    // Тест 8: контрольный пример [5,3,8,1,9,2] — 15 сравнений, 8 обменов
    {
        TaskVariant::Input in{{5,3,8,1,9,2}, "asc"};
        TaskVariant::Output out = TaskVariant::calculate(in);
        results.push_back({out.sorted_array == std::vector<double>{1,2,3,5,8,9} &&
                           out.comparisons == 15 && out.swaps == 8,
                           "8. Контрольный пример"});
        if (results.back().passed) ++passed;
    }
    // Тест 9: неверный order — валидация false
    {
        TaskVariant::Input in{{1,2,3}, "up"};
        std::string err;
        bool ok = TaskVariant::validate(in, err);
        results.push_back({!ok, "9. Неверный order"});
        if (!ok) ++passed;
    }
    // Тест 10: длина 1001 — валидация false
    {
        TaskVariant::Input in;
        in.array.resize(1001, 1.0);
        in.order = "asc";
        std::string err;
        bool ok = TaskVariant::validate(in, err);
        results.push_back({!ok, "10. Длина 1001"});
        if (!ok) ++passed;
    }
    // Тест 11: длина 1000 — валидация true
    {
        TaskVariant::Input in;
        in.array.resize(1000, 1.0);
        in.order = "asc";
        std::string err;
        bool ok = TaskVariant::validate(in, err);
        results.push_back({ok, "11. Длина 1000"});
        if (ok) ++passed;
    }
    // Тест 12: два элемента [2,1] — 1 сравнение, 1 обмен
    {
        TaskVariant::Input in{{2,1}, "asc"};
        TaskVariant::Output out = TaskVariant::calculate(in);
        results.push_back({out.sorted_array == std::vector<double>{1,2} &&
                           out.comparisons == 1 && out.swaps == 1,
                           "12. Два элемента"});
        if (results.back().passed) ++passed;
    }
    // Тест 13: два элемента уже по порядку [1,2] — 1 сравнение, 0 обменов
    {
        TaskVariant::Input in{{1,2}, "asc"};
        TaskVariant::Output out = TaskVariant::calculate(in);
        results.push_back({out.sorted_array == std::vector<double>{1,2} &&
                           out.comparisons == 1 && out.swaps == 0,
                           "13. Два по порядку"});
        if (results.back().passed) ++passed;
    }
    // Тест 14: массив из 3 элементов [3,2,1] — 3 сравнения, 3 обмена
    {
        TaskVariant::Input in{{3,2,1}, "asc"};
        TaskVariant::Output out = TaskVariant::calculate(in);
        results.push_back({out.sorted_array == std::vector<double>{1,2,3} &&
                           out.comparisons == 3 && out.swaps == 3,
                           "14. Три элемента"});
        if (results.back().passed) ++passed;
    }
    // Тест 15: сортировка по убыванию с дубликатами
    {
        TaskVariant::Input in{{3,1,2,1}, "desc"};
        TaskVariant::Output out = TaskVariant::calculate(in);
        results.push_back({out.sorted_array == std::vector<double>{3,2,1,1},
                           "15. Убывание с дубликатами"});
        if (results.back().passed) ++passed;
    }
    // Тест 16: пустой order — валидация false
    {
        TaskVariant::Input in{{1,2,3}, ""};
        std::string err;
        bool ok = TaskVariant::validate(in, err);
        results.push_back({!ok, "16. Пустой order"});
        if (!ok) ++passed;
    }
    // Тест 17: отрицательные числа по убыванию
    {
        TaskVariant::Input in{{-1,-5,-3}, "desc"};
        TaskVariant::Output out = TaskVariant::calculate(in);
        results.push_back({out.sorted_array == std::vector<double>{-1,-3,-5},
                           "17. Отрицательные по убыванию"});
        if (results.back().passed) ++passed;
    }
    // Тест 18: одинаковые элементы по убыванию — swaps = 0
    {
        TaskVariant::Input in{{5,5,5}, "desc"};
        TaskVariant::Output out = TaskVariant::calculate(in);
        results.push_back({out.sorted_array == std::vector<double>{5,5,5} &&
                           out.swaps == 0, "18. Одинаковые по убыванию"});
        if (results.back().passed) ++passed;
    }
    // Тест 19: длина 4, [4,1,3,2] — проверка результата
    {
        TaskVariant::Input in{{4,1,3,2}, "asc"};
        TaskVariant::Output out = TaskVariant::calculate(in);
        results.push_back({out.sorted_array == std::vector<double>{1,2,3,4},
                           "19. Четыре элемента"});
        if (results.back().passed) ++passed;
    }
    // Тест 20: массив с очень большими числами
    {
        TaskVariant::Input in{{1e9, -1e9, 0}, "asc"};
        TaskVariant::Output out = TaskVariant::calculate(in);
        results.push_back({out.sorted_array == std::vector<double>{-1e9,0,1e9},
                           "20. Большие числа"});
        if (results.back().passed) ++passed;
    }

    return passed; // возвращаем количество пройденных тестов
}