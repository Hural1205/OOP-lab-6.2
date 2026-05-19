// Lab_6_Variant3.cpp — демонстрація арифметичних операцій та порівнянь
#include "Array.h"
#include <iostream>
#include <time.h>
#include <stdexcept>
#include <exception>
#include "Windows.h"
using namespace std;

int main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    srand((unsigned)time(NULL));

    int n;
    cout << "Введіть розмір масиву n = ";
    cin >> n;

    // ── Ініціалізація двох масивів випадковими числами ──────────────────────
    Array a(n), b(n);

    cout << "\nЗаповнення масивів випадковими числами [1..9]...\n";
    for (int i = 0; i < n; ++i)
    {
        a[i] = 1 + rand() % 9;   // ненульові, щоб ділення було коректним
        b[i] = 1 + rand() % 9;
    }

    cout << "a = " << a;
    cout << "b = " << b;

    // ── Арифметичні операції між масивами ───────────────────────────────────
    cout << "--- Операції між масивами ---\n";

    Array sum = a + b;
    cout << "a + b = " << sum;

    Array diff = a - b;
    cout << "a - b = " << diff;

    Array prod = a * b;
    cout << "a * b = " << prod;

    try {
        Array quot = a / b;
        cout << "a / b = " << quot;
    }
    catch (const invalid_argument& e) {
        cout << "Помилкаділення: " << e.what() << endl;
    }

    // ── Арифметичні операції з скаляром ─────────────────────────────────────
    cout << "--- Операції з скаляром (scalar = 3) ---\n";
    int scalar = 3;

    cout << "a + 3 = " << (a + scalar);
    cout << "a - 3 = " << (a - scalar);
    cout << "a * 3 = " << (a * scalar);
    cout << "a / 3 = " << (a / scalar);

    // ── Унарний мінус ────────────────────────────────────────────────────────
    cout << "--- Унарний мінус ---\n";
    cout << "-a    = " << (-a);

    // ── Складені оператори ───────────────────────────────────────────────────
    cout << "--- Складені оператори присвоєння ---\n";
    Array c(a);        // копія a
    c += b;
    cout << "a += b  => " << c;

    c = a;
    c -= b;
    cout << "a -= b  => " << c;

    c = a;
    c *= b;
    cout << "a *= b  => " << c;

    c = a;
    c += 10;
    cout << "a += 10 => " << c;

    c = a;
    c *= 2;
    cout << "a *= 2  => " << c;

    // ── Порівняння ───────────────────────────────────────────────────────────
    cout << "--- Порівняння ---\n";

    Array d(a);   // d — точна копія a

    cout << "a == a (копія): " << (a == d ? "true" : "false") << endl;
    cout << "a != b:         " << (a != b ? "true" : "false") << endl;

    // Масиви різного розміру — завжди нерівні
    Array e(n + 1);
    cout << "a == e (різний розмір): " << (a == e ? "true" : "false") << endl;

    cin.get();
    cin.get();
    return 0;
}