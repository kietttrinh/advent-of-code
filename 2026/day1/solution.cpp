#include <algorithm>
#include <fstream>
#include <iostream>
#include <unordered_map>
#include <vector>
#include <string>

std::vector<int> read_file(const std::string& filename)
{
  std::ifstream input(filename);

  if (!input.is_open()) {
    std::cerr << "Error!\n";
    return {};
  }

  std::vector<int> arr;
  int x;

  while (input >> x) {
    arr.push_back(x);
  }

  input.close();

  return arr;
}


// first approach
void part_one(std::vector<int> arr) 
{
  std::unordered_map<int, int> freq;

  for (int x : arr)
    freq[x]++;

  std::vector<std::pair<int, int>> list;
  for (auto p : freq) 
    list.push_back({p.first, p.second});

  std::sort(list.begin(), list.end(),
            [](std::pair<int, int> a, std::pair<int, int> b) -> bool {
              return a.second > b.second;
            });

  long long result = (list[0].first * list[1].first * list[2].first);

  std::cout << "Result = " << result << "\n";
}

void part_two(std::vector<int> arr)
{
  std::unordered_map<int, int> freq;

  for (int x : arr)
    freq[x]++;

  std::vector<std::pair<int, int>> list;
  for (auto p : freq) 
    list.push_back({p.first, p.second});

  std::sort(list.begin(), list.end(),
            [](std::pair<int, int> a, std::pair<int, int> b) -> bool {
              return a.second < b.second;
            });

  long long result = (list[0].first * list[1].first * list[2].first);

  std::cout << "Result = " << result << "\n";
}

int main() 
{
  std::ios_base::sync_with_stdio(0);
  std::cin.tie(NULL);
  std::cout.tie(NULL);

  // file processing
  std::string filename = "input.txt";
  std::vector<int> arr = read_file(filename);

  // process
  part_one(arr);
  part_two(arr);


  return 0;
}
