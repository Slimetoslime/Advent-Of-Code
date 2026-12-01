#include "fileReader.h"
#include <iostream>
#include <string>
#include <regex>
#include <vector>
#include <algorithm>

std::size_t rows;
std::size_t cols;
std::vector<std::vector<bool>> grid;

void parseGrid(bool partTwo, std::vector<std::string> lines) {
  rows = lines.size();
  cols = lines[0].length();
  
  grid = std::vector<std::vector<bool>>(rows, std::vector<bool>(cols));
  for (std::size_t r = 0; r < rows; r++) {
    for (std::size_t c = 0; c < cols; c++) {
      if (partTwo && ((r == 0 && c == 0) || (r == 0 && c == cols-1) || (r == rows-1 && c == 0) || (r == rows-1 && c == cols-1))) {
        grid[r][c] = true;
        continue;
      }
      
      if (lines[r][c] == '#') grid[r][c] = true;
      else if (lines[r][c] == '.') grid[r][c] = false;
      else throw new std::logic_error("Unknown character!");
    }
  }

}

const std::vector<std::vector<int>> NEIGHBORS{{1, 1}, {1, 0}, {1, -1}, {0, 1}, {0, -1}, {-1, 1}, {-1, 0}, {-1, -1}};
void nextEvolution(bool partTwo) {
  std::vector<std::vector<bool>> newGrid{rows, std::vector<bool>(cols)};
  for (std::size_t r = 0; r < rows; r++) {
    for (std::size_t c = 0; c < cols; c++) {
      if (partTwo && ((r == 0 && c == 0) || (r == 0 && c == cols-1) || (r == rows-1 && c == 0) || (r == rows-1 && c == cols-1))) {
        newGrid[r][c] = true;
        continue;
      }
      
      int onCount = 0;
      for (std::vector<int> dm: NEIGHBORS) {
        int nr = static_cast<int>(r) + dm[0];
        int nc = static_cast<int>(c) + dm[1];
        if (nr < 0 || nc < 0 || nr >= static_cast<int>(rows) || nc >= static_cast<int>(cols)) continue;
        if (grid[static_cast<std::size_t>(nr)][static_cast<std::size_t>(nc)]) onCount++;
      }
      
      if (grid[r][c] && (onCount == 2 || onCount == 3)) {
        newGrid[r][c] = true;
      } else if (!grid[r][c] && onCount == 3) {
        newGrid[r][c] = true;
      } else {
        newGrid[r][c] = false;
      }
    }
  }
  
  std::vector<std::vector<bool>> temp = grid;
  grid = newGrid;
  newGrid = temp;
}

int main() {
    auto puzzle{readLines("inputs/2015/day18")};
    parseGrid(false, puzzle);

    for (int i{ 0 }; i < 100; ++i) {
        nextEvolution(false);
    }

    int count{ 0 };
    for (std::size_t r{ 0 }; r < rows; ++r) {
        for (std::size_t c{ 0 }; c < cols; ++c) {
            if (grid[r][c] == 1) count++;
        }
    }
    std::cout << "(Part 1) Number of lights on: " << count << std::endl;

    parseGrid(true, puzzle);

    for (int i{ 0 }; i < 100; ++i) {
        nextEvolution(true);
    }

    count = 0;
    for (std::size_t r{ 0 }; r < rows; ++r) {
        for (std::size_t c{ 0 }; c < cols; ++c) {
            if (grid[r][c] == 1) count++;
        }
    }
    std::cout << "(Part 2) Number of lights on with jammed: " << count << std::endl;
    
    return 0;
}
