add_chapter(ch08_mocking
  SOURCES countdown.cpp
  TESTS countdown_test.cpp
  TEST_LIBS GTest::gmock_main)
