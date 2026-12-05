#include "dictionary.hpp"

#include <gtest/gtest.h>

TEST(Dictionary, SearchFindsAKnownWord) {
  Dictionary dict;
  dict.add("test", "this is just a test");

  const auto found = dict.search("test");

  ASSERT_TRUE(found.has_value());
  EXPECT_EQ(*found, "this is just a test");
}

TEST(Dictionary, SearchMissIsNullopt) {
  Dictionary dict;
  EXPECT_FALSE(dict.search("unknown").has_value());
}

TEST(Dictionary, AddingADuplicateThrows) {
  Dictionary dict;
  dict.add("test", "first");
  EXPECT_THROW(dict.add("test", "second"), WordExists);
  EXPECT_EQ(dict.search("test"), "first");
}

TEST(Dictionary, UpdateChangesTheDefinition) {
  Dictionary dict;
  dict.add("test", "old");
  dict.update("test", "new");
  EXPECT_EQ(dict.search("test"), "new");
}

TEST(Dictionary, UpdatingAMissingWordThrows) {
  Dictionary dict;
  EXPECT_THROW(dict.update("ghost", "boo"), WordNotFound);
}

TEST(Dictionary, RemoveDeletesTheWord) {
  Dictionary dict;
  dict.add("test", "x");
  dict.remove("test");
  EXPECT_FALSE(dict.search("test").has_value());
}

TEST(Dictionary, RemovingAMissingWordThrows) {
  Dictionary dict;
  EXPECT_THROW(dict.remove("ghost"), WordNotFound);
}
