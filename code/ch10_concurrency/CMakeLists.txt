find_package(Threads REQUIRED)

add_chapter(ch10_concurrency
  SOURCES checker.cpp
  LIBS Threads::Threads
  TESTS checker_test.cpp)
