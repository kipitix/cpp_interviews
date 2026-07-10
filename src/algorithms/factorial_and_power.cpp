// См. docs/cpp/11-algorithms-and-coding-problems.md#факториал
// и #возведение-в-степень
#include <cassert>
#include <iostream>

int factorial_iter(int n)
{
  int result = 1;
  for (int i = 1; i <= n; i++) result *= i;
  return result;
}

int factorial_rec(int n)
{
  return (n <= 1) ? 1 : n * factorial_rec(n - 1);
}

// Компиляция на этапе компиляции (compile-time)
template <unsigned N> struct factorial_ct { static const unsigned value = N * factorial_ct<N - 1>::value; };
template <> struct factorial_ct<0> { static const unsigned value = 1; };

// Быстрое (бинарное) возведение в степень, O(log n)
double fast_pow(double x, int n)
{
  if (n < 0) return 1 / fast_pow(x, -n);
  if (n == 0) return 1;
  if (n % 2 == 0)
  {
    double half = fast_pow(x, n / 2);
    return half * half;
  }
  return fast_pow(x, n - 1) * x;
}

int main()
{
  assert(factorial_iter(5) == 120);
  assert(factorial_rec(5) == 120);
  static_assert(factorial_ct<5>::value == 120, "compile-time factorial mismatch");

  assert(fast_pow(2, 10) == 1024);
  assert(fast_pow(2, -2) == 0.25);

  std::cout << factorial_iter(5) << " " << fast_pow(2, 10) << std::endl;
  return 0;
}
