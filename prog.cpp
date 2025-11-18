#include <iostream>
#include <thread>
#include <vector>
#include <barrier>
#include <syncstream>

constexpr int THREAD_COUNT = 4;

void f(char setName, int i)
{
  std::osyncstream out(std::cout);
  out << "From set " << setName << " executed action " << i << ".\n";
}

std::barrier sync_point(THREAD_COUNT);

void worker(int id)
{
  if (id == 0)
  {
    for (int i = 1; i <= 2; ++i)
      f('a', i);
  }
  else if (id == 1)
  {
    f('a', 3);
  }
  else if (id == 2)
  {
    f('a', 4);
  }
  else
  {
    f('a', 5);
  }
  sync_point.arrive_and_wait();

  if (id == 0)
  {
    for (int i = 1; i <= 2; ++i)
      f('b', i);
    for (int i = 1; i <= 2; ++i)
      f('c', i);
  }
  else if (id == 1)
  {
    for (int i = 3; i <= 4; ++i)
      f('b', i);
    f('c', 3);
    for (int i = 1; i <= 2; ++i)
      f('d', i);
  }
  else if (id == 2)
  {
    for (int i = 5; i <= 6; ++i)
      f('b', i);
    f('c', 4);
    for (int i = 3; i <= 4; ++i)
      f('d', i);
  }
  else
  {
    for (int i = 5; i <= 8; ++i)
      f('d', i);
  }
  sync_point.arrive_and_wait();

  if (id == 0)
  {
    for (int i = 1; i <= 3; ++i)
      f('e', i);
    for (int i = 1; i <= 2; ++i)
      f('f', i);
    for (int i = 1; i <= 2; ++i)
      f('g', i);
  }
  else if (id == 1)
  {
    for (int i = 4; i <= 6; ++i)
      f('e', i);
    for (int i = 3; i <= 4; ++i)
      f('f', i);
    for (int i = 3; i <= 4; ++i)
      f('g', i);
  }
  else if (id == 2)
  {
    for (int i = 7; i <= 8; ++i)
      f('e', i);
    for (int i = 5; i <= 6; ++i)
      f('f', i);
    for (int i = 5; i <= 6; ++i)
      f('g', i);
    for (int i = 1; i <= 2; ++i)
      f('h', i);
  }
  else
  {
    f('e', 9);
    for (int i = 3; i <= 9; ++i)
      f('h', i);
  }
  sync_point.arrive_and_wait();

  if (id == 0)
  {
    for (int i = 1; i <= 3; ++i)
      f('i', i);
  }
  else if (id == 1)
  {
    for (int i = 4; i <= 5; ++i)
      f('i', i);
    f('j', 1);
  }
  else if (id == 2)
  {
    for (int i = 6; i <= 7; ++i)
      f('i', i);
    for (int j = 2; j <= 3; ++j)
      f('j', j);
  }
  else
  {
    for (int j = 4; j <= 6; ++j)
      f('j', j);
  }
}

int main()
{
  {
    std::osyncstream out(std::cout);
    out << "Computation started.\n";
  }

  std::vector<std::thread> threads;
  threads.reserve(THREAD_COUNT);

  for (int id = 0; id < THREAD_COUNT; ++id)
  {
    threads.emplace_back(worker, id);
  }

  for (auto &t : threads)
  {
    t.join();
  }

  {
    std::osyncstream out(std::cout);
    out << "Computation finished.\n";
  }

  return 0;
}
