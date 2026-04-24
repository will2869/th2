// personality.c - Student implementation file
// Implement the personality scoring logic described in the README.

#include <ctype.h>
#include "personality.h"

static int roundNearest(double value) {
    return (int) (value + 0.5);
}

int getDimensionIndex(int questionIndex) {
    // TODO: Implement this function

    int patIdx = questionIndex % 7;

    switch (patIdx) {

        case 0:
            return 0;
            break;
        case 1:
            return 1;
            break;
        case 2:
            return 1;
            break;
        case 3:
            return 2;
            break;
        case 4:
            return 2;
            break;
        default:
            return 3;
            break;
            
    }

}

void countAnswers(const char * answers,
                  int aCounts[NUM_DIMENSIONS],
                  int bCounts[NUM_DIMENSIONS]) {

    for (int i = 0; i < NUM_DIMENSIONS; i++) {
        aCounts[i] = 0;
        bCounts[i] = 0;
    }
    
    for (int i = 0; i < NUM_QUESTIONS; i++) {
        char answer = tolower(answers[i]);
        
        if (answer == '-') {
            continue;
        }
        
        int dimension = getDimensionIndex(i);
        if (answer == 'a') {
        
            aCounts[dimension]++;
        
        } 
        else if (answer == 'b') {
        
            bCounts[dimension]++;
        
        }
    
    }

}

int computePercentageB(int aCount, int bCount) {
    
    int totalCount = aCount + bCount;
    if (totalCount == 0) {
        return -1;
    }
    
    double percentageB = (100.0 * bCount) / totalCount;
    return roundNearest(percentageB);
}

char determinePersonalityLetter(int dimension, int percentageB) {
    
    if (percentageB == -1) {
        return '-';
    }
    
    if (percentageB < 50) {

        switch (dimension) {
            case 0: 
                return 'E';
                break;
            case 1: 
                return 'S';
                break;
            case 2: 
                return 'T';
                break;
            case 3: 
                return 'J';
                break;
        }

    } 
    else if (percentageB == 50) {
        
        return 'X';
    
    } 
    else {

        switch (dimension) {
            case 0: 
                return 'I';
                break;
            case 1: 
                return 'N';
                break;
            case 2: 
                return 'F';
                break;
            case 3: 
                return 'P';
                break;
    
        }
    
    }

    return '-';
    
}

PersonalityResult analyzeAnswers(const char * answers) {
    
    PersonalityResult result;
    int aCounts[NUM_DIMENSIONS];
    int bCounts[NUM_DIMENSIONS];
    
    countAnswers(answers, aCounts, bCounts);
    
    for (int i = 0; i < NUM_DIMENSIONS; i++) {
        result.percentages[i] = computePercentageB(aCounts[i], bCounts[i]);
        result.personalityType[i] = determinePersonalityLetter(i, result.percentages[i]);
    }

    result.personalityType[NUM_DIMENSIONS] = '\0';
    
    return result;
}
