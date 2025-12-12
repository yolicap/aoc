#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define BATTERIES 12

// unsigned long maxJoltage2(char * banks[], int numBanks){
//     unsigned long total = 0;

//     for (int i = 0; i < numBanks; i++){
//         int currJoltage = 0;
//         int prevMax = 0;
//         int endDist = 12;

//         for (int j = 0; j < 12; i++){
//             int currMax = 0;
            
//             currJoltage + currMax;
//         }
//     }

//     return total;
// }

unsigned long maxJoltage2(char * banks[], int numBanks){
    unsigned long total = 0; 
    printf("numBanks: %d\n", numBanks);


    for (int i = 0; i < numBanks; i++){
        printf("banks[%d]: %s", i, banks[i]);
        int len = strlen(banks[i]);

        char currJoltage[] = "000000000000";
        int currJoltageIndecies[] = {0,0,0,0,0,0,0,0,0,0,0,0};

        for (int j = 0; j < 12; j++){
            currJoltage[j] = banks[i][j];
            currJoltageIndecies[j] = j;
        }

        for (int j = 0; j < len; j++){
            char currChar = banks[i][j];
            // printf("-> %s", currJoltage);

            // k might reach 12 inside the loop
            int k = 0;
            while (k < BATTERIES){
            // for (int k = 0; k < BATTERIES; k++) {
                // printf("\n\t k:  %d", k);
                // j < len - (12 - 1 - k) : more than enough spaces left
                printf("\n\t %d %d %d %d", currChar - 48, currChar > currJoltage[k], j < len - (BATTERIES - k), k);

                if (currChar > currJoltage[k] && j <= len - BATTERIES + k && j > currJoltageIndecies[k]){
                    int offset = 0;
                    while (k < BATTERIES){
                        // use concat later
                        currJoltage[k] = banks[i][j + offset];
                        currJoltageIndecies[k] = j + offset;
                        printf("\n\t-> %s\n", currJoltage);
                        k ++;
                        offset++;
                    }
                    break;
                    // adjust following values
                }
                k++;
            }
            printf(" indecies : ");
            for (int yomama = 0; yomama < 12; yomama++){
                printf("%d ", currJoltageIndecies[yomama]);
            }
            printf("\n");
            printf("-> %s", currJoltage);

            // char currChar = banks[i][j];
            // int currInt = currChar - 48; // ascii to int conversion
    
            // // maximize tens place
            // if (currInt > firstMax && j < len - 1) {
            //     firstMax = currInt;
            //     secMax = banks[i][j+1] - 48; // prioritize maximizing tens place

            // // find largest ones places
            // } else if (currInt > secMax){
            //     secMax = currInt;
            // }
        }
        printf("-> %ld\n", strtol(currJoltage, NULL, 10) );
        total += strtol(currJoltage, NULL, 10);
    }

    return total;
}

int maxJoltage(char * banks[], int numBanks){
    int total = 0; 
    printf("numBanks: %d\n", numBanks);

    for (int i = 0; i < numBanks; i++){
        printf("banks[%d]: %s", i, banks[i]);
        int len = strlen(banks[i]);

        int firstMax = 0;
        int secMax = 0;
        for (int j = 0; j < len; j++){
            char currChar = banks[i][j];
            int currInt = currChar - 48; // ascii to int conversion
    
            // maximize tens place
            // k is 2
            if (currInt > firstMax && j < len - 1) {
                firstMax = currInt;
                secMax = banks[i][j+1] - 48; // prioritize maximizing tens place

            // find largest ones places
            } else if (currInt > secMax){
                secMax = currInt;
            }
        }
        printf("-> %d\n", firstMax * 10 + secMax);
        total += firstMax * 10 + secMax;
    }

    return total;
}

int main(){

    // char * banks[] = {"987654321111111", "811111111111119", "234234234234278", "818181911112111"};
    // int total = maxJoltage(banks, 4);
    // printf("total output joltage %d\n", total);

    char ** banks;
    
    FILE * fptr = fopen("input.txt", "r");
    int lineNum = 1;
    char strBuffer[1024];
    
    if (fptr != NULL) {
        char ch;
        // get num of lines to allocate
        while (fgets(strBuffer, sizeof(strBuffer), fptr)!= NULL) {
            lineNum++;
        }

        printf("lines %d\n", lineNum);
        banks = malloc(sizeof(char*) * lineNum);
        lineNum=0;
        rewind(fptr);

        while (fgets(strBuffer, sizeof(strBuffer), fptr)) {
            char * p = strstr(strBuffer, "\n");
            if(p) strcpy(p, "\0");
            else strcat(strBuffer, "\0");
            banks[lineNum] = malloc(sizeof(char) * strlen(strBuffer));
            strcpy(banks[lineNum], strBuffer);
            lineNum++;
        }
        fclose(fptr);
    }

    int total = maxJoltage(banks, lineNum);
    printf("total output joltage %d\n", total);

    unsigned long totalLong = maxJoltage2(banks, lineNum);
    printf("total output joltage 2 %ld\n", totalLong);

    return 0;
}