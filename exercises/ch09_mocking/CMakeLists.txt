add_chapter(ch09_mocking
  SOURCES countdown.cpp
  TESTS countdown_test.cpp
  TEST_LIBS GTest::gmock_main)
