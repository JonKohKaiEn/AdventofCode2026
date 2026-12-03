#include <fstream>
#include <iostream>
#include <string>
#include <unordered_map>

void inc_waypt(std::string::iterator &curr_it, std::string::iterator start_it,
               std::string::iterator end_it) {
  if (curr_it == end_it - 1) {
    curr_it = start_it;
  } else {
    curr_it++;
  }
}

int main(int argc, char *argv[]) {

  std::ifstream InputFile("day2_input.txt");
  std::unordered_map<char, int> counter;
  char c;
  while (InputFile >> c) {
    counter[c]++;
  }

  std::string waypoints = "roygbv";
  auto curr_pos = waypoints.begin();

  std::string new_prog = "";

  while (!counter.empty()) {
    // Initialize variables
    int max_dist = 0, curr_dist = 0;
    char best_char;

    // Initialize test_pos to curr_pos
    auto test_pos = curr_pos;

    // For each program left in counter
    for (auto it = counter.begin(); it != counter.end(); it++) {

      // Reset curr_dist to 0
      curr_dist = 0;

      // Increment test_pos and curr_dist
      do {
        inc_waypt(test_pos, waypoints.begin(), waypoints.end());
        curr_dist++;
      } while (*test_pos != it->first);

      std::cout << it->first << ": " << curr_dist << '\n';

      // Update max_dist and best_char if curr_dist is better than max_dist
      if (curr_dist > max_dist) {
        max_dist = curr_dist;
        best_char = it->first;
      }

      // Reset test_pos to curr_pos
      test_pos = curr_pos;
    }

    // Append program to new_prog
    for (int i = 0; i < counter[best_char]; i++) {
      new_prog += best_char;
    }

    // Remove program from counter
    counter.erase(best_char);

    // Move curr_pos to next position
    for (int i = 0; i < max_dist; i++) {
      inc_waypt(curr_pos, waypoints.begin(), waypoints.end());
    }
  }

  std::cout << new_prog << '\n';

  curr_pos = waypoints.begin();

  int distance = 0;
  for (char curr_prog : new_prog) {
    do {
      inc_waypt(curr_pos, waypoints.begin(), waypoints.end());
      distance++;
    } while (*curr_pos != curr_prog);
  }
  std::cout << distance;

  return 0;
}
