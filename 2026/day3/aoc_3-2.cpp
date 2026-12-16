#include <iostream>
#include <fstream>
#include <string>
#include <unordered_map>
#include <set>

using namespace std;

int main () {

    vector<pair<int, int>> trees;
    unordered_map<int, vector<int>> rows;
    set<pair<int, int>> treeSet;

    // get input and counts
    ifstream inputFile("aoc-input_3-1.txt");
    if (!inputFile.is_open()) {
        cout << "Error opening file.";
        return 1;
    }

    // build out map
    string lineBuffer;
    int row = 0;
    while (getline(inputFile, lineBuffer)) {
        int col = 0;
        for (char& cell: lineBuffer) {
            if (cell == '#') {
                trees.push_back({row, col});
                treeSet.insert({row, col});
                if (rows.find(row) == rows.end())
                    rows.insert({row, {}}); 
                rows.at(row).push_back(col);
            }
            col++;
        }
        row++;
    }

    inputFile.close();

    //  omg this O^2 (i think lol) solution actually came to me pretty naturally
    //  yay!
    int squares = 0;
    // iterate through every tree
    for (auto treeIt = trees.begin(); treeIt != trees.end(); ++treeIt) {
        
        for (auto pairIt = treeIt+1; pairIt != trees.end(); ++pairIt) {
            // note : 
            // first = row = y
            // second = col = x

            // if pair is in the 4th quadrant centered
            if (pairIt->first >= treeIt->first && pairIt->second > treeIt->second) {
                int xDist = pairIt->second - treeIt->second;
                int yDist = pairIt->first - treeIt->first;
        
                if (treeSet.find({
                    treeIt->first + xDist, // y pos
                    treeIt->second - yDist // x pos
                }) != treeSet.end() && 
                treeSet.find({
                    treeIt->first + xDist + yDist, // y pos
                    treeIt->second + xDist - yDist // x pos
                }) != treeSet.end()) {
                    // cout << "Found square from tree " 
                    //     << treeIt->second 
                    //     << ", " 
                    //     << treeIt->first
                    //     << endl;
                    squares++;
                }
                    

            }
        }
    }

    cout << "This map contains " 
        << squares 
        << " squares." 
        << endl;

    return 0;
}