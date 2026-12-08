// This class fully writes the code for the methods and how they work to do the commands needed
// which were previously given to us through wordladder.h
// EECS 2510
// Author:    Jack Kerg, University of Toledo
// Date:      November 8, 2026


#include "WordLadder.h"
#include <iostream>
#include <fstream>
#include <list>

using namespace std;

WordLadder::WordLadder(string lexiconFileName, int len)
{
    ifstream input(lexiconFileName); //open dictionary file

    if (!input)
    {
        cout << "Error opening file." << endl;
        exit(1);
    }

    string word;

    while (input >> word) //read words from file
    {
        if (word.length() == len) //keep only correct length
            lexicon.insert(word);
    }

    input.close();
}

int WordLadder::getWordCount()
{
    return lexicon.size(); //return size of dictionary
}

int WordLadder::findInVector(vector<string> vec, string word)
{
    for (int i = 0; i < vec.size(); i++) //search vector
    {
        if (vec[i] == word)
            return i;
    }

    return -1; //not found
}

bool WordLadder::isWord(string str)
{
    return lexicon.find(str) != lexicon.end(); //check dictionary
}

int WordLadder::getHammingDistance(string str1, string str2)
{
    if (str1.length() != str2.length()) //different lengths
        return -1;

    int distance = 0; //number of different letters

    for (int i = 0; i < str1.length(); i++) //compare letters
    {
        if (str1[i] != str2[i])
            distance++;
    }

    return distance;
}

set<string> WordLadder::getNeighbors(string word)
{
    set<string> neighbors;

    for (set<string>::iterator it = lexicon.begin(); it != lexicon.end(); ++it)
    {
        if (getHammingDistance(word, *it) == 1) //neighbor found
            neighbors.insert(*it);
    }
    return neighbors;
}

bool WordLadder::isWordLadder(vector<string> sequence)
{
    if (sequence.empty()) //empty ladder
        return false;

    for (int i = 0; i < sequence.size(); i++) //check words
    {
        if (!isWord(sequence[i]))
            return false;
    }

    for (int i = 0; i < sequence.size() - 1; i++) //check distances
    {
        if (getHammingDistance(sequence[i],sequence[i + 1]) != 1)
            return false;
    }
    return true;
}

vector<string> WordLadder::getMinLadder(string start,string end)
{
    vector<string> ladder; //result ladder

    if (!isWord(start) || !isWord(end))
        return ladder;
    list<string> queue; //bfs queue
    vector<string> seenWords; //visited words
    vector<string> predecessors; //previous words
    queue.push_back(start);
    seenWords.push_back(start);
    predecessors.push_back("");
    while (!queue.empty()) //continue bfs
    {
        string current = queue.front(); //get next word
        queue.pop_front();
        set<string> neighbors = getNeighbors(current);

        for (set<string>::iterator it = neighbors.begin(); it != neighbors.end();++it)
        {
            string neighbor = *it;

            if (findInVector(seenWords, neighbor) == -1)
            {
                if (neighbor == end) //solution found
                {
                    seenWords.push_back(neighbor);
                    predecessors.push_back(current);

                    string word = end;

                    while (word != "")
                    {
                        ladder.insert(ladder.begin(),word);

                        int location = findInVector(seenWords,word);
                        word = predecessors[location];
                    }

                    return ladder;
                }

                seenWords.push_back(neighbor); //mark seen
                predecessors.push_back(current);

                queue.push_back(neighbor); //add to queue
            }
        }
    }

    return ladder; //no solution
}

void WordLadder::displayResult(vector<string> sequence)
{
    if (sequence.empty())
    {
        cout << "Word Ladder is empty - No Solution"
            << endl;
        return;
    }

    cout << "A Shortest Word Ladder ("
        << sequence.size() - 1
        << " steps) is: ";

    for (int i = 0; i < sequence.size(); i++)
    {
        cout << sequence[i];
        if (i < sequence.size() - 1)
            cout << " ";
    }

    cout << endl;
}