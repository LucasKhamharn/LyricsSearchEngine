#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <set>
#include <string>
#include <map>
#include "include/lyrics.h"

using namespace std;
using namespace testing;

TEST(CleanToken, PunctuationBothEnds) {
    EXPECT_THAT(cleanToken("...fox..."), StrEq("fox"));
    EXPECT_THAT(cleanToken("!@#zebra#@!"), StrEq("zebra"));
}

TEST(CleanToken, PunctuationMiddleOnly) {
    EXPECT_THAT(cleanToken("isn't"), StrEq("isn't"));
    EXPECT_THAT(cleanToken("yo-yo"), StrEq("yo-yo"));
}

TEST(CleanToken, PunctuationMiddleAndStart) {
    EXPECT_THAT(cleanToken("'wasn't"), StrEq("wasn't"));
    EXPECT_THAT(cleanToken(".didn't"), StrEq("didn't"));
}

TEST(CleanToken, PunctuationMiddleAndEnd) {
    EXPECT_THAT(cleanToken("isn't."), StrEq("isn't"));
    EXPECT_THAT(cleanToken("yo-yo!"), StrEq("yo-yo"));
}

TEST(GatherTokens, LeadingSpaces) {
    string text = "   cat dog";
    set<string> expected = {"cat", "dog"};
    EXPECT_THAT(gatherTokens(text), ContainerEq(expected));
}

TEST(GatherTokens, TrailingSpaces) {
    string text = "cat dog   ";
    set<string> expected = {"cat", "dog"};
    EXPECT_THAT(gatherTokens(text), ContainerEq(expected));
}

TEST(GatherTokens, MultipleSpaces) {
    string text = "cat    dog";
    set<string> expected = {"cat", "dog"};
    EXPECT_THAT(gatherTokens(text), ContainerEq(expected));
}

TEST(BuildIndices, TinyTxt) {
    string filename = "data/tiny.txt";
    map<string, set<string>> studentInvertedIndex;
    map<string, string> studentArtistIndex;
    int count = buildIndices(filename, studentInvertedIndex, studentArtistIndex);
    
    EXPECT_EQ(count, 4);  
    EXPECT_GT(studentInvertedIndex.size(), 0); 
    EXPECT_EQ(studentArtistIndex.size(), 4);    
}

TEST(BuildIndices, FileNotFound) {
    map<string, set<string>> index;
    map<string, string> artists;
    int count = buildIndices("nonexistent.txt", index, artists);
    
    EXPECT_EQ(count, 0);
    EXPECT_EQ(index.size(), 0);
    EXPECT_EQ(artists.size(), 0);
}

TEST(FindQueryMatches, FirstTermMissing) {
    map<string, set<string>> index = {{"apple", {"Track1"}}};
    set<string> result = findQueryMatches(index, "banana");
    EXPECT_EQ(result.size(), 0);
}

TEST(FindQueryMatches, LaterTermWithMinusNotFound) {
    map<string, set<string>> index = {{"apple", {"Track1", "Track2"}}};
    
    set<string> result = findQueryMatches(index, "apple -banana");
    set<string> expected = {"Track1", "Track2"};
    EXPECT_THAT(result, ContainerEq(expected));
}

TEST(FindQueryMatches, LaterTermMissing) {
    map<string, set<string>> index = {{"apple", {"Track1", "Track2"}}};
    
    set<string> result = findQueryMatches(index, "apple +banana");
    EXPECT_EQ(result.size(), 0);
    
    result = findQueryMatches(index, "apple banana");
    set<string> expected = {"Track1", "Track2"};
    EXPECT_THAT(result, ContainerEq(expected));
}
