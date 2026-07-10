// См. docs/cpp/11-algorithms-and-coding-problems.md#переворот-строки-c-строка-указатель-на-char
// и #переворот-строки-stdstring
#include <algorithm>
#include <cassert>
#include <cstring>
#include <iostream>
#include <string>

void reverse_cstr(char* str)
{
  int len = static_cast<int>(strlen(str));
  for (int i = 0; i < len / 2; i++)
    std::swap(str[i], str[(len - 1) - i]);
}

void reverse_std_string(std::string& s)
{
  for (int i = 0, len = static_cast<int>(s.length()); i < len / 2; i++)
    std::swap(s[i], s[(len - 1) - i]);
}

int main()
{
  char buf[] = "abcde";
  reverse_cstr(buf);
  assert(std::string(buf) == "edcba");

  std::string s = "abcde";
  reverse_std_string(s);
  assert(s == "edcba");

  // Идиоматичный способ через стандартный алгоритм:
  std::string foo("foo");
  std::reverse(foo.begin(), foo.end());
  assert(foo == "oof");

  std::cout << buf << " " << s << " " << foo << std::endl;
  return 0;
}
