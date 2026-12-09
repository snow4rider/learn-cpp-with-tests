#include "hello.hpp"

std::string hello(std::string name)
{
  return "Hello, " + name;
}

std::string hello()
{
  return "Hello, World!";
}
