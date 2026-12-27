#include <fstream>
#include <iostream>
#include <string>
#include <vector>

struct ForestMap {
  unsigned int rows;
  unsigned int cols;
  std::vector<std::vector<bool>> map;
};

/*
@brief Reads a txt file containing a forest map. Trees are marked as '#', empty
spaces as '.'
*/
ForestMap readForestMap(std::string pathToMapTxt);
unsigned int countSquaresAtPosition(const ForestMap &forestMap,
                                    unsigned int startRow,
                                    unsigned int startCol);

unsigned int countRotatedSquaresAtPosition(const ForestMap &forestMap,
                                           unsigned int startRow,
                                           unsigned int startCol);

int main() {
  ForestMap forestMap = readForestMap("./input.txt");
  // Check: size of map is ok! Rows and cols as well!
  std::cout << forestMap.map.size() << ", " << forestMap.cols << std::endl;

  // Part 1: Count square tree patterns (= trees at all four corners of a
  // grid-aligned square)
  unsigned int squarePatternCount = 0;
  for (int r = 0; r < forestMap.rows; r++) {
    for (int c = 0; c < forestMap.cols; c++) {
      squarePatternCount += countSquaresAtPosition(forestMap, r, c);
    }
  }
  std::cout << "Tree square pattern count = " << squarePatternCount
            << std::endl;

  // Part 2: Count square tree patterns, but this time every square of any
  // rotation that can be formed from the current position counts!
  unsigned int squarePatternCountRotated = 0;
  for (int r = 0; r < forestMap.rows; r++) {
    for (int c = 0; c < forestMap.cols; c++) {
      squarePatternCountRotated +=
          countRotatedSquaresAtPosition(forestMap, r, c);
    }
  }
  std::cout << "Tree square pattern count, including rotated ones: = "
            << squarePatternCountRotated << std::endl;
}

unsigned int countSquaresAtPosition(const ForestMap &forestMap,
                                    unsigned int startRow,
                                    unsigned int startCol) {
  if (forestMap.map[startRow][startCol] == false) {
    // If there is no tree at the start point, no square tree pattern is
    // possible
    return 0;
  }
  unsigned int count = 0;
  // Loop that enlarges the square by one at each iteration until the bounds
  // are reached
  unsigned int offset = 1;
  while (startRow + offset < forestMap.rows &&
         startCol + offset < forestMap.cols) {
    // Check all three corners of the newly formed square in clockwise order
    // (expect start corner, which is already checked for having a tree)
    if (forestMap.map[startRow][startCol + offset] == true &&
        forestMap.map[startRow + offset][startCol + offset] == true &&
        forestMap.map[startRow + offset][startCol] == true) {
      count++;
    }

    offset++; // enlarge square
  }
  return count;
}

unsigned int countRotatedSquaresAtPosition(const ForestMap &forestMap,
                                           unsigned int startRow,
                                           unsigned int startCol) {
  // Here a missing tree at the start point is ok, as the square does not need
  // to be axis-aligned The following code tests all possible rotation for each
  // bounding box possible from the start point
  unsigned int count = 0;
  // Loop that enlarges the bounding box by one at each iteration until the
  // bounds of the matrix are reached
  unsigned int offset = 1;
  while (startRow + offset < forestMap.rows &&
         startCol + offset < forestMap.cols) {

    // k is the stride that moves the location of the square corners around the
    // border of the current bounding box
    for (unsigned int k = 0; k < offset; k++) {
      if (forestMap.map[startRow][startCol + k] &&
          forestMap.map[startRow + k][startCol + offset] == true &&
          forestMap.map[startRow + offset][startCol + offset - k] == true &&
          forestMap.map[startRow + offset - k][startCol] == true) {
        count++;
      }
    }
    offset++;
  }

  return count;
}

ForestMap readForestMap(std::string pathToMapTxt) {
  ForestMap forestMap = {0, 0, std::vector<std::vector<bool>>()};

  std::ifstream input(pathToMapTxt);
  if (!input) {
    std::cerr << "Could not open: " << pathToMapTxt << std::endl;
    return forestMap;
  }
  if (input.bad()) {
    std::cerr << "Read error in: " << pathToMapTxt << '\n';
    return forestMap;
  }

  std::vector<std::vector<bool>> map;
  std::vector<unsigned int> colCounts;

  std::string line;
  while (std::getline(input, line)) {
    unsigned int cols = 0;
    std::vector<bool> lineVec;
    if (!line.empty()) {
      // Strip the '\r' left over from Windows line endings
      if (line.back() == '\r')
        line.pop_back();

      for (const char &c : line) {
        if (c == '#') {
          lineVec.push_back(true);
        } else if (c == '.') {
          lineVec.push_back(false);
        } else {
          std::cerr << "Invalid character in input string: "
                    << static_cast<int>(static_cast<unsigned char>(c))
                    << " at row " << colCounts.size() + 1 << ", col " << cols
                    << std::endl;
          return ForestMap{0, 0, std::vector<std::vector<bool>>()};
        }
        cols++;
      }
      colCounts.push_back(cols);
      map.push_back(lineVec);
    }
  }

  // Sanity-check if each line has same number of columns
  unsigned int firstRowColCount = colCounts.at(0);
  for (unsigned int count : colCounts) {
    if (count != firstRowColCount) {
      std::cerr << "Input file has invalid structure: All rows must have equal "
                   "amount of columns!"
                << std::endl;
      return ForestMap{0, 0, std::vector<std::vector<bool>>()};
    }
  }

  forestMap.rows = colCounts.size();
  forestMap.cols = colCounts.at(0);
  forestMap.map = map;

  return forestMap;
}