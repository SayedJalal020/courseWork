#include <iostream>
#include <chrono>
using namespace std;
using namespace std::chrono;

double fib_rec(int n) {
    if (n <= 1) return n;
    return fib_rec(n - 1) + fib_rec(n - 2);
}

double fib_it(int n) {
    if (n == 0) return 0;
    if (n == 1) return 1;
    double f[1000];
    f[0] = 0;
    f[1] = 1;
    for (int i = 2; i <= n; i++) {
        f[i] = f[i - 1] + f[i - 2];
    }
    return f[n];
}

int main() {
    int n;
    cout << "Enter a number: ";
    cin >> n;

    auto t1 = high_resolution_clock::now();
    double r1 = fib_rec(n);
    auto t2 = high_resolution_clock::now();
    auto d1 = duration_cast<microseconds>(t2 - t1);

    cout << "\nRecursive:" << endl;
    cout << "F(" << n << ") = " << r1 << endl;
    cout << "Time: " << d1.count() << " microseconds" << endl;

    auto t3 = high_resolution_clock::now();
    double r2 = fib_it(n);
    auto t4 = high_resolution_clock::now();
    auto d2 = duration_cast<microseconds>(t4 - t3);

    cout << "\nIterative:" << endl;
    cout << "F(" << n << ") = " << r2 << endl;
    cout << "Time: " << d2.count() << " microseconds" << endl;

    return 0;
}

