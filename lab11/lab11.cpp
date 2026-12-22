#include <iostream>
#include <vector>
using namespace std;

const int M = 21;

struct LinearHash {
    int t[M];
    LinearHash() { for(int i=0;i<M;i++) t[i]=-1; }
    void insertKey(int k){
        int i = k % M, s = i;
        while(t[i] != -1){
            i = (i+1) % M;
            if(i == s) return;
        }
        t[i] = k;
    }
    pair<bool,int> searchKey(int k){
        int i = k % M, s = i, c = 0;
        while(t[i] != -1){
            c++;
            if(t[i] == k) return {true,c};
            i = (i+1) % M;
            if(i == s) break;
        }
        return {false,c};
    }
};

struct ChainHash {
    vector<int> b[M];
    void insertKey(int k){
        b[k%M].push_back(k);
    }
    pair<bool,int> searchKey(int k){
        int c = 0;
        for(int x: b[k%M]){
            c++;
            if(x == k) return {true,c};
        }
        return {false,c};
    }
};

void runCase(string name, vector<int> keys){
    cout << "\n" << name << "\n";
    vector<int> q = {27,40,85};

    LinearHash L;
    for(int k: keys) L.insertKey(k);
    cout << "\nLinear Table:\n";
    for(int i=0;i<M;i++) cout << i << ": " << L.t[i] << "\n";
    cout << "\nSearch (linear):\n";
    for(int x: q){
        auto r = L.searchKey(x);
        cout << x << " " << r.first << " " << r.second << "\n";
    }

    ChainHash C;
    for(int k: keys) C.insertKey(k);
    cout << "\nChained Table:\n";
    for(int i=0;i<M;i++){
        cout << i << ": ";
        for(int x: C.b[i]) cout << x << " ";
        cout << "\n";
    }
    cout << "\nSearch (chaining):\n";
    for(int x: q){
        auto r = C.searchKey(x);
        cout << x << " " << r.first << " " << r.second << "\n";
    }
}

int main(){
    vector<int> input1 = {7,22,44,27,38,53,40};
    vector<int> input2 = {7,22,44,43,27,89,30,64,85};
    runCase("Input1", input1);
    runCase("Input2", input2);
}

