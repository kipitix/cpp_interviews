// См. docs/cpp/11-algorithms-and-coding-problems.md#сортировка-пузырьком
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <iostream>

template <typename T>
void bubble_sort(T array[], std::size_t size)
{
  for (std::size_t i = 0; i + 1 < size; i++)
    for (std::size_t j = 0; j + 1 < size - i; j++)
      if (array[j + 1] < array[j])
        std::swap(array[j], array[j + 1]);
}

int main()
{
  int arr[] = {2, 4, 6, 1, 3, 5};
  bubble_sort(arr, 6);

  int expected[] = {1, 2, 3, 4, 5, 6};
  assert(std::equal(std::begin(arr), std::end(arr), std::begin(expected)));

  for (int v : arr) std::cout << v << ' ';
  std::cout << std::endl;
  return 0;
}
