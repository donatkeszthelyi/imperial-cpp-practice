#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <cstring>
#include <string>
#include <sstream>
#include <cctype>
#include <vector>

using namespace std;

#include "darts.h"

/* pre-supplied functions start here */

// counts the number of darts in a given string
int count_darts(string area_sequence) {
  stringstream ss(area_sequence);
  string l;
  int count = 0;
  while (ss >> l)
    count++;
  return count;
}

/* add your own function definitions here */

// Assumes that the passed area string is valid
int score(string area) {
    int multi;
    char multi_char = area[0];
    const string number_string = area.substr(1);
    int number;
    if (number_string == "B") {
        number = 25;
    } else {
        number = stoi(number_string);
    }
    switch (multi_char) {
        case 'S':
            multi = 1;
            break;
        case 'D':
            multi = 2;
            break;
        case 'T':
            multi = 3;
            break;
        default:
            break;
    }
    return multi * number;
}

string last_in(string area_sequence) {
    stringstream ss(area_sequence);
    string token;

    while (true) {
        if (ss >> token) {
            continue;
        }
        return token;
    }
}

bool is_valid_checkout(int target, string area_sequence) {
    if (last_in(area_sequence)[0] != 'D') {
        return false;
    }
    int total = 0;
    stringstream ss(area_sequence);
    string token;

    while (ss >> token) {
        total += score(token);
    }

    return total == target;
}

bool create_checkout_sequence(vector<string> &MULTIS, vector<string> &NUMBERS, 
    string &sequence, int target, int max_darts, const int &original_target) {
    if (target == 0) {
        return is_valid_checkout(original_target, sequence);
    }

    if (max_darts <= 0 || target < 0) {
        return false;
    }

    for (string multi : MULTIS) {
        for (string number : NUMBERS) {
            if (multi == "T" && number == "B") {
                continue;
            }
            string area = multi + number;
            sequence += " " + area;
            if (create_checkout_sequence(
                MULTIS, NUMBERS, sequence, target-score(area), 
                max_darts-1, original_target)) {
                return true;
            }
            sequence.erase(sequence.size() - area.size() - 1);
        }
    }
    return false;
}

string find_checkout(int target, int max_darts) {
    string sequence;
    vector<string> MULTIS = {"T", "D", "S"};
    vector<string> NUMBERS = {"B"};
    for (int i = 20; i >= 1; i--) {
        NUMBERS.push_back(to_string(i));
    }
    if (create_checkout_sequence(MULTIS, NUMBERS, sequence, target, max_darts, target)) {
        sequence.erase(0, 1);
        return sequence;
    }

    return "impossible";
}
