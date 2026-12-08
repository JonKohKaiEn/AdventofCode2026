#include <fstream>
#include <iostream>
#include <string>

int main(int argc, char *argv[]) {
  std::ifstream InputFile("day4_input.txt");
  // std::ifstream InputFile("day4_input_test.txt");
  if (!InputFile) {
    std::cerr << "can't open file\n";
    return 1;
  }
  std::string barcode;
  char c;
  while (InputFile >> c) {
    if (c == '\n') {
      continue;
    }
    barcode += c;
  }

  int barcode_len = barcode.size();
  int inst_len = 1;
  char curr_char;
  bool valid_len_found;
  // Go through all instruction lengths until barcode length
  while (inst_len < barcode_len) {
    valid_len_found = true;
    // Repeat for each start_idx
    for (int start_idx = 0; start_idx < inst_len; start_idx++) {
      curr_char = '?';
      for (int i = start_idx; i < barcode_len; i += inst_len) {
        // If curr_char is wildcard and current idx is not, set curr_char
        if (curr_char == '?' && barcode[i] != '?') {
          curr_char = barcode[i];
          continue;
        }
        // If there is character mismatch, inst length is invalid.
        // Go next
        if (barcode[i] != '?' && barcode[i] != curr_char) {
          valid_len_found = false;
          break;
        }
      }
      // If valid instruction not found for this length, try 1 longer
      if (!valid_len_found) {
        inst_len++;
        break;
      }
    }
    if (valid_len_found) {
      break;
    }
  }
  // If no valid length found, instruction is length of barcode
  if (!valid_len_found) {
  }
  std::cout << inst_len << "\n";

  return 0;
}
