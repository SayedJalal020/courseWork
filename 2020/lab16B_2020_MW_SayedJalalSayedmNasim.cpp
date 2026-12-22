#include <chrono>
#include<iostream>
#include <cstdlib>
#include <ctime>
using namespace std;


void fill_array_random(int array[], int size, int lbounds, int ubounds)
{
    for (int i = 0; i < size; i++)
    {
        array[i] = (rand() % (ubounds - lbounds)) + lbounds;
    }
}

void fill_array_inc(int array[], int size)
{
    for (int i = 0; i < size; i++)
    {
        array[i] = (i+1);
    }
}

void fill_array_dec(int array[], int size)
{
    int value = size;
    for (int i = 0; i < size; i++)
    {
        array[i] = value;
        value--;
    }
}


void bubble_sort(int array[], int size)
{
    for (int i = 0; i < size; i++)
    {
        for (int j = i + 1; j < size; j++)
        {
            if (array[i] > array[j])
            {
                int temp = array[i];
                array[i] = array[j];
                array[j] = temp;
            }
        }
    }
}


void insertion_sort(int array[], int size)
{
    for (int j = 1; j <size; j++)
    {
        int key = array[j];
        int k = j - 1;

        while (k >= 0 && key <= array[k])
        {
            array[k + 1] = array[k];
            k = k - 1;
        }
        array[k + 1] = key;

    }
}

void swap(int& a, int& b) {
    int temp = a;
    a = b;
    b = temp;
}


int partition(int arr[], int low, int high) {
    int pivot = arr[high];
    int i = low - 1;

    for (int j = low; j < high; ++j) {
        if (arr[j] < pivot) {
            ++i;
            swap(arr[i], arr[j]);
        }
    }
    swap(arr[i + 1], arr[high]);
    return i + 1;
}

void quickSort(int arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}






void show_array(int array[], int size)
{
    cout << "\n";
    for (int i = 0;i < size; i++)
    {
        cout << array[i] << "\t";
        if ((i + 1) % 10 == 0)
            cout << endl;
    }
}

int main()
{
    
    srand(time(NULL));
  
    int* array;
    cout << "Enter sample data size for bubble sort: ";
    int arraysize;
    cin >> arraysize;
    
    array = new int[arraysize];
    cout << "Bubble sort (Random) took ";
    fill_array_random(array, arraysize, 1000, 1000000);

    auto start = chrono::steady_clock::now();
    bubble_sort(array, arraysize);

    auto end = chrono::steady_clock::now();
    cout << chrono::duration_cast<chrono::milliseconds>(end-start).count() << endl;
    show_array(array, arraysize);
    cout << "Bubble sort (Increasing) took ";
    fill_array_inc(array, arraysize);

    start = chrono::steady_clock::now();
    bubble_sort(array, arraysize);

    end = chrono::steady_clock::now();
    cout << chrono::duration_cast<chrono::milliseconds>(end-start).count() << endl;
    show_array(array, arraysize);
    cout << "Bubble sort (Decreasing) took ";
    fill_array_dec(array, arraysize);

    start = chrono::steady_clock::now();
    bubble_sort(array, arraysize);

    end = chrono::steady_clock::now();
    cout << chrono::duration_cast<chrono::milliseconds>(end-start).count() << endl;
    show_array(array, arraysize);


    cout << "Enter sample data size for insertion sort: ";
    cin >> arraysize;
    array = new int[arraysize];
    cout << "Insertion sort (Random) took ";
    fill_array_random(array, arraysize, 1000, 1000000);

    start = chrono::steady_clock::now();
    insertion_sort(array, arraysize);
    end = chrono::steady_clock::now();
    cout << chrono::duration_cast<chrono::milliseconds>(end - start).count() << endl;
    
    show_array(array, arraysize);
    cout << "Insertion sort (Increasing) took ";
    fill_array_inc(array, arraysize);

    start = chrono::steady_clock::now();
    insertion_sort(array, arraysize);

    end = chrono::steady_clock::now();
    cout << chrono::duration_cast<chrono::milliseconds>(end - start).count() << endl;
    show_array(array, arraysize);
    cout << "Insertion sort (Decreasing) took ";
    fill_array_dec(array, arraysize);

    start = chrono::steady_clock::now();
    insertion_sort(array, arraysize);

    end = chrono::steady_clock::now();
    cout << chrono::duration_cast<chrono::milliseconds>(end - start).count() << endl;
    show_array(array, arraysize);
    
    cout << "Enter sample data size for QuickSort: ";
    cin >> arraysize;
    array = new int[arraysize];
    cout << "Quicksort sort (Random) took ";
    fill_array_random(array, arraysize, 1000, 1000000);

    
    
    start = chrono::steady_clock::now();
    quickSort(array,0, arraysize-1);
    end = chrono::steady_clock::now();
    cout << chrono::duration_cast<chrono::milliseconds>(end - start).count() << endl;
    
    show_array(array, arraysize);
    cout << "Quicksort sort (Increasing) took ";
    fill_array_inc(array, arraysize);

    start = chrono::steady_clock::now();
    quickSort(array,0, arraysize-1);
    end = chrono::steady_clock::now();
    cout << chrono::duration_cast<chrono::milliseconds>(end - start).count() << endl;
    show_array(array, arraysize);
    cout << "Quicksort sort (Decreasing) took ";
    
    fill_array_dec(array, arraysize);
    start = chrono::steady_clock::now();
    quickSort(array,0, arraysize-1);
    end = chrono::steady_clock::now();
    cout << chrono::duration_cast<chrono::milliseconds>(end - start).count() << endl;
    show_array(array, arraysize);
    
    
    
    
    return 0;
}

