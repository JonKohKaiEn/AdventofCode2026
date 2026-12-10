#include <algorithm>
#include <cmath>
#include <fstream>
#include <ios>
#include <iostream>
#include <numeric>
#include <sstream>
#include <string>
#include <unordered_set>
#include <vector>

std::vector<std::string> buttons;

int apply_button(int screen, const std::string &button) {

  if (button.find('*') != std::string::npos) {
    // Multiply
    int end_pos = button.length() - 1;
    screen *= std::stoi(button.substr(2, end_pos));

  } else if (button.find('/') != std::string::npos) {
    // Divide
    int end_pos = button.length() - 1;
    screen /= std::stoi(button.substr(2, end_pos));

  } else if (button.find("->") != std::string::npos) {
    // Replace
    std::string screen_str = std::to_string(screen);
    std::replace(screen_str.begin(), screen_str.end(), button[1], button[4]);
    screen = std::stoi(screen_str);

  } else if (button.find("oct") != std::string::npos) {
    // Octal
    std::stringstream dec_to_oct;
    dec_to_oct << std::oct << screen;
    dec_to_oct >> std::dec >> screen;

  } else if (button.find("bksp") != std::string::npos) {
    // Backspace
    if (screen != 0) {
      screen /= 10;
    }

  } else {
    // Append number
    int end_pos = button.length() - 1;
    screen = screen * (std::pow(10, button.length() - 2)) +
             std::stoi(button.substr(1, end_pos));
  }

  return screen;
}

void dfs(int curr_screen, std::unordered_set<int> &nums) {
  if (curr_screen > 9999) {
    return;
  }
  if (!nums.insert(curr_screen).second) {
    return;
  }
  for (const auto &next_button : buttons) {
    dfs(apply_button(curr_screen, next_button), nums);
  }
}

int main(int argc, char *argv[]) {
  std::ifstream InputFile("day5_input.txt");
  std::string line;
  while (std::getline(InputFile, line)) {
    std::stringstream ss(line);
    std::string button_str;
    while (ss >> button_str) {
      buttons.push_back(button_str);
    }
  }

  std::unordered_set<int> nums;
  for (const auto &button : buttons) {
    dfs(0, nums);
  }
  std::cout << std::accumulate(nums.begin(), nums.end(), 0);

  return 0;
}
