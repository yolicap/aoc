#include <iostream>
#include <fstream>
#include <string>

using namespace std;

int main () {

    vector<vector<char>> codes;

    // get input and counts
    ifstream inputFile("aoc-input_4-1.txt");
    if (!inputFile.is_open()) {
        cout << "Error opening file.";
        return 1;
    }

    string lineBuffer;
    while (getline(inputFile, lineBuffer)) {
        vector<char> code;
        for (char& color: lineBuffer) {
            code.push_back(color);
        }
        codes.push_back(code);
    }

    inputFile.close();

    // fak this.. lets just get the answer and move one
    // i guess a linked list might be better for such a long string of data but im getting sleepy
    vector<char> looooooooooooooooongCode;
    for (vector<char> code : codes) {
        looooooooooooooooongCode.insert(looooooooooooooooongCode.end(), code.begin(), code.end());
    }

    // sliding window sorta
    int minSeqSize = 1;
    int leftMost = 0;
    int rightMost = looooooooooooooooongCode.size()-1;
    char* seq;

    auto codeIt = looooooooooooooooongCode.begin();
    while (*codeIt == '?') {
        codeIt++;
        leftMost++;
    }

    auto rCodeIt = rbegin(looooooooooooooooongCode);
    while (*rCodeIt == '?') {
        rCodeIt++;
        rightMost--;
    }
    rightMost++;
        
    // increase seq length till we find one that is good
    while (leftMost + minSeqSize < rightMost+1) {

        // i use this invalid flag to break.
        // not cleanest way to break but we still achieve deisred complexity
        bool invalid = false;

        // try to recreate instruction string. it will be of this size
        seq = (char*)malloc(minSeqSize * sizeof(char));
        memset(seq, '?', minSeqSize * sizeof(char));

        // build and check possible seq
        // if non conciding characters overlap -> seq is invalid
        for (int idx = 0; idx + leftMost < looooooooooooooooongCode.size(); idx++) {

            if (seq[idx%minSeqSize] == '?' 
                || seq[idx%minSeqSize] == looooooooooooooooongCode[leftMost+idx]) {
                seq[idx%minSeqSize] = looooooooooooooooongCode[leftMost+idx];
            } else if (looooooooooooooooongCode[leftMost+idx] != '?' ) {
                invalid = true;
                break;
            }
        }
        
        if (invalid) {
            minSeqSize++;
        }  
        else {
            break;
        }
    }

    cout << "The total number of required instructions is " 
        << minSeqSize  
        << "." 
        << endl;

    return 0;
}