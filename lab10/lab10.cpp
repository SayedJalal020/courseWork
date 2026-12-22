#include <iostream>
#include <cstring>
using namespace std;

#define ALPH 256
#define MAX_MATCHES 100

void buildShift(const char* pat, int shift[]) {
    int m = strlen(pat);
    for (int i = 0; i < ALPH; ++i) shift[i] = m;
    for (int i = 0; i < m - 1; ++i) shift[(unsigned char)pat[i]] = m - 1 - i;
}

int horspool(const char* text, const char* pat, int pos[], long long& comps) {
    comps = 0;
    int n = strlen(text), m = strlen(pat);
    if (m == 0 || n < m) return 0;
    int shift[ALPH];
    buildShift(pat, shift);
    int count = 0, i = m - 1;
    while (i < n) {
        int k = 0;
        while (k < m && ++comps && pat[m - 1 - k] == text[i - k]) ++k;
        if (k == m) {
            if (count < MAX_MATCHES) pos[count] = i - m + 1;
            ++count;
            i += shift[(unsigned char)text[i]];
        } else i += shift[(unsigned char)text[i]];
    }
    return (count > MAX_MATCHES) ? MAX_MATCHES : count;
}

int main() {
    char text[1000], pattern[100];
    int positions[MAX_MATCHES];
    long long comps = 0;

    cout << "Enter text: ";
    cin.getline(text, 1000);
    cout << "Enter pattern: ";
    cin.getline(pattern, 100);

    int matches = horspool(text, pattern, positions, comps);

    cout << "Matches: " << matches << "\n";
    if (matches > 0) {
        cout << "Locations: ";
        for (int i = 0; i < matches; ++i) {
            if (i) cout << ", ";
            cout << positions[i];
        }
        cout << "\n";
    }
    cout << "Comparisons: " << comps << "\n";
    return 0;
}

