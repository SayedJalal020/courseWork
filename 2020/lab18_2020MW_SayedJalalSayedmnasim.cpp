#include <iostream>
#include <string>
#include <algorithm>
using namespace std;


int find_item_linear(string items[], string item, int size) {
    for (int i = 0; i < size; ++i) {
        if (items[i] == item) {
            return i;
        }
    }
    return -1;
}


void sort(string items[], int size)
{
    sort(items, items + size);
}


int find_item_binary(string items[], string item, int size)
{
    int left = 0, right = size - 1;
    while (left <= right) {
        int mid = left + (right - left) / 2;

        if (items[mid] == item) {
            return mid;
        }
        if (items[mid] < item) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }
    return -1;
}


int find_matches(string items[], string pattern, int size, string matches[])
{
    int count = 0;
    for (int i = 0; i < size; ++i) {
        if (items[i].find(pattern) != string::npos) {
            matches[count++] = items[i];
        }
    }
    return count;
}

int main()
{
    string text[25] = {"winter", "radius", "arthritis", "sponge", "rotation", "brandy", "radium", "crank", "ginger", "ankle", "cooler", "cranium", "potato", "receipt", "keratin", "stool", "termite", "dynamite", "singing", "banker", "thrifty", "longer", "tattoo", "rations", "being"};
    int size = 25;

    int choice;
    string word, pattern;
    string matches[25];
    
    while (true) 
    {
        cout << "\nMenu:\n";
        cout << "1) Search for a word using linear search\n";
        cout << "2) Search for a word using binary search\n";
        cout << "3) Search for a partial string\n";
        cout << "4) Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;
        
        if (choice == 4)
        break;
        
        switch (choice)
        {
            case 1:
                cout << "Enter the word to search (linear): ";
                cin >> word;
                {
                    int index = find_item_linear(text, word, size);
                    if (index != -1) {
                        cout << "Word found " << text[index] << endl;
                    } else {
                        cout << "Word not found\n";
                    }
                }
                break;

            case 2:
                cout << "Sorting the array for binary search...\n";
                sort(text, size);
                cout << "Array sorted.\n";
                cout << "Enter the word to search (binary): ";
                cin >> word;
                {
                    int index = find_item_binary(text, word, size);
                    if (index != -1) {
                        cout << "Word found " << text[index] << endl;
                    } 
                    else
                    {
                        cout << "Word not found\n";
                    }
                }
                break;

            case 3:
                cout << "Enter the partial string to search: ";
                cin >> pattern;
                {
                    int match_count = find_matches(text, pattern, size, matches);
                    cout << "Found " << match_count << " matches:\n";
                    for (int i = 0; i < match_count; ++i) 
                    {
                        cout << matches[i] << endl;
                    }
                }
                break;

            default:
                cout << "Invalid choice. Please put numbers 1-4\n";
                break;
        }
    }
    
    return 0;
}

