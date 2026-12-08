//This class implements the Breadth-First Search) algorithm, in the setting of a
//game, or puzzle, known as a WordLadder. the user will input a dictionary of choice based off a text file
// then a starting word and finishing word that the program will find the shortest amount of changes 
// to connect the first word with the last by only changing one letter at a time and staying in the dictionary
// the program will then print out the results
// EECS 2510
// Author:    Jack Kerg, University of Toledo
// Date:      November 8, 2026

#include <iostream> //imports
#include <string>
#include "WordLadder.h" 

using namespace std;

int main()
{
    string fileName;
    string start;
    string end;

    cout << "Dictionary file: "; //get file name
    cin >> fileName;

    cout << "Start word: ";
    cin >> start;

    cout << "End word: ";
    cin >> end;

    if (start.length() != end.length()) //words must be same length
    {
        cout << "Words must be same length." << endl;
        return 1;
    }

    for (int i = 0; i < start.length(); i++) //convert start to uppercase
    {
        if (start[i] >= 'a' && start[i] <= 'z')
            start[i] = start[i] - 32;
    }

    for (int i = 0; i < end.length(); i++) //convert end to uppercase
    {
        if (end[i] >= 'a' && end[i] <= 'z')
            end[i] = end[i] - 32;
    }

    WordLadder ladder(fileName, start.length());

    vector<string> result = ladder.getMinLadder(start, end);

    ladder.displayResult(result);

    return 0;
}