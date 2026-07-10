// См. docs/cpp/11-algorithms-and-coding-problems.md#переворот-числа
#include <cassert>
#include <iostream>

int reverse_int(int a)
{
  int result = 0;
  while (a > 0)
  {
    int digit = a % 10;
    a /= 10;
    result = result * 10 + digit;
  }
  return result;
}

int main()
{
  assert(reverse_int(456) == 654);
  assert(reverse_int(0) == 0);
  assert(reverse_int(100) == 1);

  std::cout << reverse_int(456) << std::endl;
  return 0;
}
