#include <iostream>
#include <fstream>
#include <string>
#include <unordered_map>

using namespace std;

// roygbv
// waypoint indecies (robot can only go forward)
// this could prob be macros. idk what is good coding practice SORRY!
std::unordered_map<char, int> waypointIdx { {'r', 0}, {'o', 1}, {'y', 2}, {'g', 3}, {'b', 4}, {'v', 5}};

int main () {
    // get input and counts
    ifstream inputFile("aoc-input_2-1.txt");
    if (!inputFile.is_open()) {
        cout << "Error opening file.";
        return 1;
    }

    string robotProgram;
    getline(inputFile, robotProgram);

    inputFile.close();

    // count steps
    uint16_t steps = 0;

    char currWaypoint = 'r';
    for (char& nextWaypoint: robotProgram) {
        int currSteps = 0;
        if (waypointIdx[currWaypoint] < waypointIdx[nextWaypoint]) {
            cout << "no cycle" <<endl;
            // just needs to step towards next waypoint, no new cycle
            currSteps = waypointIdx[nextWaypoint] - waypointIdx[currWaypoint];
        } else {
            // need to go into next cycle
            currSteps = 6 - waypointIdx[currWaypoint] + waypointIdx[nextWaypoint];
        }
        cout << "Next waypoint is " 
            << nextWaypoint 
            << " robot takes " 
            << currSteps 
            << " steps." 
            << endl;

        steps += currSteps;
        currWaypoint = nextWaypoint;
    }

    cout << "A robot with program " 
        << robotProgram 
        << " would travel a total distance of " 
        << steps 
        << "." 
        << endl;

    return 0;
}