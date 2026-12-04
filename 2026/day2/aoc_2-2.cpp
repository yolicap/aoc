#include <iostream>
#include <fstream>
#include <string>
#include <unordered_map>

using namespace std;

// roygbv
// waypoint indecies (robot can only go forward)
// this could prob be macros. idk what is good coding practice SORRY!
unordered_map<char, int> waypointIdx { {'r', 0}, {'o', 1}, {'y', 2}, {'g', 3}, {'b', 4}, {'v', 5}};
// maybe i couldve used an ordered map? idk i want to sleep
vector<char> waypoints {'r', 'o', 'y', 'g', 'b', 'v'};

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

    std::unordered_map<char, int> waypointCounts;
    // waypoint counts
    for (char& waypoint: robotProgram) {
        if (waypointCounts.find(waypoint) == waypointCounts.end()) {
            waypointCounts[waypoint] = 0;
        }
        waypointCounts[waypoint]++;
    }

    // count steps
    uint16_t steps = 0;

    char currWaypoint = 'r';
    for (int i = 0; i < robotProgram.length(); i++) {
        // look for current and work backwards
        // TODO : can i iterate a string instead somehow?
        for (int currSteps = 6; currSteps >= 0; currSteps--) {
            char nextWaypointCandidate = waypoints[(waypointIdx[currWaypoint] + currSteps) % 6];
            if (waypointCounts[nextWaypointCandidate] > 0) {

                currWaypoint = nextWaypointCandidate;
                waypointCounts[nextWaypointCandidate]--;
                steps += currSteps;

                cout << "Next waypoint is " 
                    << nextWaypointCandidate 
                    << " robot takes " 
                    << currSteps 
                    << " steps." 
                    << endl;

                break;
            }
        }
    }

    cout << "The longest total distance is " 
        << steps 
        << "." 
        << endl;

    return 0;
}