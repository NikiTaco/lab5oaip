#include <iostream>
#include <vector>
#include <cstdlib>    // rand, srand
#include <ctime>      // time
#include <string>

using namespace std;

// Преобразование строки в нижний регистр
string toLower(const string &s) {
    string r = s;
    // Проходим по всем символам строки по индексу
    for (int i = 0; i < r.size(); ++i) {
        unsigned char c = static_cast<unsigned char>(r[i]); // защита от отрицательных символов
        r[i] = static_cast<char>(tolower(c)); // преобразование к нижнему регистру
    }
    return r;
}

// Безопасный ввод числа с поддержкой exit/выход
template<typename T>
bool safeInputOrExit(T &var, const string &prompt) {
    while (true) {
        cout << prompt;
        string token;
        if (!(cin >> token)) return false;
        string low = toLower(token);
        if (low == "exit" || low == "выход") {
            cout << "\nПрограмма завершена пользователем.\n";
            exit(0);
        }
        try {
            if constexpr (is_integral<T>::value)
                var = static_cast<T>(stoll(token));
            else
                var = static_cast<T>(stold(token));
            return true;
        } catch (...) {
            cout << "Ошибка: введите число (или 'exit'/'выход' для выхода)!\n";
        }
    }
}

// Запрос «повторить?» с поддержкой разных вариантов
bool askRepeat() {
    string ans;
    while (true) {
        cout << "\nХотите выполнить ещё один расчёт? "
                "(Y/N | Yes/No | Д/Н | Да/Нет | exit): ";
        cin >> ans;
        string low = toLower(ans);
        if (low == "exit" || low == "выход") {
            cout << "\nПрограмма завершена пользователем.\n";
            exit(0);
        }
        if (low == "y" || low == "yes" || low == "д" || low == "да")
            return true;
        if (low == "n" || low == "no" || low == "н" || low == "нет")
            return false;
        cout << "Ошибка: введите Y/N, Yes/No, Д/Н или Да/Нет "
                "(или 'exit'/'выход' для завершения)!\n";
    }
}

void calculateOnce() {
    int n;
    safeInputOrExit(n, "\nВведите размер массива: ");
    if (n <= 0) {
        cout << "Размер массива должен быть положительным!\n";
        return;
    }

    vector<int> arr(n);
    int mode;
    while (true) {
        cout << "\nСпособ ввода данных:\n"
             << "1 - случайные\n"
             << "2 - с клавиатуры\n";
        safeInputOrExit(mode, "Ваш выбор: ");
        if (mode == 1 || mode == 2) break;
        cout << "Ошибка: введите только 1 или 2!\n";
    }

    if (mode == 1) {
        srand(time(0));
        cout << "\nСгенерированный массив: ";
        for (int i = 0; i < n; ++i) {
            arr[i] = rand() % 201 - 100; // от -100 до 100
            cout << arr[i] << " ";
        }
        cout << "\n";
    } else {
        cout << "\nВведите элементы массива:\n";
        for (int i = 0; i < n; ++i) {
            safeInputOrExit(arr[i], "Элемент [" + to_string(i) + "]: ");
        }
    }

    // Поиск первого и последнего отрицательного элемента
    int firstNeg = -1, lastNeg = -1;
    for (int i = 0; i < n; ++i) {
        if (arr[i] < 0) {
            if (firstNeg == -1) firstNeg = i;
            lastNeg = i;
        }
    }

    if (firstNeg == -1 || firstNeg == lastNeg) {
        cout << "\nНет подходящих элементов для произведения.\n";
        return;
    }

    // Вычисление произведения
    long long product = 1;
    for (int i = firstNeg + 1; i < lastNeg; ++i) {
        product *= arr[i];
    }

    cout << "\nПроизведение элементов между первым и последним отрицательными элементами: "
         << product << "\n";
}

int main() {
    cout << "=== Программа обработки одномерных массивов ===\n";
    do {
        calculateOnce();
    } while (askRepeat());
    cout << "Программа завершена.\n";
    return 0;
}