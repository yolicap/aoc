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

    int squares = 0;
    // iterate through every tree
    for (pair<int, int> currTree : trees) {
        // find other trees in row
        for (int pairedTree : rows.at(currTree.first)) {
            // when not the same tree
            if (pairedTree > currTree.second) {
                // if other two corners exist
                if (treeSet.find({
                        currTree.first + (pairedTree - currTree.second), 
                        currTree.second
                    }) != treeSet.end() && 
                    treeSet.find({
                        currTree.first + (pairedTree - currTree.second),
                        pairedTree
                    }) != treeSet.end())
                    squares++;
            }
        }
    }

    cout << "This map contains " 
        << squares 
        << " squares." 
        << endl;

    return 0;
}