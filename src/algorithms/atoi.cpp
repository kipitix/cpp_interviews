// См. docs/cpp/11-algorithms-and-coding-problems.md#atoi-своими-руками
#include <cassert>
#include <iostream>
#include <string>

int my_atoi(const std::string& a)
{
  int result = 0;
  for (char c : a)
    result = result * 10 + (c - '0');
  return result;
}

int main()
{
  assert(my_atoi("345") == 345);
  assert(my_atoi("0") == 0);

  std::cout << my_atoi("345") << std::endl;
  return 0;
}
