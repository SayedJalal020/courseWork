#include <iostream>
#include <vector>
#include <stack>
using namespace std;

// dfs
void dfs(int v, vector<vector<int>>& graph, vector<bool>& visited, stack<int>& result) {
    visited[v] = true;
    for (int u : graph[v])
        if (!visited[u])
            dfs(u, graph, visited, result);
    result.push(v);
}

int main() {
    // data
    vector<string> steps = {
        "Peanuts & grams soaked in water approx. 6 hours (separately)",
        "Ignite the stove",
        "Fry peanuts & grams separately",
        "10 lt water boil in barrel",
        "Hot water",
        "Add leaves to some dough for pakade",
        "Make dough, mix flour, salt, coloring, hot water",
        "Boil 20 kg of wheat flour with steam for about 2 hours",
        "Place frying pan on stove, add oil",
        "When the oil is ready, add dough into the hand machine and crush for oil",
        "Break dough into small pieces and fry"
    };

    vector<vector<int>> graph(11);
    // Entering edges
    graph[0].push_back(2);
    graph[1].push_back(2);
    graph[1].push_back(3);
    graph[1].push_back(5);
    graph[3].push_back(4);
    graph[4].push_back(7);
    graph[4].push_back(6);
    graph[5].push_back(6);
    graph[7].push_back(8);
    graph[6].push_back(8);
    graph[8].push_back(9);
    graph[9].push_back(10);

    vector<bool> visited(11, false);
    stack<int> result;

    for (int i = 0; i < 11; i++)
        if (!visited[i])
            dfs(i, graph, visited, result);

    cout << "Finished\n";
    int count = 1;
    while (!result.empty()) {
        cout << count++ << ") " << steps[result.top()] << "\n";
        result.pop();
    }

    return 0;
}

