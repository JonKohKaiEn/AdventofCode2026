#include <fstream>
#include <iostream>
#include <string>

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

  std::string waypoints = "roygbv";
  auto curr_pos = waypoints.begin();

  int distance = 0;

  char curr_prog;
  while (InputFile >> curr_prog) {
    std::cout << "Current distance " << distance << '\n';
    std::cout << "Current position " << *curr_pos << '\n';

    do {
      inc_waypt(curr_pos, waypoints.begin(), waypoints.end());
      distance++;
    } while (*curr_pos != curr_prog);
  }
  std::cout << "Current distance " << distance << '\n';
  std::cout << "Current position " << *curr_pos << '\n';

  std::cout << distance;

  return 0;
}
