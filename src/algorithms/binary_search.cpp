// См. docs/cpp/11-algorithms-and-coding-problems.md#двоичный-бинарный-поиск
#include <cassert>
#include <iostream>

int binary_find(int n, int* x, int target)
{
  int left = 0, right = n - 1;
  while (true)
  {
    if (left > right) return -1; // не найдено
    int mid = left + (right - left) / 2;
    if (x[mid] < target)      left = mid + 1;
    else if (x[mid] > target) right = mid - 1;
    else                       return mid;
  }
}

int main()
{
  int arr[] = {1, 3, 5, 7, 9, 11, 13};
  int n = 7;

  assert(binary_find(n, arr, 7) == 3);
  assert(binary_find(n, arr, 1) == 0);
  assert(binary_find(n, arr, 13) == 6);
  assert(binary_find(n, arr, 4) == -1);

  std::cout << binary_find(n, arr, 7) << std::endl;
  return 0;
}
