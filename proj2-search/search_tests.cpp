#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include "include/search.h"

using namespace std;
using namespace testing;

TEST(CleanToken, PunctuationTests) {
  ASSERT_THAT(cleanToken(".Aa."), StrEq("aa"));
  ASSERT_THAT(cleanToken("A.a"), StrEq("a.a"));
  ASSERT_THAT(cleanToken(".A.a"), StrEq("a.a"));
  ASSERT_THAT(cleanToken("A.a."), StrEq("a.a"));
  // EXPECT_THAT(1, Eq(1));
}

set<string> thing1 = {"a"};
set<string> thing2 = {"a", "b", "c"};

TEST(GatherTokens, SpaceTests) {
  ASSERT_THAT(gatherTokens("  a"), thing1);
  ASSERT_THAT(gatherTokens("a  "), thing1);
  ASSERT_THAT(gatherTokens("a  b c"), thing2);
}

TEST(BuildIndex, HiddenTests) {
  string filename = "data/tiny.txt";
  map<string, set<string>> expectedIndex = {
      {"eggs", {"www.shoppinglist.com"}},
      {"milk", {"www.shoppinglist.com"}},
      {"fish", {"www.shoppinglist.com", "www.dr.seuss.net"}},
      {"bread", {"www.shoppinglist.com"}},
      {"cheese", {"www.shoppinglist.com"}},
      {"red", {"www.rainbow.org", "www.dr.seuss.net"}},
      {"gre-en", {"www.rainbow.org"}},
      {"orange", {"www.rainbow.org"}},
      {"yellow", {"www.rainbow.org"}},
      {"blue", {"www.rainbow.org", "www.dr.seuss.net"}},
      {"indigo", {"www.rainbow.org"}},
      {"violet", {"www.rainbow.org"}},
      {"one", {"www.dr.seuss.net"}},
      {"two", {"www.dr.seuss.net"}},
      {"i'm", {"www.bigbadwolf.com"}},
      {"not", {"www.bigbadwolf.com"}},
      {"trying", {"www.bigbadwolf.com"}},
      {"to", {"www.bigbadwolf.com"}},
      {"eat", {"www.bigbadwolf.com"}},
      {"you", {"www.bigbadwolf.com"}},
  };

  map<string, set<string>> studentIndex;
  int studentnumProcessed = buildIndex(filename, studentIndex);

  ASSERT_THAT(studentIndex, ContainerEq(expectedIndex));
  ASSERT_THAT(studentnumProcessed, 4);

  filename = "notfound.txt";
  studentnumProcessed = buildIndex(filename, studentIndex);

  ASSERT_THAT(studentnumProcessed, 0);
}

TEST(FindQueryMatches, HiddenTests) {
  map<string, set<string>> INDEX = {
      {"hello", {"example.com", "uic.edu"}},
      {"there", {"example.com"}},
      {"according", {"uic.edu"}},
      {"to", {"uic.edu"}},
      {"all", {"example.com", "uic.edu", "random.org"}},
      {"known", {"uic.edu"}},
      {"laws", {"random.org"}},
      {"of", {"random.org"}},
      {"aviation", {"random.org"}},
      {"a", {"uic.edu", "random.org"}},
  };

  set<string> expected = {};

  ASSERT_THAT(findQueryMatches(INDEX, "bee"), ContainerEq(expected));
  ASSERT_THAT(findQueryMatches(INDEX, "bee +puu"), ContainerEq(expected));
  ASSERT_THAT(findQueryMatches(INDEX, "bee -puu"), ContainerEq(expected));
  ASSERT_THAT(findQueryMatches(INDEX, "bee puu"), ContainerEq(expected));
}