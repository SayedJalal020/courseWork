#include <iostream>
#include <fstream>
#include <string>
#include <vector>

using namespace std;

int calc_hash(const string& word) 
{
    int Sum = 0;
    for (char ch : word)
    {
        Sum += (tolower(ch) - 'a' + 1);
    }
    return Sum;
}

int main() {
  
    ifstream inputFile("enable1.txt");
    
    if (!inputFile.is_open()) {
        cerr << "Error opening file." << endl;
        return 1;
    }


    int collisions[320] = {0};

    string word;
    while (inputFile >> word) {
        int hash_value = calc_hash(word);
        collisions[hash_value]++;
    }

    cout << "Collision Table:" << endl;
    for (int i = 1; i <= 319; ++i) {
        cout << "Hash " << i << ": " << collisions[i] << " collisions" << endl;
    }

    int maxCollisions = 0;
    int maxCollisionsIndex = 0;

    for (int i = 1; i <= 319; ++i) {
        if (collisions[i] > maxCollisions) {
            maxCollisions = collisions[i];
            maxCollisionsIndex = i;
        }
    }
    
    cout << "\nHash value with most collisions: " << maxCollisionsIndex << endl;
    cout << "Largest number of collisions: " << maxCollisions << endl;

    inputFile.close();

    return 0;
}

