#include "include/lyrics.h"

#include <algorithm>
#include <fstream>
#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

string cleanToken(const string& token) {
    if (token.empty()) {
        return "";
    }
    
    size_t start = 0;

    while (start < token.length() && ispunct(token[start])) {
        start++;
    }

    size_t end = token.length();

    while (end > start && ispunct(token[end - 1])) {
        end--;
    }

    if (start >= end) return ""; 

    string result = token.substr(start, end - start);

    bool hasLetter = false;
    for (char c : result) {
        if (isalpha(c)) {
            hasLetter = true;
            break;
        }
    }

    if (!hasLetter) {
        return "";
    }

    for (char& c : result) {
        c = tolower(c);
    }

    return result;
}

set<string> gatherTokens(const string& text) {
    set<string> tokens;
    istringstream iss(text);
    string token;
    
    while (iss >> token) {
        string cleaned = cleanToken(token);
        if (cleaned.empty() == false) {
            tokens.insert(cleaned);
        }
    }
    
    return tokens;
}

int buildIndices(const string& filename,
                 map<string, set<string>>& inverted_index,
                 map<string, string>& artist_index) {
    ifstream file(filename);
    if (file.is_open() == false) {
        return 0;
    }
    
    int songCount = 0;
    string songTitle;
    string artist;
    string lyrics;
    
    while (getline(file, songTitle) && getline(file, artist) && getline(file, lyrics)) {
        songCount++;

        artist_index[songTitle] = artist;

        set<string> tokens = gatherTokens(lyrics);

        for (const string& token : tokens) {
            inverted_index[token].insert(songTitle);
        }
    }
    
    file.close();
    return songCount;
}

set<string> findQueryMatches(const map<string, set<string>>& index,
                             const string& sentence) {
    istringstream iss(sentence);
    string term;
    set<string> result;
    bool firstTerm = true;
    
    while (iss >> term) {
        char modifier = ' ';
        string actualTerm = term;
        
        if (!firstTerm && (term[0] == '+' || term[0] == '-')) {
            modifier = term[0];
            actualTerm = term.substr(1);
        }

        string cleanedTerm = cleanToken(actualTerm);
        
        set<string> termMatches;
        auto it = index.find(cleanedTerm);

        if (it != index.end()) {
            termMatches = it->second;
        }
        
        if (firstTerm) {
            result = termMatches;
            firstTerm = false;
        } else {
            if (modifier == '+') {
                set<string> intersection;
                set_intersection(result.begin(), result.end(),
                               termMatches.begin(), termMatches.end(),
                               inserter(intersection, intersection.begin()));
                result = intersection;
            } else if (modifier == '-') {
                set<string> difference;
                set_difference(result.begin(), result.end(),
                             termMatches.begin(), termMatches.end(),
                             inserter(difference, difference.begin()));
                result = difference;
            } else {
                set<string> unionSet;
                set_union(result.begin(), result.end(),
                         termMatches.begin(), termMatches.end(),
                         inserter(unionSet, unionSet.begin()));
                result = unionSet;
            }
        }
    }
    
    return result;
  }

void searchEngine(const string& filename) {
    map<string, set<string>> inverted_index;
    map<string, string> artist_index;
    
    ifstream testFile(filename);

    if (testFile.is_open() == false) {
        cout << "Invalid filename." << endl;
    }

    testFile.close();
    
    cout << "Stand by while building indices..." << endl;
    
    int songCount = buildIndices(filename, inverted_index, artist_index);
    int uniqueTerms = inverted_index.size();
    set<string> uniqueArtists;

    for (const auto& pair : artist_index) {
        uniqueArtists.insert(pair.second);
    }

    int artistCount = uniqueArtists.size();
    
    cout << "Indexed " << songCount << " songs containing " 
         << uniqueTerms << " unique terms and " 
         << artistCount << " artists." << endl;
    
    string query;

    while (true) {
        cout << "Enter query sentence (press enter to quit): ";
        getline(cin, query);
        
        if (query.empty() == true) {
            break;
        }
        
        set<string> matches = findQueryMatches(inverted_index, query);

        cout << "Found " << matches.size() << " matching songs" << endl;
        
        for (const string& song : matches) {
            cout << song << " by " << artist_index[song] << endl;
        }
    }
    
    cout << "Thank you for searching our Lyrics DB!" << endl;
}