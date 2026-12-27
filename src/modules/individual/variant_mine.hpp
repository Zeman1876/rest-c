#pragma once

#include <vector>
#include <string>
#include <algorithm>
#include <sstream>

namespace TaskVariant {

struct Input {
    std::vector<double> array;
    std::string order = "asc";
};

struct Output {
    std::vector<double> sorted_array;
    long long comparisons = 0;
    long long swaps = 0;
};

// 1. parse — разбор JSON-тела
inline Input parse(const std::string& body) {
    Input in;

    // извлекаем "order"
    auto po = body.find("\"order\"");
    if (po != std::string::npos) {
        auto q1 = body.find('"', body.find(':', po));
        auto q2 = body.find('"', q1 + 1);
        if (q1 != std::string::npos && q2 != std::string::npos)
            in.order = body.substr(q1 + 1, q2 - q1 - 1);
    }

    // извлекаем "array"
    auto pa = body.find("\"array\"");
    if (pa != std::string::npos) {
        auto lb = body.find('[', pa);
        auto rb = body.find(']', lb);
        if (lb != std::string::npos && rb != std::string::npos) {
            std::string inner = body.substr(lb + 1, rb - lb - 1);
            std::stringstream ss(inner);
            std::string token;
            while (std::getline(ss, token, ',')) {
                try { in.array.push_back(std::stod(token)); }
                catch (...) {}
            }
        }
    }
    return in;
}

// 2. validate — возвращает пустую строку, если ок, иначе текст ошибки
inline std::string validate(const Input& in) {
    if (in.array.empty())
        return "Массив не должен быть пустым";
    if (in.array.size() > 1000)
        return "Длина массива не должна превышать 1000 элементов";
    if (in.order != "asc" && in.order != "desc")
        return "Параметр order должен быть 'asc' или 'desc'";
    return "";
}

// сортировка пузырьком
inline void bubble_sort(std::vector<double>& arr, bool ascending,
                        long long& comparisons, long long& swaps) {
    const int n = static_cast<int>(arr.size());
    comparisons = 0;
    swaps = 0;
    for (int i = 0; i < n - 1; ++i) {
        for (int j = 0; j < n - 1 - i; ++j) {
            ++comparisons;
            bool need = ascending ? (arr[j] > arr[j + 1]) : (arr[j] < arr[j + 1]);
            if (need) {
                std::swap(arr[j], arr[j + 1]);
                ++swaps;
            }
        }
    }
}

// 3. calculate — сортировка
inline Output calculate(const Input& in) {
    Output out;
    out.sorted_array = in.array;
    bubble_sort(out.sorted_array, in.order == "asc",
                out.comparisons, out.swaps);
    return out;
}

// 4. to_json — формирование JSON-ответа
inline std::string to_json(const Output& out) {
    std::ostringstream os;
    os << "{\"sorted_array\":[";
    for (size_t i = 0; i < out.sorted_array.size(); ++i) {
        if (i) os << ",";
        os << out.sorted_array[i];
    }
    os << "],\"comparisons\":" << out.comparisons
       << ",\"swaps\":" << out.swaps << "}";
    return os.str();
}

} // namespace TaskVariant