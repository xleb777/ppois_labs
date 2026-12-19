#include "Set.h"

#include <gtest/gtest.h>

#include <sstream>
#include <string>
#include <utility>

TEST(SetTests, EmptyInsertionMembershipAndRemoval) {
    Set<int> values;
    EXPECT_TRUE(values.isEmpty());
    EXPECT_EQ(0U, values.size());
    EXPECT_EQ(0U, values.cardinality());

    values.add(12);
    values.add(7);
    values.add(12);
    EXPECT_FALSE(values.isEmpty());
    EXPECT_EQ(2U, values.size());
    EXPECT_TRUE(values.contains(12));
    EXPECT_TRUE(values[7]);
    EXPECT_FALSE(values.contains(99));

    EXPECT_TRUE(values.remove(12));
    EXPECT_FALSE(values.contains(12));
    EXPECT_FALSE(values.remove(500));
    values.clear();
    EXPECT_TRUE(values.isEmpty());
}

TEST(SetTests, InitializerListAndMoveInsertion) {
    Set<std::string> words{"red", "green", "red"};
    EXPECT_EQ(2U, words.size());
    words.add(std::string("blue"));
    words.add(std::string("blue"));
    EXPECT_TRUE(words.contains("blue"));
    EXPECT_EQ(3U, words.cardinality());
}

TEST(SetTests, SetAlgebraAndCompoundAssignments) {
    const Set<int> left{1, 2, 3};
    const Set<int> right{3, 4, 5};

    const Set<int> united = left + right;
    EXPECT_EQ(5U, united.size());
    EXPECT_TRUE(united.contains(1));
    EXPECT_TRUE(united.contains(5));

    const Set<int> common = left * right;
    EXPECT_EQ((Set<int>{3}), common);

    const Set<int> remaining = left - right;
    EXPECT_EQ((Set<int>{1, 2}), remaining);

    Set<int> changed = left;
    changed += right;
    EXPECT_EQ(5U, changed.size());
    changed *= Set<int>{2, 3, 4};
    EXPECT_EQ((Set<int>{2, 3, 4}), changed);
    changed -= Set<int>{3};
    EXPECT_EQ((Set<int>{2, 4}), changed);

    const Set<std::string> wordsA{"a", "b"};
    const Set<std::string> wordsB{"b", "c"};
    EXPECT_EQ((Set<std::string>{"a", "b", "c"}), wordsA + wordsB);
    EXPECT_EQ((Set<std::string>{"b"}), wordsA * wordsB);
    EXPECT_EQ((Set<std::string>{"a"}), wordsA - wordsB);

    const Set<Set<int>> nestedA{Set<int>{1}, Set<int>{2}};
    const Set<Set<int>> nestedB{Set<int>{2}, Set<int>{3}};
    EXPECT_EQ(3U, (nestedA + nestedB).size());
    EXPECT_EQ((Set<Set<int>>{Set<int>{2}}), nestedA * nestedB);
    EXPECT_EQ((Set<Set<int>>{Set<int>{1}}), nestedA - nestedB);
}

TEST(SetTests, EmptyAndSelfOperations) {
    const Set<int> empty;
    const Set<int> populated{1, 2};
    EXPECT_EQ(populated, populated + empty);
    EXPECT_TRUE((populated * empty).isEmpty());
    EXPECT_EQ(populated, populated - empty);

    Set<int> selfUnion{1, 2};
    selfUnion += selfUnion;
    EXPECT_EQ((Set<int>{1, 2}), selfUnion);
    selfUnion *= selfUnion;
    EXPECT_EQ((Set<int>{1, 2}), selfUnion);
    selfUnion -= selfUnion;
    EXPECT_TRUE(selfUnion.isEmpty());
}

TEST(SetTests, EqualityDoesNotDependOnInsertionOrder) {
    const Set<int> first{2, 4, 6};
    const Set<int> same{6, 2, 4};
    const Set<int> different{2, 4, 7};
    const Set<int> shorter{2, 4};

    EXPECT_EQ(first, same);
    EXPECT_NE(first, different);
    EXPECT_NE(first, shorter);
}

TEST(SetTests, IteratorsAndPowerSet) {
    const Set<int> source{1, 2, 3};
    int sum = 0;
    for (const int value : source) {
        sum += value;
    }
    EXPECT_EQ(6, sum);

    const Set<Set<int>> subsets = source.powerSet();
    EXPECT_EQ(8U, subsets.size());
    EXPECT_TRUE(subsets.contains(Set<int>{}));
    EXPECT_TRUE(subsets.contains(Set<int>{1}));
    EXPECT_TRUE(subsets.contains(Set<int>{1, 2, 3}));
    EXPECT_EQ(1U, Set<int>{}.powerSet().size());
}

TEST(SetTests, NestedSetsAndBuleanOfNestedValues) {
    const Set<Set<int>> nested{
        Set<int>{1, 2}, Set<int>{3}, Set<int>{1, 2}
    };
    EXPECT_EQ(2U, nested.size());
    EXPECT_TRUE(nested.contains(Set<int>{1, 2}));
    EXPECT_TRUE(nested.contains(Set<int>{3}));
    EXPECT_EQ(4U, nested.powerSet().size());
}

TEST(SetTests, StreamInputOutputForNumbersAndStrings) {
    Set<int> numbers;
    std::istringstream numberInput("{4, 8, 4, 15}");
    numberInput >> numbers;
    ASSERT_TRUE(numberInput.good() || numberInput.eof());
    EXPECT_EQ(3U, numbers.size());
    EXPECT_TRUE(numbers.contains(15));

    std::ostringstream numberOutput;
    numberOutput << numbers;
    EXPECT_EQ('{', numberOutput.str().front());
    EXPECT_EQ('}', numberOutput.str().back());

    Set<std::string> words;
    std::istringstream wordInput("{red, green, blue, red}");
    wordInput >> words;
    ASSERT_TRUE(wordInput.good() || wordInput.eof());
    EXPECT_EQ(3U, words.size());
    EXPECT_TRUE(words.contains("green"));
}

