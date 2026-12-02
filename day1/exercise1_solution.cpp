#include <algorithm>
#include <filesystem>
#include <fstream>
#include <functional>
#include <iostream>
#include <print>
#include <ranges>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

int main() {
  std::filesystem::path inputPath{"input.txt"};
  std::ifstream file(inputPath);
  if (!file) {
    std::cerr << "Could not open file.\n";
    return 1;
  }

  std::vector<int> numbers;
  std::string line;
  while (std::getline(file, line)) {
    if (!line.empty()) {
      numbers.push_back(std::stoi(line));
    }
  }

  std::unordered_map<int, std::size_t> counts;
  for (int n : numbers) {
    ++counts[n];
  }

  std::vector<std::pair<int, std::size_t>> frequencies(counts.begin(),
                                                       counts.end());

  auto top3 = std::min<std::size_t>(3, frequencies.size());
  std::ranges::partial_sort(frequencies, frequencies.begin() + top3,
                            std::ranges::greater{},
                            &std::pair<int, std::size_t>::second);

  auto top3View = frequencies | std::views::take(top3) | std::views::keys;

  long long product = std::ranges::fold_left(top3View, 1LL, std::multiplies{});

  std::println("Result: {}", product);
}
