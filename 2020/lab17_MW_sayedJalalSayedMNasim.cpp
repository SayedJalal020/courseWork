#include <iostream>
#include <cstdlib>
#include <ctime>
#include <iomanip>

using namespace std;

void show_array(int data[], int count)
{
    for (int i = 0; i < count; i++)
    {
        cout << setw(4) << data[i];
    }
    cout << endl;
}

void heapify(int data[], int count)
{
    int parent;
    int left;
    int right;
    int temp;
    for (int i = 1; i < count; i++)
    {
        parent = (i - 1) / 2;
        left = (parent * 2) + 1;
        right = (parent * 2) + 2;
        if (data[i] > data[parent])
        {
            temp = data[i];
            data[i] = data[parent];
            data[parent] = temp;
        }
    }
}

bool is_max_heap(int data[], int count)
{
    int parent;
    int left;
    int right;
    for (int i = 1; i < count; i++)
    {
        parent = (i - 1) / 2;
        left = (parent * 2) + 1;
        right = (parent * 2) + 2;
        if (data[i] > data[parent])
        {
            return false;
        }
    }
    return true;
}

int main()
{
    int data[1000];
    int count = 0;
    int value;
    srand(time(NULL));
    cout << "Enter a value or -9 to quit: ";
    cin >> value;
    while (value != -9)
    {
        data[count] = value;
        count++;
        heapify(data, count);
        show_array(data, count);
        if (is_max_heap(data, count))
        {
            cout << "Array is a verified max-heap" << endl;
        }
        else
        {
            cout << "Array is not a max-heap" << endl;
        }
        cout << "Enter a value or -9 to quit: ";
        cin >> value;
    }
    return 0;
}


