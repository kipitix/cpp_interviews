// См. docs/cpp/11-algorithms-and-coding-problems.md#обнаружение-цикла-в-связном-списке
// Алгоритм "Черепахи и Зайца" (Флойд): O(n) время, O(1) память.
#include <cassert>
#include <iostream>

struct Node
{
  int value;
  Node* next;
};

bool has_cycle(Node* head)
{
  Node* slow = head;
  Node* fast = head;

  while (fast != nullptr && fast->next != nullptr)
  {
    slow = slow->next;
    fast = fast->next->next;
    if (slow == fast) return true;
  }
  return false;
}

int main()
{
  Node c{3, nullptr};
  Node b{2, &c};
  Node a{1, &b};

  assert(has_cycle(&a) == false);

  c.next = &a; // замыкаем список в цикл: a -> b -> c -> a
  assert(has_cycle(&a) == true);

  std::cout << "ok" << std::endl;
  return 0;
}
