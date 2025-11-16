#include <iostream>
#include <iomanip>
#include <cmath>
using namespace std;

// --- Глобальні змінні ---
double x;    // аргумент
double eps;  // точність
int n;       // номер члена ряду

// --- Обчислення першого члена ряду ---
double FirstTerm() {
    n = 0;
    return -1.0 / x;   // a0 = -1/x
}

// --- Обчислення наступного члена за рекурентною формулою ---
double NextTerm(double prev) {
    n++;
    double k = 2 * n + 1;
    return -prev * (k - 2) / k / (x * x);
}

// --- Обчислення суми ряду Тейлора ---
double SeriesSum(int& termsUsed) {
    double t = FirstTerm();  // перший член
    double sum = t;          // початкова сума
    termsUsed = 1;           // рахуємо перший член

    // додаємо поки модуль члена > eps
    while (fabs(t) > eps) {
        t = NextTerm(t);
        sum += t;
        termsUsed++;
    }

    return sum;
}

// --- Головна програма ---
int main() {
    double x_start, x_end, dx;

    cout << "Enter x_start: ";
    cin >> x_start;
    cout << "Enter x_end: ";
    cin >> x_end;
    cout << "Enter dx: ";
    cin >> dx;
    cout << "Enter eps: ";
    cin >> eps;

    cout << "\n====================================================================\n";
    cout << setw(12) << "x"
        << setw(20) << "atan(x)"
        << setw(20) << "Series Sum"
        << setw(15) << "Terms" << endl;
    cout << "====================================================================\n";

    // цикл по всьому діапазону
    for (x = x_start; x <= x_end; x += dx) {

        int termsUsed = 0;          // кількість членів
        double sum = SeriesSum(termsUsed);  // обчислення суми ряду
        double realVal = atan(x);          // реальне значення arctan(x)

        // виведення результату в таблицю
        cout << setw(12) << x
            << setw(20) << realVal
            << setw(20) << sum
            << setw(15) << termsUsed << endl;
    }

    cout << "\nCalculation completed successfully.\n";

    return 0;
}