TEST(SetTests, NestedStreamInputOutputAndFromString) {
    const auto nested = Set<Set<int>>::fromString("{{1, 2}, {3}, {1, 2}, {}}");
    EXPECT_EQ(3U, nested.size());
    EXPECT_TRUE(nested.contains(Set<int>{1, 2}));
    EXPECT_TRUE(nested.contains(Set<int>{3}));
    EXPECT_TRUE(nested.contains(Set<int>{}));

    std::ostringstream output;
    output << nested;
    EXPECT_EQ('{', output.str().front());
    EXPECT_NE(std::string::npos, output.str().find("{1, 2}"));

    const auto parsedWords = Set<std::string>::fromString("{alpha, beta, alpha}");
    EXPECT_EQ(2U, parsedWords.size());
    EXPECT_TRUE(parsedWords.contains("beta"));
}

TEST(SetTests, EmptySetParsingAndMalformedInput) {
    EXPECT_TRUE(Set<int>::fromString("{ }").isEmpty());
    EXPECT_THROW(Set<int>::fromString("1, 2"), std::invalid_argument);
    EXPECT_THROW(Set<int>::fromString("{1, 2} trailing"), std::invalid_argument);
    EXPECT_THROW(Set<int>::fromString("{1, nope}"), std::invalid_argument);
    EXPECT_THROW(Set<int>::fromString("{1,,2}"), std::invalid_argument);
    EXPECT_THROW(Set<int>::fromString("{1,}"), std::invalid_argument);
    EXPECT_THROW(Set<int>::fromString("{1, 2"), std::invalid_argument);
    EXPECT_THROW(Set<int>::fromString("{{1, 2}"), std::invalid_argument);
    EXPECT_THROW(Set<int>::fromString("{1x}"), std::invalid_argument);

    Set<int> original{7, 8};
    std::istringstream invalid("{2, bad, 4}");
    invalid >> original;
    EXPECT_TRUE(invalid.fail());
    EXPECT_EQ((Set<int>{7, 8}), original);
}


TEST(SetTests, MixedAtomicAndNestedValuesFromInstructorExample) {
    const auto mixed = Set<std::string>::fromString(
        "{a, b, c, {a, b}, {}, {a, {c}}}");

    Set<std::string> pair{"a", "b"};
    Set<std::string> empty;
    Set<std::string> deep{"a"};
    deep.add(Set<std::string>{"c"});

    EXPECT_EQ(6U, mixed.size());
    EXPECT_EQ(3U, mixed.nestedSize());
    std::size_t nestedCount = 0;
    for (auto iterator = mixed.nestedBegin(); iterator != mixed.nestedEnd(); ++iterator) {
        ++nestedCount;
    }
    EXPECT_EQ(3U, nestedCount);
    EXPECT_TRUE(mixed.contains("a"));
    EXPECT_TRUE(mixed.contains("b"));
    EXPECT_TRUE(mixed.contains("c"));
    EXPECT_TRUE(mixed.contains(pair));
    EXPECT_TRUE(mixed.contains(empty));
    EXPECT_TRUE(mixed[pair]);
    EXPECT_TRUE(mixed.contains(deep));
    EXPECT_EQ(64U, mixed.powerSet().size());

    const Set<std::string> copied(mixed);
    EXPECT_EQ(mixed, copied);
    Set<std::string> assigned;
    assigned = mixed;
    EXPECT_EQ(mixed, assigned);

    Set<std::string> operand{"c", "x"};
    operand.add(pair);
    const auto common = mixed * operand;
    EXPECT_EQ(2U, common.size());
    EXPECT_TRUE(common.contains("c"));
    EXPECT_TRUE(common.contains(pair));
    const auto difference = mixed - operand;
    EXPECT_EQ(4U, difference.size());
    const auto united = mixed + operand;
    EXPECT_EQ(7U, united.size());
    EXPECT_TRUE(united.contains("x"));
    EXPECT_TRUE(united.contains(pair));

    Set<std::string> compound = mixed;
    compound += operand;
    EXPECT_EQ(7U, compound.size());
    compound *= operand;
    EXPECT_EQ(operand, compound);
    compound -= Set<std::string>{"c"};
    Set<std::string> pairAndX{"x"};
    pairAndX.add(pair);
    EXPECT_EQ(pairAndX, compound);
    Set<std::string> selfUnion = mixed;
    selfUnion += selfUnion;
    EXPECT_EQ(mixed, selfUnion);
    Set<std::string> selfDifference = mixed;
    selfDifference -= selfDifference;
    EXPECT_TRUE(selfDifference.isEmpty());

    Set<std::string> reordered;
    reordered.add(deep);
    reordered.add("c");
    reordered.add(empty);
    reordered.add("b");
    reordered.add(pair);
    reordered.add("a");
    EXPECT_EQ(mixed, reordered);

    EXPECT_TRUE(reordered.remove(pair));
    EXPECT_FALSE(reordered.contains(pair));
    EXPECT_FALSE(reordered.remove(Set<std::string>{"missing"}));
}

TEST(SetTests, MissingOpeningBraceIsRejected) {
    Set<int> values{1};
    std::istringstream invalid("1, 2}");
    invalid >> values;
    EXPECT_TRUE(invalid.fail());
    EXPECT_EQ((Set<int>{1}), values);
}
