// См. docs/cpp/11-algorithms-and-coding-problems.md#является-ли-строка-анаграммой-другой
#include <array>
#include <cassert>
#include <iostream>
#include <string>

// O(n): подсчёт частот символов вместо сортировки O(n log n)
bool is_permutation(const std::string& s, const std::string& t)
{
  if (s.length() != t.length()) return false;

  std::array<int, 256> letters{};
  for (unsigned char c : s) letters[c]++;

  for (unsigned char c : t)
    if (--letters[c] < 0) return false;

  return true;
}

int main()
{
  assert(is_permutation("automobile", "abeilmootu") == true);
  assert(is_permutation("abc", "abd") == false);
  assert(is_permutation("abc", "ab") == false);

  std::cout << "ok" << std::endl;
  return 0;
}
