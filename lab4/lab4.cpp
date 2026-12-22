#include <iostream>
#include <cstring>
using namespace std;

int main() {
    char str[100];
    char pat[50];

    cout << "Enter the pattern: ";
    cin >> pat;

    cout << "Enter the text: ";
    cin >> str;

    int n = strlen(str);
    int m = strlen(pat);
    int checks = 0;

    for (int i = 0; i <= n - m; i++) {
        bool same = true;
        for (int j = 0; j < m; j++) {
            checks++;
            if (str[i + j] != pat[j]) {
                same = false;
                break;
            }
        }
        if (same) {
            cout << "Pattern found at index " << i << endl;
        }
    }

    cout << "\nTotal checks: " << checks << endl;
    return 0;
}

