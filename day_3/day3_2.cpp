#include <fstream>
#include <iostream>
#include <string>
#include <vector>

bool check_square(int row, int col, int d_row, int d_col,
                  const std::vector<std::vector<char>> &map_grid) {
  // std::cout << "Checking " << row + d_row + d_col << col + d_col - d_row << "
  // "
  //           << row + d_col << col - d_row << "\n";
  if (row + d_row + d_col >= map_grid.size() || col - d_row < 0) {
    // std::cout << "Trees oob" << "\n";
    return false;
  }
  return map_grid[row + d_row + d_col][col + d_col - d_row] == '#' &&
         map_grid[row + d_col][col - d_row] == '#';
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
        // When top-left tree detected
        // std::cout << "Top-left tree at " << row << " " << col << "\n";
        if (col == map_cols - 1 || row == map_rows - 1) {
          // If tree is at right-most column or bottom-most row, move on
          // std::cout << "End of row/col reached" << "\n";
          continue;
        }

        // Check for second corner
        for (int row2 = row; row2 < map_rows; row2++) {
          for (int col2 = col + 1; col2 < map_cols; col2++) {
            if (map_grid[row2][col2] == '#') {
              // If second corner found, check for square
              // std::cout << "Second corner found at " << row2 << " " << col2
              // << "\n";
              if (check_square(row, col, row2 - row, col2 - col, map_grid)) {
                n_squares++;
              };
            }
          }
        }
      }
    }
  }

  std::cout << n_squares;

  return 0;
}
