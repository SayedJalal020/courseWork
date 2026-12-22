#include <iostream>
using namespace std;

int main() {
    cout<<"Number should be written as decimal format\n";
    cout<<"Enter a a number: ";
    double z;
    cin >> z;
    int n = z*100;


    int coins[] = {25, 10, 5, 1};
    int count[4] = {0, 0, 0, 0};

    for (int i = 0; i < 4; i++) {
        count[i] = n / coins[i];
        n = n % coins[i];
    }

    cout << "Quarters: " << count[0] << "\n";
    cout << "Dimes: " << count[1] << "\n";
    cout << "Nickels: " << count[2] << "\n";
    cout << "Pennies: " << count[3] << "\n";
    cout << "Total coins: " 
         << count[0] + count[1] + count[2] + count[3] << "\n";

    return 0;
}

