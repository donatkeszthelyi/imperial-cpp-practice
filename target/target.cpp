#include <iostream>
#include <cassert>
#include <cstring>
#include <cmath>
#include <string>
#include <cctype>
#include <stack>
#include <list>
#include <chrono>

using namespace std;

#include "target.h"

/* pre-supplied functions start here */

// overloaded output operator so that array of given numbers can be
// easily output to a stream
ostream &operator<<(ostream &output, int number[]) {
  output << "(";
  for (int n=0; n<6; n++) {
    output << number[n];
    if (n<5)
      output << ",";    
  }
  output << ")";
  return output;
}

// converts given postfix expression in string pf over given numbers
// into an infix expression
string postfix_to_infix(string pf, int number[6]) {
  
  if (pf == "none")
    return pf;
  
  stack<string> s;
  
  for (int i=0; pf[i]; i++) {
    if (isdigit(pf[i])) {
      int idx = pf[i] - '1';
      assert(idx >=0 && idx < 6);
      s.push(to_string(number[idx]));
    } else {
      string arg1 = s.top();
      s.pop();
      string arg2 = s.top();
      s.pop();
      s.push( (pf[i+1]?"(":"") + arg2 + pf[i] + arg1 + (pf[i+1]?")":"") );
    }
  }
  return s.top();
}

// recursive helper function for gen_shape_list which populates
// list of candidate shapes by expanding selected "N"s into "NNO"
void gen_shape(const char *start, int unused_vars, list<string> &candidates, int index = 0) {

  if (!index) {
    if (unused_vars == 1) {
      // avoid duplicates
      for (string c : candidates)
	if (c==start)
	  return;
      candidates.push_back(start);
      return;
    }
  }

  if (!start[index])
    return;

  if (start[index] == 'O') {
    gen_shape(start, unused_vars, candidates, index + 1);
    return;
  }

  //  for each N in start, either leave it or replace it with NNO  
  if (start[index] == 'N') {
    if (unused_vars > 1) {
      char *next = new char[strlen(start) + 3];
      int n,p;
      for (n=0,p=0; n<index; n++,p++)
	next[n] = start[n];
      next[n++] = 'N';
      next[n++] = 'N';
      next[n++] = 'O';
      p++;
      for (; start[p]; p++, n++) 
	next[n] = start[p];
      next[n++] = '\0';	
      gen_shape(next, unused_vars - 1, candidates, 0);
      delete [] next;
    }
    gen_shape(start, unused_vars, candidates, index + 1);
  }
}

// generates all possible solution shapes that use a certain
// quantity of numbers (operands). A shape is a template for a
// postfix expression that uses the letter N to denote a number
// (operand) and the letter O to denote an operator.
list<string> gen_shape_list(int target_used) {
  list<string> candidates;
  gen_shape("N", target_used, candidates);
  return candidates;
}

/* add your own function definitions here */
