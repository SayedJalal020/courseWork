#include <iostream>
using namespace std;

// print array
void printArray(int arr[], int n) {
    for (int i = 0; i < n; ++i) {
        cout << arr[i];
        if (i != n - 1) cout << " ";
    }
    cout << endl;
}

int main() {
    // prompt user for an array
    int arr[100];
    int n = 0;
    cout << "Enter numbers separated by spaces, then close the program with cntrl+d:\n";
    
    while (cin >> arr[n]) {
        n++;
    }

    cout << "Initial array: ";
    printArray(arr, n);

    int comparisons = 0;
    // insertion sort
    for (int i = 1; i < n; ++i) {
        int key = arr[i];
        int j = i - 1;

        while (j >= 0 && arr[j] > key) {
            comparisons++;
            arr[j + 1] = arr[j];
            j--;
        }

        if (j >= 0) comparisons++;
        arr[j + 1] = key;

        cout << "After inserting element " << i << ": ";
        printArray(arr, n);
    }

    cout << "Total comparisons: " << comparisons << endl;

    return 0;
}

