// См. docs/cpp/11-algorithms-and-coding-problems.md#switch-по-строке-c11
//
// В C++ нет встроенного switch по std::string. Эмулируем его через
// constexpr-хеш строки (FNV-1a), вычисляемый на этапе компиляции для
// литералов в case-метках и в рантайме для входной строки.
#include <cassert>
#include <iostream>
#include <string_view>

constexpr unsigned long long fnv1a(std::string_view s)
{
  unsigned long long hash = 14695981039346656037ull;
  for (char c : s)
  {
    hash ^= static_cast<unsigned char>(c);
    hash *= 1099511628211ull;
  }
  return hash;
}

std::string_view days_in_month(std::string_view month)
{
  switch (fnv1a(month))
  {
    case fnv1a("february"):
      return "28 or 29";
    case fnv1a("april"):
    case fnv1a("june"):
    case fnv1a("september"):
    case fnv1a("november"):
      return "30";
    default:
      return "31";
  }
}

int main()
{
  assert(days_in_month("february") == "28 or 29");
  assert(days_in_month("april") == "30");
  assert(days_in_month("january") == "31");

  std::cout << days_in_month("february") << std::endl;
  return 0;
}
