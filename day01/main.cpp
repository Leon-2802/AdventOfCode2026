#include <fstream>
#include <iostream>
#include <map>
#include <set>
#include <string>
#include <utility>
#include <vector>

std::vector<int> getInput() {
  std::ifstream file("input.txt");
  if (!file) {
    std::cerr << "Could not open file\n";
    return std::vector<int>();
  }

  std::vector<int> ids;
  std::string line;
  int lineNo = 0;

  while (std::getline(file, line)) {
    lineNo++;
    try {
      ids.push_back(std::stoi(line));
    } catch (const std::exception &) {
      std::cerr << "Skipping invalid line " << lineNo << ": " << line << '\n';
    }
  }

  return ids;
}

int main() {
  std::vector<int> input = getInput();
  // PART ONE -----------------------------------------------------
  // Find the 3 most common IDs in the list

  // Create multiset of IDs, as it offers a count method
  std::multiset<int> inputMs;
  for (auto &it : input) {
    inputMs.insert(it);
  }

  // Create set out of input vector to only store unique values
  std::set<int> uniqueInputs(input.begin(), input.end());

  // Create multimap that stores occurence of ID as key and the ID value
  std::multimap<int, int> inputCounts;
  for (auto it = uniqueInputs.begin(); it != uniqueInputs.end(); it++) {
    inputCounts.insert(
        std::pair<int, int>(static_cast<int>(inputMs.count(*it)), *it));
    // std::cout << static_cast<int>(inputMs.count(*it)) << ", " << *it
    //           << std::endl;
  }

  // Multimap automatically sorts by key, so the last three elements that get
  // printed are the IDs with the highest occurence
  for (auto it = inputCounts.begin(); it != inputCounts.end(); it++) {
    std::cout << it->first << " = " << it->second << std::endl;
  }

  // PART TWO -----------------------------------------------
  // Get the three least common IDs

  // With the multimap this is easy, simply read the above output from the
  // beginning or print the other way around and read the last three values
  // for (auto it = inputCounts.end(); it != inputCounts.begin(); it--) {
  //   std::cout << it->first << " = " << it->second << std::endl;
  // }
}