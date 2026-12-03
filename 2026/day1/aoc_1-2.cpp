#include <iostream>
#include <fstream>
#include <string>
#include <unordered_map>
#include <vector>
#include <algorithm>

using namespace std;


int main () {
    unordered_map<int, int> idFreqs;

    // get input and counts
    ifstream inputFile("aoc-input_1-1.txt");
    if (!inputFile.is_open()) {
        cout << "Error opening file.";
        return 1;
    }

    string lineBuffer;
    while (getline(inputFile, lineBuffer)) {
        int currId = stoi(lineBuffer);
        if (idFreqs.find(currId) == idFreqs.end())
            idFreqs[currId] = 0;
        idFreqs[currId]++;
    }

    inputFile.close();

    // sort key/value pairs and grab top 3
    vector<pair<int,int>> idFreqPairs;
    for (auto& it: idFreqs)
        idFreqPairs.push_back(it);
    
    sort(idFreqPairs.begin(), idFreqPairs.end(), [](pair<int, int> a, pair<int, int> b){
        return a.second < b.second;
    });

    cout << "Least 3 common IDs: "
        << idFreqPairs[0].first << " "
        << idFreqPairs[1].first << " "
        << idFreqPairs[2].first << " "
        << endl;

    cout << "Least 3 common ID product: "
        << idFreqPairs[0].first * idFreqPairs[1].first * idFreqPairs[2].first
        << endl;

    return 0;
}