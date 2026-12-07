#include <fstream>
#include <iostream>
#include <string>
#include <vector>

bool check_square(int row, int col, int length,
                  const std::vector<std::vector<char>> &map_grid) {
  std::cout << "Checking " << row + length << col << " " << col + length
            << "\n";
  if (row + length >= map_grid.size() || col + length >= map_grid[0].size()) {
    return false;
  }
  return map_grid[row + length][col] == '#' &&
         map_grid[row + length][col + length] == '#';
}

int main(int argc, char *argv[]) {
  std::ifstream InputFile("day3_input.txt");
  std::vector<std::vector<char>> map_grid;
  std::string row_str;
  while (std::getline(InputFile, row_str)) {
    std::vector<char> row(row_str.begin(), row_str.end());
    map_grid.push_back(row);
  }
  std::cout << map_grid[0].size() << ", " << map_grid.size() << "\n";
  int map_rows = map_grid.size();
  int map_cols = map_grid[0].size();

  int n_squares = 0;
  for (int row = 0; row < map_rows; row++) {
    for (int col = 0; col < map_cols; col++) {
      if (map_grid[row][col] == '#') {
        std::cout << "Top-left tree at " << row << " " << col << "\n";
        // When top-left tree detected
        if (col == map_cols - 1 || row == map_rows - 1) {
          // If tree is at right-most column or bottom-most row, move on
          std::cout << "End of row/col reached" << "\n";
          continue;
        }
        // Loop through columns for top-right tree
        int right_col = col + 1;
        // Loop until right_col is at last column
        while (right_col < map_cols) {
          std::cout << "Checking top-right tree at col " << right_col << "\n";
          // If top-right tree found
          if (map_grid[row][right_col] == '#') {
            // Check for square
            std::cout << "Checking square at " << row << ", " << col << "\n";
            if (check_square(row, col, right_col - col, map_grid)) {
              std::cout << "Square found at " << row << ", " << col << " "
                        << "with length " << right_col - col << "\n";
              n_squares++;
            }
          }
          right_col++;
        }
      }
    }
  }

  std::cout << n_squares;

  return 0;
}
