#include <iostream>
#include <fstream>
#include <string>
#include <unordered_map>
#include <vector>
#include <algorithm>

int main() {
  std::ifstream InputFile("day1_input.txt");

  std::unordered_map<int, int> counter;
  int n;
  while (InputFile >> n) {
    counter[n]++;
  }

  std::vector<std::pair<int, int>> l(counter.begin(), counter.end());
  std::partial_sort(
    l.begin(), l.begin() + 3, l.end(),
    [](const auto& a, const auto& b) { return a.second < b.second; }
  );

  int product = 1;
  for (int i = 0; i < 3; i++) {
    product *= l[i].first;
  }

  std::cout << product << '\n';
}
