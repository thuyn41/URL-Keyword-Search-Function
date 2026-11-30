#include "include/search.h"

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
  string newToken = "";
  bool hasLetter = false;
  int toErase = 0;
  int temp = 0;
  for (char c : token) {
    if (!ispunct(c)) {
      if (isalpha(c)) {
        c = tolower(c);
        hasLetter = true;
      }
    }
    newToken += c;
  }
  for (int i = 0; i < newToken.size(); i++) {
    if (!ispunct(newToken[i])) {
      break;
    } else {
      toErase++;
    }
  }

  newToken.erase(0, toErase);
  toErase = 0;

  for (int i = newToken.size(); i > 0; i--) {
    if (!ispunct(newToken[i - 1])) {
      temp = i;
      break;
    } else {
      toErase++;
    }
  }

  newToken.erase(temp, toErase);

  if (hasLetter == false) {
    return "";
  }
  return newToken;
}

set<string> gatherTokens(const string& text) {
  // TODO student

  set<string> tokens = {};
  string word;
  stringstream ss(text);
  while (ss >> word) {
    word = cleanToken(word);
    if (word != "") {
      tokens.insert(word);
    }
  }

  return tokens;
}

int buildIndex(const string& filename, map<string, set<string>>& index) {
  // TODO student
  // key: tokens
  // value: URL
  ifstream file(filename);
  if (!file.is_open()) {
    return 0;
  }

  int lineNum = 0;
  int count = 0;
  string line;
  string URL;
  // if a word is in the line, add the URL above to the word's values
  while (getline(file, line)) {
    if (lineNum % 2 == 0) {
      // URL.insert(line);
      URL = line;
    }
    if (lineNum % 2 == 1) {
      for (string s : gatherTokens(line)) {
        if (index.count(s) == 0) {             // key not in map
          index.emplace(s, set<string>{URL});  // does this work?
        } else {
          index[s].insert(URL);
        }
      }
      count++;
    }
    lineNum++;
  }
  return count;
}

set<string> findQueryMatches(const map<string, set<string>>& index,
                             const string& sentence) {
  // TODO student
  string word;  // word has + or -
  string term;  // term doesn't
  stringstream ss(sentence);
  set<string> matches = {};

  while (ss >> word) {
    if (word[0] == '+') {  // and/intersection
      term = word.erase(0, 1);
      set<string> temp = {};
      if (index.count(term) == 1) {
        set<string> URLs = index.at(term);
        for (string s : URLs) {         // for every URL associated with word
          if (matches.count(s) == 1) {  // if the URL exists in matches
            temp.insert(s);             // add to another
          }
        }
      }
      matches = temp;
    }

    else if (word[0] == '-') {  // difference
      term = word.erase(0, 1);
      if (index.count(term) == 1) {
        for (string s : index.at(term)) {  // for every URL associated with word
          if (matches.count(s) == 1) {     // sees if URL exists in matches
            matches.erase(
                matches.find(s));  // find and erase the URL in matches
          }
        }
      }
    }

    else {  // or; first term
      term = cleanToken(word);
      if (index.count(term) == 1) {
        for (string s : index.at(term)) {
          matches.insert(s);
        }
      }
    }
  }
  return matches;
}

void searchEngine(const string& filename) {
  // TODO student
  string userInput;
  map<string, set<string>> index = {};
  int ind;

  ind = buildIndex(filename, index);
  int uniqueWords = index.size();
  if (ind == 0) {
    cout << "Invalid filename." << endl;
  }

  cout << "Stand by while building index..." << endl;
  cout << "Indexed " << ind << " pages containing " << uniqueWords
       << " unique terms" << endl;

  cout << "Enter query sentence (press enter to quit): " << endl;
  getline(cin, userInput);

  do {
    set<string> matches = findQueryMatches(index, userInput);

    cout << "Found " << matches.size() << " matching pages" << endl;
    for (string s : matches) {
      cout << s << endl;
    }

    cout << "Enter query sentence (press enter to quit): " << endl;
    getline(cin, userInput);
  } while (userInput != "");

  cout << "Thank you for searching!";
}
