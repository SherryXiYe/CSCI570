#include <algorithm>
#include <cassert>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

#include <errno.h>
#include <sys/resource.h>
#include <sys/time.h>

using namespace std;

extern int errno;

// alpha table

const int ALPHA[4][4] = {
    {0, 110, 48, 94},
    {110, 0, 118, 48},
    {48, 118, 0, 110},
    {94, 48, 110, 0},
};
const int DELTA = 30;

int basetoi(char c) {
  if (c == 'A') {
    return 0;
  }
  if (c == 'C') {
    return 1;
  }
  if (c == 'G') {
    return 2;
  }
  if (c == 'T') {
    return 3;
  }
  return -1;
}

// COPY PASTED FROM BASIC.CPP

string insert_copy(string s, int i) {
  string result;
  result.reserve(s.size() * 2);
  result.append(s, 0, i + 1);
  result.append(s);
  result.append(s, i + 1, string::npos);

  return result;
}

vector<string> parse_file(const string &path) {
  ifstream file(path);
  if (!file.is_open()) {
    cerr << "Error: file " << path << " not opened. Maybe path is wrong?"
         << endl;
    return vector<string>{};
  }

  string s1, s2, r;
  while (getline(file, r)) {
    // register nurse. fuck you microsoft
    if (!r.empty() && r.back() == '\r') {
      r.pop_back();
    }

    // init s1
    if (s1.empty() && r[0] >= '9') {
      s1 = r;
    }
    // copy for s1
    else if (s2.empty() && '0' <= r[0] && r[0] <= '9') {
      int i = stoi(r);
      s1 = insert_copy(s1, i);
    }
    // init s2
    else if (s2.empty()) {
      s2 = r;
    }
    // copy for s2
    else if (0 <= r[0] && r[0] <= '9') {
      int i = stoi(r);
      s2 = insert_copy(s2, i);
    }
  }
  file.close();

  return vector<string>{s1, s2};
}

int write_file(const string &path, const vector<string> ans) {
  ofstream file(path);
  for (string s : ans) {
    file << s << endl;
  }
  return 0;
}

// Solution:
vector<string> efficient(const vector<string> &s){
    // 4 base cases: no s, s[0] empty, s[1] empty, len s[0] == 1
    if (s.empty()) {
    return vector<string>();
  }
    if (s[0].empty()){
        return vector<string>{
            string(s[1].length(), '_'),
            s[1], 
            to_string(DELTA * s[1].length())
        };
    }

    if (s[1].empty()){
        return vector<string>{
            s[0],
            string(s[0].length(), '_'), 
            to_string(DELTA * s[0].length())
        };
    }

    if (s[0].length() == 1){
        // todo, create helper function
    }


  // make split, assumes first string is shorter
    int mid = s[0].length() / 2;
    string x1 = s[0].substr(0,mid);
    string x2 = s[0].substr(mid,mid);

    // TODO: write code to find split for Y

    //find results for left and right
    vector<string> left_result = efficient(
        vector<string>{
            x1, y1
        }
    );
    vector<string> right_result = efficient(
        vector<string>{
            x2,y2
        }
    );


    return vector<string>{
        left_result[0] + right_result[0], 
        left_result[1] + right_result[1], 
        to_string(
            stoi(left_result[2]) + stoi(right_result[2])
        )
    };
}

vector<string> dq() {

}

long getTotalMemory() {
  struct rusage usage;
  int returnCode = getrusage(RUSAGE_SELF, &usage);
  if (returnCode == 0) {
    return usage.ru_maxrss;
  } else {
    cerr << "error " << errno << endl;
    return -1;
  }
}


int main(int argc, char *argv[]) {
  struct timeval begin, end;
  gettimeofday(&begin, 0);

  vector<string> s = parse_file(argv[1]);
  vector<string> ans = efficient(s);

  double totalmemory = getTotalMemory();

  gettimeofday(&end, 0);
  long seconds = end.tv_sec - begin.tv_sec;
  long microseconds = end.tv_usec - begin.tv_usec;
  double totaltime = seconds * 1000 + microseconds * 1e-3;

  vector<string> print = {
      ans[2], ans[1], ans[0], to_string(totaltime), to_string(totalmemory),
  };
  int w = write_file(argv[2], print);
  return w;
}