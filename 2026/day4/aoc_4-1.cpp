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

    // solve problem using sliding window sorta - ? 
    // not exactly sliding window but similar idea
    // i think we could do binary search with these attempts since w know the upper and lower bound
    int total = 0;
    for (vector<char> code : codes) {

        // sliding window sorta
        int minSeqSize = 1;
        int leftMost = 0;
        int rightMost = code.size()-1;
        char* seq;

        auto codeIt = code.begin();
        while (*codeIt == '?') {
            codeIt++;
            leftMost++;
        }

        auto rCodeIt = rbegin(code);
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
            for (int idx = 0; idx + leftMost < code.size(); idx++) {
                // cout << seq[idx%minSeqSize]  
                //     << "<-"
                //     << code[leftMost+idx]
                //     << " | "
                //     << idx%minSeqSize
                //     << endl;

                if (seq[idx%minSeqSize] == '?' 
                    || seq[idx%minSeqSize] == code[leftMost+idx]) {
                    seq[idx%minSeqSize] = code[leftMost+idx];
                } else if (code[leftMost+idx] != '?' ) {
                    invalid = true;
                    break;
                }
            }

            cout << seq <<endl;
            
            if (invalid) {
                minSeqSize++;
            }  
            else {
                break;
            }
        }
        cout << "The barcode requires " 
            << minSeqSize  
            << " instructions."
            // << seq 
            << endl;
        total += minSeqSize;
    }

    cout << "The total number of required instructions is " 
        << total  
        << "." 
        << endl;

    return 0;
}